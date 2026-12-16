// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/VRCharacter/Movement/TrackingSpaceMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "Characters/VRCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/Base/StateManagerComponent.h"
#include "Components/VRCharacter/Sensors/GroundHitSensor.h"
#include "Components/Base/VelocitySensor.h"
#include "Components/VRCharacter/Sensors/CameraFadeSensor.h"
#include "Enums.h"
#include "Constants.h"
#include "Utilities/Math/MathUtility.h"

#include "DrawDebugHelpers.h"
#include "Debug/DebugHelper.h"

UTrackingSpaceMovementComponent::UTrackingSpaceMovementComponent(const FObjectInitializer& init) : Super(init)
{

}

void UTrackingSpaceMovementComponent::OnStateEnter()
{
	UStateManagerComponent* stateMan = GetStateManager();
	if (!stateMan) return;
	TryGetGlobalBlackBoardValue(stateMan, Constants::LocomotionState::MaxStepHeight, MaxStepHeight);
}

void UTrackingSpaceMovementComponent::OnStateTick(float DeltaTime)
{
	IVRCharacterInterface* inter = GetContext();
	UStateManagerComponent* stateMan = GetStateManager();
	if (!inter || !stateMan) return;
	Super::HandleJump(inter);
	if (!CheckTrackingSpaceMovement(stateMan, inter))
	{
		stateMan->SwitchState(ELocomotionSpace::ELS_Physical);
		return;
	}
	HandleMovement(inter, DeltaTime);
}

void UTrackingSpaceMovementComponent::BeginPlay()
{
	UStateManagerComponent* stateMan = GetStateManager();
	if (!stateMan) return;
	UStateBlackboard* local = stateMan->GetBlackboard();
	if (!local) return;
	local->SetValue<bool>(Constants::LocomotionState::EnableMoveTrigger, EnableMoveTrigger);
	local->SetEnumValue(Constants::LocomotionState::MoveTriggerHand, MoveVRHand);
	local->SetEnumValue(Constants::LocomotionState::MoveTriggerButton, MoveVRButton);
	local->SetValue(Constants::LocomotionState::StopMovementAngleThreshold, StopMovementAngleThreshold);
}

void UTrackingSpaceMovementComponent::HandleMovement(IVRCharacterInterface* vrChar, float DeltaTime)
{
	if (!vrChar) return;
	UStateManagerComponent* stateMan = GetStateManager();
	if (!stateMan) return;
	UCameraComponent* camera = vrChar->GetVRCamera();
	if (!camera) return;
	UGroundHitSensor* groundHitSensor = vrChar->GetGroundHitSensor();
	if (!vrChar->IsGrounded()) return;//No need to calculate the movement when we are in air
	UCameraFadeSensor* camFadeSensor = vrChar->GetCameraFadeSensor();
	if (!camFadeSensor) return;
	//No movement, if we are inside the Mesh
	if (camFadeSensor->IsHit()) return;
	//1 Get HMD Device coordinates in TrackSpace relative to the TrackSpace's origin
	FVector CameraInTrackSpace = camera->GetRelativeLocation();
	//2 Create the 2D vector 
	FVector CameraInTrackSpace2D(CameraInTrackSpace.X, CameraInTrackSpace.Y, 0.f);
	//Calculate distance
	float Dist2D = CameraInTrackSpace2D.Size();
	if (Dist2D > vrChar->GetDeadZoneRadius())//Camera is outside the dead zone - start moving
	{
		FTransform actorWorld = vrChar->GetActorTransform();
		//Transform HMD location in the Track Space to Unreal Engine World Space
		FVector WorldDirVector = actorWorld.TransformVectorNoScale(CameraInTrackSpace2D);
		//Chaeck the Step Height, if it is greater then MaxSepHeight Stop movement
		if (vrChar->GetCurrentStepHeight() >= MaxStepHeight)
		{
			WorldDirVector = FVector::ZeroVector;
			stateMan->SwitchState(ELocomotionSpace::ELS_Physical);
			return;
		}
		FHitResult hit;
		if (CheckObstacles(vrChar, hit))//We hit obstacle
		{
			//Normal that is perpendicular to the Mesh Face
			FVector ImpactNormal = hit.ImpactNormal;
			FVector MovementDir = WorldDirVector.GetSafeNormal();

			float angle = GetAngleInDeg(MovementDir, -ImpactNormal);
			if (angle <= StopMovementAngleThreshold)
			{
				WorldDirVector = FVector::ZeroVector;//Stop Movement
				stateMan->SwitchState(ELocomotionSpace::ELS_Physical);
				return;
			}
			else
			{
				//Calculate vector along the Static Mesh to slide across
				WorldDirVector = FVector::VectorPlaneProject(MovementDir, ImpactNormal);
				FHitResult secondHit;
				if (CheckObstaclesInDirection(vrChar, WorldDirVector, secondHit))
				{
					WorldDirVector = FVector::ZeroVector;
					stateMan->SwitchState(ELocomotionSpace::ELS_Physical);
					return;
				}
			}
		}
		if (!WorldDirVector.IsNearlyZero())
		{
			if (IsSwiningArms(vrChar))//Run
			{
				vrChar->Run();
			}
			else//Walk
			{
				vrChar->Walk();
			}
			//Modify direction vector to slide across the floor normals
			FVector SlopeAdjustedWorldDirVector = AdjustInputForSlope(vrChar, WorldDirVector);
			//Call movement via UPawnFloatingMovement
			vrChar->Move(SlopeAdjustedWorldDirVector.GetSafeNormal(), DeltaTime);
		}
	}
	else
	{
		vrChar->StopMovement();
	}
}

