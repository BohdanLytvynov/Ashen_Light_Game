// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/CharacterBase.h"
#include "Enums.h"
#include "Interfaces/VRCharacterInterface.h"
#include "Interfaces/PhysicsBody.h"
#include "VRCharacter.generated.h"
/**
 * 
 */

UCLASS()
class ASHEN_LIGHT_API AVRCharacter : public APawn, public IVRCharacterInterface, public IPhysicsBody
{
	GENERATED_BODY()
	/// <summary>
	/// Ctor
	/// </summary>
	/// <param name="init">Object Initializer</param>
	AVRCharacter(const FObjectInitializer& init);

protected:
	/// <summary>
	/// Called when the game starts
	/// </summary>
	virtual void BeginPlay() override;

	/// <summary>
	/// Called when the game ends
	/// </summary>
	/// <param name="EndPlayReason"></param>
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

#pragma region Components

	UPROPERTY(VisibleAnywhere, meta = (ToolTip = "Origin of the Tracking Space. Camera Component moves in this coordinate space."))
	class USceneComponent* TrackingSpaceOrigin;

	UPROPERTY(VisibleAnywhere, meta = (ToolTip = "VRCamera that will follow the VR Device in a Tracking Space"))
	class UCameraComponent* CameraComponent;

	UPROPERTY(VisibleDefaultsOnly, meta = (ToolTip = "Collision Capsule"))
	class UCapsuleComponent* CapsuleCollisionComponent;

	UPROPERTY(VisibleAnywhere)
	class UMotionControllerComponent* RightMotionController;

	UPROPERTY(VisibleAnywhere)
	UMotionControllerComponent* LeftMotionController;

	UPROPERTY(VisibleAnywhere)
	class UWidgetInteractionComponent* WidgetInteractionLeft;

	UPROPERTY(VisibleAnywhere)
	UWidgetInteractionComponent* WidgetInteractionRight;

	UPROPERTY(VisibleAnywhere)
	class UDecalComponent* DeadZoneDecalComponent;

	UPROPERTY(VisibleAnywhere)
	UDecalComponent* ActiveZoneComponent;

	UPROPERTY(VisibleAnywhere)
	UDecalComponent* PlayerAnchorDecalComponent;

	UPROPERTY(VisibleAnywhere)
	class UFloatingPawnMovement* PawnMovement;

	UPROPERTY(VisibleAnywhere)
	class UStaticMeshComponent* CameraFadeComponent;

	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* SkeletalMeshComponent;

	UPROPERTY(Transient)
	class UMaterialInstanceDynamic* FadeDynamicMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "VR Camera Fade Material")
	class UMaterialInterface* FadeMaterialBase;

	//---State Managers---

	UPROPERTY(VisibleAnywhere)
	class UStateManagerComponent* LocomotionStateManager;

	UPROPERTY(VisibleAnywhere)
	UStateManagerComponent* GravityStateManager;

	UPROPERTY()
	class UStateBlackboard* GlobalStateBlackboard;

	//---State Components

	UPROPERTY(VisibleAnywhere)
	class UPhysicalMovementComponent* PhysicalMovementComponent;

	UPROPERTY(VisibleAnywhere)
	class UTrackingSpaceMovementComponent* TrackingSpaceMovementComponent;

	UPROPERTY(VisibleAnywhere)
	class UGroundedStateComponent* GroundedStateComponent;

	UPROPERTY(VisibleAnywhere)
	class UInAirStateComponent* InAirStateComponent;

	UPROPERTY(VisibleAnywhere)
	class UInMeshStateComponent* InMeshStateComponent;

	UPROPERTY(VisibleAnywhere)
	class UClimbingStateComponent* ClimbingStateComponent;

	//---Sensors---

	UPROPERTY(VisibleAnywhere)
	class UCameraFadeSensor* CameraFadeSensor;

	UPROPERTY(VisibleAnywhere)
	class UGroundHitSensor* GroundHitSensor;

	UPROPERTY(VisibleAnywhere)
	UGroundHitSensor* GroundHitSensor_2;//We use it to calculate the current step height

	UPROPERTY(VisibleAnywhere)
	class UVelocitySensor* CameraVelocitySensor;

	UPROPERTY(VisibleAnywhere)
	UVelocitySensor* RightMotionControllerVelocitySensor;

	UPROPERTY(VisibleAnywhere)
	UVelocitySensor* LeftMotionControllerVelocitySensor;

	UPROPERTY(VisibleAnywhere)
	class UObstacleSensor* ObstacleSensor;

	UPROPERTY(VisibleAnywhere)
	class UMotionControllerHitSensor* LeftMotionControllerHitSensor;

	UPROPERTY(VisibleAnywhere)
	UMotionControllerHitSensor* RightMotionControllerHitSensor;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* LeftMotionControllerHitTarget;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* RightMotionControllerHitTarget;
	
	UPROPERTY(VisibleAnywhere)
	class UHitDetectionSensor* RightHitDetectionSensor;

	UPROPERTY(VisibleAnywhere)
	UHitDetectionSensor* LeftHitDetectionSensor;

	//UI
	//UPROPERTY(VisibleAnywhere)

	//Attributes
	UPROPERTY(VisibleAnywhere)
	class UVRCharacterAttributeComponent* CharacterAttributeComponent;

