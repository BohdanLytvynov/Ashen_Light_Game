// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Items/Base/InteractableItemStateBase.h"
#include "Interfaces/VRCharacterInterface.h"
#include "Components/VRCharacter/Sensors/MotionControllerHitSensor.h"
#include "Dto/FVRControllerButtonsState.h"
#include "Subsystems/VRInteractionSubsystem.h"
#include "Interfaces/Animations/IVRCharacterAnimInstance.h"

UInteractableItemStateBase::UInteractableItemStateBase(const FObjectInitializer& init) : Super(init)
{
	CurrentOpacity = 0.f;
}

IInteractable* UInteractableItemStateBase::GetContext()
{
	if (!m_interactable)
	{
		IStateDriven* context = Super::GetContext();
		if (!context) return m_interactable;
		m_interactable = Cast<IInteractable>(context);
	}

	return m_interactable;
}

UMaterialInstanceDynamic* UInteractableItemStateBase::GetMatInstance()
{
	if (!GlowMat)
	{
		IInteractable* inter = GetContext();
		if (!inter) return GlowMat;
		GlowMat = inter->GetGlowMaterialInstance();
	}
	return GlowMat;
}

void UInteractableItemStateBase::UpdateGlowMatOpacity(float targetOpacity, float DeltaTime, float interpConstant)
{
	UMaterialInstanceDynamic* glowMat = GetMatInstance();
	if (glowMat)
	{
		CurrentOpacity = FMath::Clamp(FMath::FInterpTo(CurrentOpacity, targetOpacity, DeltaTime, interpConstant), 0.f, 1.f);
		glowMat->SetScalarParameterValue(FName("Opacity"), CurrentOpacity);
	}
}

void UInteractableItemStateBase::UpdateGlowMatOpacity(float targetOpacity)
{
	UMaterialInstanceDynamic* glowMat = GetMatInstance();
	if (glowMat)
	{
		CurrentOpacity = targetOpacity;
		glowMat->SetScalarParameterValue(FName("Opacity"), CurrentOpacity);
	}
}

void UInteractableItemStateBase::AddItemToHitSensorIgnore(IInteractable* inter, EVRControllerHand hand)
{
	if (!inter || hand == EVRControllerHand::None) return;
	UMotionControllerHitSensor* hitSensor = inter->GetMotionControllerHitSensor(hand);
	if (!hitSensor) return;
	AActor* a = Cast<AActor>(inter->_getUObject());
	if (!a) return;
	hitSensor->AddIgnoredActor(a);
}

void UInteractableItemStateBase::RemoveItemFromHitSensorIgnore(IInteractable* inter, EVRControllerHand hand)
{
	if (!inter || hand == EVRControllerHand::None) return;
	UMotionControllerHitSensor* hitSensor = inter->GetMotionControllerHitSensor(hand);
	if (!hitSensor) return;
	AActor* a = Cast<AActor>(inter->_getUObject());
	if (!a) return;
	hitSensor->RemoveIgnoredActor(a);
}

void UInteractableItemStateBase::EnableMotionControllerHitSensor(IInteractable* inter, EVRControllerHand hand, bool enable)
{
	if (!inter || hand == EVRControllerHand::None) return;
	UMotionControllerHitSensor* hitSensor = inter->GetMotionControllerHitSensor(hand);
	if (!hitSensor) return;
	hitSensor->SetSensorEnable(enable);
}

bool UInteractableItemStateBase::GetControllerButtonsState(FVRControllerButtonsState& state, EVRControllerHand hand, APawn* itemOwner)
{
	if (hand == EVRControllerHand::None || !itemOwner) return false;
	UVRInteractionSubsystem* vr = GetVRInterSubsystem();
	if (!vr) return false;
	vr->GetVRControllerButtonsState(itemOwner, hand, state);
	return true;
}