bool UTrackingSpaceMovementComponent::IsSwiningArms(IVRCharacterInterface* vrChar)
{
	if (!vrChar) return false;
	UVelocitySensor* rightHandSensor = vrChar->GetMotionControllerVelocitySensor(true);
	if (!rightHandSensor) return false;
	UVelocitySensor* leftHandSensor = vrChar->GetMotionControllerVelocitySensor(false);
	if (!leftHandSensor) return false;
	float rightContrVelocity = rightHandSensor->GetVelocity().SizeSquared();
	float leftContrVelocity = leftHandSensor->GetVelocity().SizeSquared();
	return rightContrVelocity > SwiningThreshold * SwiningThreshold && leftContrVelocity > SwiningThreshold * SwiningThreshold;
}

FVector UTrackingSpaceMovementComponent::AdjustInputForSlope(IVRCharacterInterface* vrChar, const FVector& input)
{
	if (!vrChar) return input;
	UGroundHitSensor* groundHitSensor = vrChar->GetGroundHitSensor();
	if (!groundHitSensor) return input;
	if (!groundHitSensor->IsHit()) return input;
	return FVector::VectorPlaneProject(input, groundHitSensor->GetHit().ImpactNormal).GetSafeNormal() * input.Size();
}

bool UTrackingSpaceMovementComponent::RecalibrateTrackingSpaceOrient(IVRCharacterInterface* vrChar, float deltaTime)
{
	if (!vrChar || !EnableTrackingSpaceOrientationAdjustment) return true;
	UCapsuleComponent* caps = vrChar->GetCapsuleComponent();
	if (!caps) return true;	
	const FVector capsForward = caps->GetForwardVector();
	const FVector actorForward = vrChar->GetUnitAxisVector(EAxis::X);
	const FVector capsUp = caps->GetUpVector();
	const float angle = FMathUtility::GetAngleBetweenVectorsDeg(capsForward, actorForward, capsUp);

	FDebugHelper::DrawDebugMessage(12, 1, FColor::Green, FString::Printf(TEXT("Angle: %f"), angle));

	if (FMath::Abs(angle) > MinTrackSpaceRotThreshold)
	{
		UCameraComponent* cam = vrChar->GetVRCamera();
		if (!cam) return true;
		const FVector camLoc = cam->GetComponentLocation();
		const FVector actorLoc = vrChar->GetActorTransform().GetLocation();
		return false;
	}

	return true;
}
