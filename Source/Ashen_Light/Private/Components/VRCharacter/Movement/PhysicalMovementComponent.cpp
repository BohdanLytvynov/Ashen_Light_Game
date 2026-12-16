// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/VRCharacter/Movement/PhysicalMovementComponent.h"
#include <Components/Base/StateBlackboard.h>
#include <Components/Base/StateManagerComponent.h>
#include "Components/VRCharacter/Sensors/GroundHitSensor.h"
#include "Components/CapsuleComponent.h"
#include <Constants.h>
#include "Enums.h"
#include "DrawDebugHelpers.h"


UPhysicalMovementComponent::UPhysicalMovementComponent(const FObjectInitializer& init) : Super(init)
{
	m_CanTriggerJump = true;
}

void UPhysicalMovementComponent::OnStateEnter()
{
	//When we have the Physical movement State - we should stop all movement
	IVRCharacterInterface* vrChar = GetContext();	
	if (vrChar)
	{
		vrChar->StopMovement();
	}
	UStateManagerComponent* stateMan = GetStateManager();
	if (!stateMan) return;
	TryGetLocalBlackBoardValue(stateMan, Constants::LocomotionState::StopMovementAngleThreshold, StopMovementAngleThreshold);
}

void UPhysicalMovementComponent::OnStateTick(float DeltaTime)
{
	IVRCharacterInterface* inter = GetContext();
	UStateManagerComponent* stateMan = GetStateManager();
	UCameraComponent* camera = inter->GetVRCamera();
	if (!inter || !stateMan || !camera) return;
	float dh = inter->GetCurrentStepHeight();
	if (dh > MaxStepHeight)
	{
		SetGlobalBlackBoardValue(stateMan, Constants::LocomotionState::MeshSync, false);
	}
	else
	{
		SetGlobalBlackBoardValue(stateMan, Constants::LocomotionState::MeshSync, true);
	}
	Super::HandleJump(inter);
	bool inMesh = false;
	TryGetGlobalBlackBoardValue(stateMan, Constants::LocomotionState::InMesh, inMesh);
	if (!inMesh && CheckTrackingSpaceMovement(stateMan, inter))
	{
		FHitResult hit;
		if (CheckObstacles(inter, hit))
		{
			//We got an obstacle
			const FVector scanDir = GetObstacleScanDirection(inter);
			float angle = GetAngleInDeg(scanDir, -hit.ImpactNormal);
			if (angle >= StopMovementAngleThreshold)
			{
				//Can move
				//Will glide across the normals of the obstacle
				stateMan->SwitchState(ELocomotionSpace::ELS_TrackingSpace);
			}
		}
		else
		{
			//Can move
			//Need to switch to the Tracking Space Movement
			stateMan->SwitchState(ELocomotionSpace::ELS_TrackingSpace);
		}
	}
}

void UPhysicalMovementComponent::BeginPlay()
{
	UStateManagerComponent* stateManager = GetStateManager();
	if (!stateManager) return;
	UStateBlackboard* global = stateManager->GetGlobalBlackboard();
	if (!global) return;
	global->SetValue(Constants::Gravity::GlobalVerticalVelocity, 0.f);
	global->SetValue(Constants::JumpState::PendingJumping, false);
	global->SetValue(Constants::LocomotionState::MeshSync, false);
	global->SetValue(Constants::LocomotionState::MaxStepHeight, MaxStepHeight);
}