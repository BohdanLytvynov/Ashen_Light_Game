// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/VRCharacter/Base/VRCharacterComponentBase.h"
#include "Enums.h"
#include "VRCharacterMovementStateBase.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UVRCharacterMovementStateBase : public UVRCharacterComponentBase
{
	GENERATED_BODY()
public:
	UVRCharacterMovementStateBase(const FObjectInitializer& init);
protected:
	UPROPERTY(EditAnywhere, Category = "VR Triggers | Jump", meta = (ToolTip = "Defines the way that will call jump. If true - set controller and button. If false jump will be triggered by HMD head Z delta."))
	bool EnableJumpTrigger = false;

	UPROPERTY(EditAnywhere, Category = "VR Triggers | Jump")
	EVRControllerHand JumpVRHand = EVRControllerHand::None;

	UPROPERTY(EditAnywhere, Category = "VR Triggers | Jump")
	EVRButtonType JumpVRButton = EVRButtonType::None;

	UPROPERTY(EditAnywhere, Category = "VR Locomotion")
	float JumpHeight = 80.f;

	UPROPERTY(EditAnywhere, Category = "VR Locomotion")
	float JumpThreshold = 20.f;

	void HandleJump(IVRCharacterInterface* vrChar);
	mutable bool m_CanTriggerJump;
	virtual bool CanJump(IVRCharacterInterface* context) const;
	virtual void JumpPhysical(IVRCharacterInterface* vrChar);
	bool CheckTrackingSpaceMovement(UStateManagerComponent* stateManager, IVRCharacterInterface* context) const;
	bool CheckObstacles(IVRCharacterInterface* vrChar, FHitResult& outRes);
	bool CheckObstaclesInDirection(IVRCharacterInterface* vrChar, FVector normDir, FHitResult& outRes);
	FORCEINLINE float GetAngleInDeg(const FVector& v1, const FVector& v2) const;
	FVector GetObstacleScanDirection(IVRCharacterInterface* vrChar) const;
private:
	//Will be calculated during first call
	mutable bool m_init = false;
	mutable bool EnableMoveTrigger = true;
	mutable EVRControllerHand MoveVRHand = EVRControllerHand::None;
	mutable EVRButtonType MoveVRButton = EVRButtonType::None;
};