#pragma endregion

#pragma region UPROPERTIES

	UPROPERTY(EditAnywhere, Category = "VR Offsets")
	float CapsuleSyncInterpConstant = 10.f;

	UPROPERTY(EditAnywhere, Category = "VR SImulation", meta = (ToolTip = "If true - try to find emulator where VREmulatorId == Id of the Emulator in the World"))
	bool EnableInputEmulation = false;

	UPROPERTY(EditAnywhere, Category = "VR Simulation", meta = (ToolTip = "Used to bind the VRMotionControllerEmulator to the current VR Character"))
	int32 VREmulatorId = 1;

	UPROPERTY(EditAnywhere, Category = "VR Simulation", meta = (ToolTip = "Player height that will be used in Simulation"))
	float PlayerPreviewHeight = 185.f;

	UPROPERTY(EditAnywhere, Category = "VR Mesh", meta = (ToolTip="Mesh rotation threshold. [deg]"))
	float MeshRotationAngle = 30.f;

	UPROPERTY(EditAnywhere, Category = "VR Mesh", meta = (ToolTip = "Mesh min rotation threshold"))
	float MinMeshRotationAngle = 0.5f;

	UPROPERTY(EditAnywhere, Category = "VR Mesh")
	float MeshRotInterpConstant = 20.f;

	UPROPERTY(EditAnywhere, Category = "VR Mesh")
	float MeshSyncThreshold = 5.f;

#pragma endregion

#pragma region UFunctions
	UFUNCTION()
	void OnHMD_Recentered();

	UFUNCTION(BlueprintCallable)
	void RecenterTrackingSpaceToLocation(FVector TargetWorldLocation);

	UFUNCTION(BlueprintCallable)
	void RecenterTrackingSpaceToActor();
#pragma endregion


#pragma region C++ Functions
	/// <summary>
	/// Lazly get the VRCharacterAnimInstance
	/// </summary>
	/// <returns></returns>
	class UVRCharacterAnimInstance* GetCharAnimInstance() const;

	/// <summary>
	/// Set all Input actions binding here
	/// </summary>
	/// <param name="PlayerInputComponent">Component where we perform binding</param>
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

