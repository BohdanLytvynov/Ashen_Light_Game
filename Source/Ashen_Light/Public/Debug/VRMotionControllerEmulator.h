// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Dto/FVRControllerButtonsState.h"

#include "VRMotionControllerEmulator.generated.h"

UCLASS()
class ASHEN_LIGHT_API AVRMotionControllerEmulator : public AActor
{
	GENERATED_BODY()
	
public:
	// Sets default values for this actor's properties
	AVRMotionControllerEmulator(const FObjectInitializer& init);
	void BeginPlay() override;
	UPROPERTY(EditInstanceOnly, Category = "VR Emulation", meta = (ToolTip = "Can be used to bound VR Character to Emulator in code."))
	int32 Id = 1;
	UPROPERTY(EditInstanceOnly, Category = "VR Emulation", meta = (ToolTip = "Used to bind VR Character to the emulator in the editor."))
	APawn* VREmulationTarget;
protected:	
	UPROPERTY(EditInstanceOnly, Category = "VR Emulation | Grab")
	bool LeftGrabPressed = false;

	UPROPERTY(EditInstanceOnly, Category = "VR Emulation | Grab")
	bool RightGrabPressed = false;

	UPROPERTY(EditInstanceOnly, Category = "VR Emulation | Trigger")
	bool LeftTriggerPressed = false;

	UPROPERTY(EditInstanceOnly, Category = "VR Emulation | Trigger")
	bool RightTriggerPressed = false;

	UPROPERTY(EditInstanceOnly, Category = "VR Emulation | Primary")
	bool RightPrimaryPressed = false;

	UPROPERTY(EditInstanceOnly, Category = "VR Emulation | Primary")
	bool LeftPrimaryPressed = false;

	UPROPERTY(EditInstanceOnly, Category = "VR Emulation | Secondary")
	bool RightSecondaryPressed = false;

	UPROPERTY(EditInstanceOnly, Category = "VR Emulation | Secondary")
	bool LeftSecondaryPressed = false;

#pragma region Components
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* WorldMesh;
#pragma endregion


private:
	bool m_InGameWorld = false;
	mutable class UVRInteractionSubsystem* m_VRInter;
	UVRInteractionSubsystem* GetVRInter() const;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif // WITH_EDITOR
};
