// Fill out your copyright notice in the Description page of Project Settings.


#include "Debug/VRMotionControllerEmulator.h"
#include "Subsystems/VRInteractionSubsystem.h"

// Sets default values
AVRMotionControllerEmulator::AVRMotionControllerEmulator(const FObjectInitializer& init) : Super(init)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	WorldMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("World Static Mesh"));
	WorldMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AVRMotionControllerEmulator::BeginPlay()
{
	UWorld* w = GetWorld();
	m_InGameWorld = w->IsGameWorld();
}

UVRInteractionSubsystem* AVRMotionControllerEmulator::GetVRInter() const
{
	if (!m_VRInter)
	{
		UWorld* w = GetWorld();
		if (!w) return m_VRInter;
		m_VRInter = w->GetSubsystem<UVRInteractionSubsystem>();
	}
	return m_VRInter;
}

void AVRMotionControllerEmulator::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	if (!m_InGameWorld || !VREmulationTarget) return;
	FName propName = PropertyChangedEvent.GetPropertyName();
	if (propName.IsNone()) return;
	UVRInteractionSubsystem* vrInter = GetVRInter();
	if (!vrInter) return;
	if (propName == GET_MEMBER_NAME_CHECKED(AVRMotionControllerEmulator, LeftGrabPressed))
	{
		vrInter->UpdatePlayerButtonState(VREmulationTarget, EVRControllerHand::Left, EVRButtonType::Grip, LeftGrabPressed);
		vrInter->UpdateVRAnimInstanceState(VREmulationTarget, EVRControllerHand::Left, EVRButtonType::Grip, LeftGrabPressed);
	}
	else if (propName == GET_MEMBER_NAME_CHECKED(AVRMotionControllerEmulator, RightGrabPressed))
	{
		vrInter->UpdatePlayerButtonState(VREmulationTarget, EVRControllerHand::Right, EVRButtonType::Grip, RightGrabPressed);
		vrInter->UpdateVRAnimInstanceState(VREmulationTarget, EVRControllerHand::Right, EVRButtonType::Grip, RightGrabPressed);
	}
	else if (propName == GET_MEMBER_NAME_CHECKED(AVRMotionControllerEmulator, LeftTriggerPressed))
	{
		vrInter->UpdatePlayerButtonState(VREmulationTarget, EVRControllerHand::Left, EVRButtonType::Trigger, LeftTriggerPressed);
		vrInter->UpdateVRAnimInstanceState(VREmulationTarget, EVRControllerHand::Left, EVRButtonType::Trigger, LeftTriggerPressed);
	}
	else if (propName == GET_MEMBER_NAME_CHECKED(AVRMotionControllerEmulator, RightTriggerPressed))
	{
		vrInter->UpdatePlayerButtonState(VREmulationTarget, EVRControllerHand::Right, EVRButtonType::Trigger, RightTriggerPressed);
		vrInter->UpdateVRAnimInstanceState(VREmulationTarget, EVRControllerHand::Right, EVRButtonType::Trigger, RightTriggerPressed);
	}
	else if (propName == GET_MEMBER_NAME_CHECKED(AVRMotionControllerEmulator, LeftPrimaryPressed))
	{
		vrInter->UpdatePlayerButtonState(VREmulationTarget, EVRControllerHand::Left, EVRButtonType::Primary, LeftPrimaryPressed);
	}
	else if (propName == GET_MEMBER_NAME_CHECKED(AVRMotionControllerEmulator, RightPrimaryPressed))
	{
		vrInter->UpdatePlayerButtonState(VREmulationTarget, EVRControllerHand::Right, EVRButtonType::Primary, RightPrimaryPressed);
	}
	else if (propName == GET_MEMBER_NAME_CHECKED(AVRMotionControllerEmulator, LeftSecondaryPressed))
	{
		vrInter->UpdatePlayerButtonState(VREmulationTarget, EVRControllerHand::Left, EVRButtonType::Secondary, LeftSecondaryPressed);
	}
	else if (propName == GET_MEMBER_NAME_CHECKED(AVRMotionControllerEmulator, RightSecondaryPressed))
	{
		vrInter->UpdatePlayerButtonState(VREmulationTarget, EVRControllerHand::Right, EVRButtonType::Secondary, RightSecondaryPressed);
	}
}