#pragma region Input Actions Binding

	///----HAND GRABS----

	/// <summary>
	/// Called when we press Right Grab Button
	/// </summary>
	virtual void OnRightGrabButtonPressed();
	/// <summary>
	/// Called when we release right grab button
	/// </summary>
	virtual void OnRightGrabButtonReleased();
	/// <summary>
	/// Called when we press left grab button
	/// </summary>
	virtual void OnLeftGrabButtonPressed();
	/// <summary>
	/// Called when we release left grab button
	/// </summary>
	virtual void OnLeftGrabButtonReleased();

	///---MENU BUTTONS---

	virtual void OnLeftMenuButtonPressed();
	virtual void OnLeftMenuButtonReleased();
	virtual void OnRightMenuButtonPressed();
	virtual void OnRightMenuButtonReleased();

	///---Reset VR---
	virtual void OnResetVRPressed() {}
	virtual void OnResetVRReleased() {}

	///----HAND TRIGGERS----

	/// <summary>
	/// Called when we press right hand trigger
	/// </summary>
	virtual void OnRightTriggerButtonPressed();
	/// <summary>
	/// Called when we release right hand trigger
	/// </summary>
	virtual void OnRightTriggerButtonReleased();
	/// <summary>
	/// Called when we press left hand trigger
	/// </summary>
	virtual void OnLeftTriggerButtonPressed();
	/// <summary>
	/// Called when we release left hand trigger
	/// </summary>
	virtual void OnLeftTriggerButtonReleased();

	///----PRIMARY BUTTONS----

	virtual void OnLeftPrimaryButtonPressed();
	virtual void OnLeftPrimaryButtonReleased();
	virtual void OnRightPrimaryButtonPressed();
	virtual void OnRightPrimaryButtonReleased();

	///---SECONDARY BUTTONS---

	virtual void OnLeftSecondaryButtonPressed();
	virtual void OnLeftSecondaryButtonReleased();
	virtual void OnRightSecondaryButtonPressed();
	virtual void OnRightSecondaryButtonReleased();

	///---Thumbsticks---

	virtual void OnLeftThumbstickPressed();
	virtual void OnLeftThumbstickReleased();
	virtual void OnRightThumbstickPressed();
	virtual void OnRightThumbstickReleased();

	///---GRAB AXIS---

	virtual void OnLeftGrabAxisChanged(float value);
	virtual void OnRightGrabAxisChanged(float value);

	///---THUMBSTICK AXIS---

	virtual void OnLeftThumbstickXChanged(float value);
	virtual void OnLeftThumbstickYChanged(float value);
	virtual void OnRightThumbstickXChanged(float value);
	virtual void OnRightThumbstickYChanged(float value);

	///---TRIGGER AXIS---
	virtual void OnLeftTriggerAxisChanged(float value);
	virtual void OnRightTriggerAxisChanged(float value);

	///---PRIMARY BUTTON AXIS---
	virtual void OnRightPrimaryButtonAxisChanged(float value);
	virtual void OnLeftPrimaryButtonAxisChanged(float value);

	///---SECONDARY BUTTON AXIS---
	virtual void OnRightSecondaryButtonAxisChanged(float value);
	virtual void OnLeftSecondaryButtonAxisChanged(float value);
#pragma endregion

	/// <summary>
	/// During playing the height of the player changes. And here we resize ze Physics collision capsule component, and we also ensure that 
	/// capsule is moved to the floor. And also we need to move Skeletal mesh down for -Capsule Half Height
	/// </summary>
	void RecalibrateCapsuleAndMeshComponent();
	/// <summary>
	/// Sets the configuration for Decals
	/// </summary>
	/// <param name="decal">Pointer to the decal</param>
	/// <param name="thicknes">the length of the X Axis of the decal</param>
	/// <param name="r">Decal radius</param>
	/// <param name="redraw">Redraw decal in force mode?</param>
	void ConfigureDecalSize(UDecalComponent* decal, float thicknes, float r, bool redraw = false);
	/// <summary>
	/// Adds message to the screen
	/// </summary>
	/// <param name="msg">Message to display</param>
	void DrawMsg(const FString& msg);
	/// <summary>
	/// Updates capsule component position according to the camera position in the Tracking Space
	/// </summary>
	void UpdateCapsuleComponentPosition(float DeltaTime);
	/// <summary>
	/// Rotates Skeletal mesh according to HMD orientation
	/// </summary>
	/// <param name="DeltaTime"></param>
	void ApplyRotationFromCameraToCapsule(float DeltaTime);
#pragma endregion

#pragma region Editor Callable functions

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	/// <summary>
	/// Gets Ground Velocity and the divides it by RunSpeed
	/// </summary>
	/// <returns>[0 ; 1] Ground Velocity Ratio</returns>
	float GetGroundVelocityRatio() const;
	AActor* GetObstacle(bool& outHit, FHitResult& ouHitResult) const;
	bool GetGroundHit(FHitResult& hit) const;
