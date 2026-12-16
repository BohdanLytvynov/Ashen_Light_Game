// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Items/Interaction/IdleInteractionState.h"
#include "Components/Base/StateManagerComponent.h"
#include "Interfaces/Animations/IVRCharacterAnimInstance.h"
#include "Subsystems/VRInteractionSubsystem.h"
#include "Constants.h"

UIdleInteractionState::UIdleInteractionState(const FObjectInitializer& init) : Super(init)
{
}

void UIdleInteractionState::OnStateTick(float DeltaTime)
{	
	if (CurrentOpacity <= 0.f) return;
	UpdateGlowMatOpacity(0.f, DeltaTime, OpacityInterpConstantExit);
}

void UIdleInteractionState::OnStateEnter()
{
	Super::OnStateEnter();
	IInteractable* inter = GetContext();
	if (!inter) return;	
	//Update Opacity when we enter this State
	UMaterialInstanceDynamic* matInst = inter->GetGlowMaterialInstance();
	if (matInst)
		matInst->GetScalarParameterValue(FHashedMaterialParameterInfo("Opacity"), CurrentOpacity);
	//We release item and Hand ik must prevent the penitration
	RemoveItemFromHitSensorIgnore(inter, EVRControllerHand::Left);
	RemoveItemFromHitSensorIgnore(inter, EVRControllerHand::Right);
	//Enable Motion Controller hit sensors 
	EnableMotionControllerHitSensor(inter, EVRControllerHand::Left, true);
	EnableMotionControllerHitSensor(inter, EVRControllerHand::Right, true);
	UStateManagerComponent* stateManager = GetStateManager();
	if (stateManager)
	{
		const EItemInteractiveState prevState = stateManager->GetPrevState<EItemInteractiveState>();
		const bool wasInteracting = (prevState == EItemInteractiveState::EIIS_Grab ||
			prevState == EItemInteractiveState::EIIS_Pulling);
		if (wasInteracting)
		{
			inter->SwitchPhysicsManager(EItemPhysicsState::EIGS_SimulatePhysics);
		}
	}
	UMeshComponent* mesh = inter->GetMesh();
	if (mesh)
	{
		mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	IVRCharacterAnimInstanceInterface* anim = inter->GetVRCharacterAnimInstanceInterface();
	if (anim)
	{
		anim->EnableHandAdjustment(true, false);
		anim->EnableHandAdjustment(false, false);
		anim->ClearHandAdjustments(true);
		anim->ClearHandAdjustments(false);
	}
	inter->ResetState();
}
