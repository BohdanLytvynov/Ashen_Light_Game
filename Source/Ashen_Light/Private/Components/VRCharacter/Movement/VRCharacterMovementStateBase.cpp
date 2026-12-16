// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/VRCharacter/Movement/VRCharacterMovementStateBase.h"
#include "Camera/CameraComponent.h"
#include "Components/Base/StateBlackboard.h"
#include "Components/Base/StateManagerComponent.h"
#include "Subsystems/VRInteractionSubsystem.h"
#include "Components/VRCharacter/Sensors/ObstacleSensor.h"
#include "Constants.h"

UVRCharacterMovementStateBase::UVRCharacterMovementStateBase(const FObjectInitializer& init) : Super(init)
{
}

bool UVRCharacterMovementStateBase::CanJump(IVRCharacterInterface* context) const
{
	UStateManagerComponent* stateManager = GetStateManager();
	if (!stateManager) return false;
	UStateBlackboard* global = stateManager->GetGlobalBlackboard();
	if (!global) return false;
	bool pendingJump;
	if (!global->TryGetValue(Constants::JumpState::PendingJumping, pendingJump) && pendingJump)
	{
		return false;
	}
	if (!context) return false;
	if (!context->IsGrounded()) return false;
	if (!EnableJumpTrigger)
	{
		//Check HMD delta
		UCameraComponent* camera = context->GetVRCamera();
		if (!camera) return false;
		float currentHeight = camera->GetRelativeLocation().Z;
		float initHeight = context->GetInitPlayerHeight();
		float delta = currentHeight - initHeight;
		if (delta <= JumpThreshold * 0.5f)
		{
			m_CanTriggerJump = true;
			return false;
		}
		return m_CanTriggerJump && (delta > JumpThreshold);
	}
	else
	{
		//Verify trigger was pressed
		//Get VR Interaction Subsystem
		UVRInteractionSubsystem* vrInter = GetVRInterSubsystem();
		if (!vrInter) return false;
		//Get current pawn
		APawn* p = Cast<APawn>(context->_getUObject());
		if (!p) return false;
		FVRControllerButtonsState bs;
		vrInter->GetVRControllerButtonsState(p, JumpVRHand, bs);
		return bs.IsButtonPressed(JumpVRButton);
	}
	
}

void UVRCharacterMovementStateBase::JumpPhysical(IVRCharacterInterface* vrChar)
{
	if (!vrChar) return;
	UStateManagerComponent* stateManager = GetStateManager();
	if (!stateManager) return;
	UStateBlackboard* global = stateManager->GetGlobalBlackboard();
	if (!global) return;
	m_CanTriggerJump = false;
	float gravConstant;
	if (!global->TryGetValue(Constants::Gravity::GravityConstant, gravConstant))
	{
		gravConstant = 980.f; //cm/sec^2
	}
	float velocity = FMath::Sqrt(gravConstant * 2 * JumpHeight);
	global->SetValue(Constants::Gravity::GlobalVerticalVelocity, velocity);
	global->SetValue(Constants::JumpState::PendingJumping, true);
	vrChar->MoveInstant(FVector(0.f, 0.f, 1.f), velocity);
}

bool UVRCharacterMovementStateBase::CheckTrackingSpaceMovement(UStateManagerComponent* stateManager, IVRCharacterInterface* context) const
{
	if (!m_init && stateManager)
	{
		UStateBlackboard* local = stateManager->GetBlackboard();
		if (local)
		{
			local->TryGetValue(Constants::LocomotionState::EnableMoveTrigger, EnableMoveTrigger);
			local->TryGetEnum(Constants::LocomotionState::MoveTriggerHand, MoveVRHand);
			local->TryGetEnum(Constants::LocomotionState::MoveTriggerButton, MoveVRButton);
		}
		m_init = true;
	}

	if (!EnableMoveTrigger) return false;
	if (!context) return false;
	APawn* p = Cast<APawn>(context->_getUObject());
	if (!p) return false;
	UVRInteractionSubsystem* vrInter = GetVRInterSubsystem();
	if (!vrInter) return false;
	FVRControllerButtonsState bs;
	vrInter->GetVRControllerButtonsState(p, MoveVRHand, bs);
	return bs.IsButtonPressed(MoveVRButton);
}

void UVRCharacterMovementStateBase::HandleJump(IVRCharacterInterface* vrChar)
{
	if (!vrChar) return;
	if (!CanJump(vrChar)) return;
	JumpPhysical(vrChar);
}

bool UVRCharacterMovementStateBase::CheckObstacles(IVRCharacterInterface* vrChar, FHitResult& outRes)
{
	if (!vrChar) return false;
	UObstacleSensor* sensor = vrChar->GetObstacleSensor();
	if (!sensor) return false;
	outRes = sensor->GetHit();
	return sensor->IsHit();
}

bool UVRCharacterMovementStateBase::CheckObstaclesInDirection(IVRCharacterInterface* vrChar, FVector normDir, FHitResult& outRes)
{
	if (!vrChar) return false;
	UObstacleSensor* sensor = vrChar->GetObstacleSensor();
	if (!sensor) return false;
	sensor->SetScanDirection(normDir);
	sensor->DoScan(1.f);
	outRes = sensor->GetHit();
	return sensor->IsHit();
}

float UVRCharacterMovementStateBase::GetAngleInDeg(const FVector& v1, const FVector& v2) const
{
	return FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(FVector::DotProduct(v1, v2), -1.f, 1.f)));
}

FVector UVRCharacterMovementStateBase::GetObstacleScanDirection(IVRCharacterInterface* vrChar) const
{
	if (!vrChar) return FVector::ZeroVector;
	UObstacleSensor* sensor = vrChar->GetObstacleSensor();
	if (!sensor) return FVector::ZeroVector;
	return sensor->GetScanDirection();
}
