// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/VRCharacter/Movement/VRCharacterMovementStateBase.h"
#include "Interfaces/VRCharacterInterface.h"
#include "TrackingSpaceMovementComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UTrackingSpaceMovementComponent : public UVRCharacterMovementStateBase
{
	GENERATED_BODY()

public:
	UTrackingSpaceMovementComponent(const FObjectInitializer& init);
	void OnStateEnter() override;
	void OnStateTick(float DeltaTime) override;
	void BeginPlay() override;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VR Locomotion | Obstacle Detection", meta = (ClampMin = "0.0", ClampMax = "90.0"))
	float StopMovementAngleThreshold = 30.0f;

	UPROPERTY(EditAnywhere, Category = "VR Locomotion | Thresholds", meta = (DisplayName = "Swinging Threshold", ClampMin = "0.001", UIMin = "0.001"))
	float SwiningThreshold = 10.f;

	UPROPERTY(EditAnywhere, Category = "VR Triggers | Move")
	bool EnableMoveTrigger = true;

	UPROPERTY(EditAnywhere, Category = "VR Triggers | Move")
	EVRControllerHand MoveVRHand = EVRControllerHand::Right;

	UPROPERTY(EditAnywhere, Category = "VR Triggers | Move")
	EVRButtonType MoveVRButton = EVRButtonType::Primary;

	UPROPERTY(EditAnywhere, Category = "VR Tracking Space Orientation")
	float MinTrackSpaceRotThreshold = 1.f;

	UPROPERTY(EditAnywhere, Category = "VR Tracking Space Orientation")
	bool EnableTrackingSpaceOrientationAdjustment = false;
private:
	void HandleMovement(IVRCharacterInterface* vrChar, float DeltaTime);
	bool IsSwiningArms(IVRCharacterInterface* vrChar);
	FVector AdjustInputForSlope(IVRCharacterInterface* vrChar, const FVector& input);
	float MaxStepHeight = 0.f;
	bool RecalibrateTrackingSpaceOrient(IVRCharacterInterface* vrChar, float deltaTime);
};