#pragma region IVRCharacterInterface
	virtual FVector GetUnitAxisVector(EAxis::Type axis) const override;
	virtual void SetRelativeLocation(const FVector& location) override;
	virtual void SetRelativeTransform(const FTransform& t) override;
	float GetCurrentStepHeight() const override;
	virtual void Move(const FVector& normDir, float deltaTime) override;
	virtual void MoveInstant(const FVector& dir, float value) override;
	/// <summary>
	/// Stops all the movement immediatly
	/// </summary>
	virtual void StopMovement() override;
	/// <summary>
	/// Sets the Walk speed to UPawnFloatingMovement
	/// </summary>
	virtual void Walk() override;
	/// <summary>
	/// Sets the Run speed to UPawnFloatingMovement
	/// </summary>
	virtual void Run() override;
	virtual UCapsuleComponent* GetCapsuleComponent() const override
	{
		return CapsuleCollisionComponent;
	}
	virtual UCameraComponent* GetVRCamera() const override
	{
		return CameraComponent;
	}
	virtual USkeletalMeshComponent* GetSkeletalMesh() const override
	{
		return SkeletalMeshComponent;
	}
	virtual UMotionControllerComponent* GetMotionController(bool right) const override
	{
		return right ? RightMotionController : LeftMotionController;
	}
	UMotionControllerHitSensor* GetMotionControllerHitSensor(bool right) const override;
	virtual class UObstacleSensor* GetObstacleSensor() const override;
	virtual class UVelocitySensor* GetCameraVelocitySensor() const override;
	virtual UVelocitySensor* GetMotionControllerVelocitySensor(bool right) const override;
	/// <summary>
	/// Do we do crouching. Calculated by comparing the difference between the player height and current camera Z position.
	/// </summary>
	/// <param name="crouchDepth">Calculated depth of the crouch. Can be used in IK Calculation</param>
	/// <returns></returns>
	virtual bool IsCrouching(float* crouchDepth = nullptr) const;
	virtual float GetDeadZoneRadius() const;
	virtual FTransform GetActorTransform() const override;
	virtual class UCameraFadeSensor* GetCameraFadeSensor() const override;
	bool IsClimbing() const override { return false; } //TO DO
	virtual class UGroundHitSensor* GetGroundHitSensor() const override;
	bool IsGrounded() const override;
	virtual void SetNewActorLocation(const FVector& worldLocation, bool sweep, FHitResult* outHit, ETeleportType teleType) override;
	virtual float GetInitPlayerHeight() const
	{
		return InitialPlayerHeight;
	}
	/// <summary>
	/// Apply camera fade effect to the special fade plane
	/// </summary>
	void ApplyCameraFade(float cameraFadeOpacity);
	bool IsJumping() const;
	void SetNewActorTransform(const FTransform& newTransform, bool sweep, FHitResult* outHit, ETeleportType teleType) override;
	class IVRCharacterAnimInstanceInterface* GetAnimInstanceAsInterface() const;
#pragma endregion

#pragma region IPhysicsBody

	virtual float GetMass() const override;

#pragma endregion

private:
	float InitialPlayerHeight;//Height of the player that was calculated during the first start of the game
	mutable UVRCharacterAnimInstance* VRCharacterAnimInstance;
	bool m_initAnimInstance;
	bool IsRotatingCapsule;
	bool m_InSimulation = false;
	void InitializeAnimInstance();
	UPROPERTY()
	TArray<AActor*> m_ActorsToIgnore;
	class UVRInteractionSubsystem* VRInteractionSubSystem;
	FVector TargetCapsuleLoc;
	UVRInteractionSubsystem* GetVRSubSystem();
	void UpdateVRControllerButtonState(EVRControllerHand hand, EVRButtonType butType, bool bIsPressed);
	void UpdadeVRControllerAxisState(EVRControllerHand hand, EVRButtonType butType, float axisValue);
	void UpdateVRControllerThumbstickAxis(EVRControllerHand hand, float axisValue, bool xAxis);
	void UpdateVRControllerTouchState(EVRControllerHand hand, EVRButtonType butType, bool bIsTouched);
	void UpdateVRAnimInstanceGripState(bool right, bool pressed);
	void UpdateVRAnimInstanceTriggerState(bool right, bool pressed);
	void UpdateTrackingSpaceOrientation(float deltaTime);
	void OnHMDRecenterFinished();
	FVector CurrVelocity = FVector::ZeroVector;
	float CachedGroundHitSensor2OffsetLength = 0.f;
};
