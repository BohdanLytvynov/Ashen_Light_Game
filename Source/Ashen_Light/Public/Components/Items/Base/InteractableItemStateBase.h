// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/StateComponentBase.h"
#include "Interfaces/Items/Interactable.h"
#include "InteractableItemStateBase.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UInteractableItemStateBase : public UStateComponentBase
{
	GENERATED_BODY()
public:
	UInteractableItemStateBase(const FObjectInitializer& init);
	IInteractable* GetContext() override;
protected:
	float CurrentOpacity;
	UMaterialInstanceDynamic* GetMatInstance();
	virtual void UpdateGlowMatOpacity(float targetOpacity, float DeltaTime, float interpConstant);
	virtual void UpdateGlowMatOpacity(float targetOpacity);
	FORCEINLINE void AddItemToHitSensorIgnore(IInteractable* inter, EVRControllerHand hand);
	FORCEINLINE void RemoveItemFromHitSensorIgnore(IInteractable* inter, EVRControllerHand hand);
	/// <summary>
	/// Converts VR Hand to bool
	/// </summary>
	/// <param name="hand">Hand for convertion</param>
	/// <param name="outHand">Converted hand to bool. True - right, False - left</param>
	/// <returns>True if convertion succeded</returns>
	FORCEINLINE bool VRHandToBool(EVRControllerHand hand, bool& outHand) const
	{
		if (hand == EVRControllerHand::None) return false;
		outHand = hand == EVRControllerHand::Right;
		return true;
	}
	FORCEINLINE void EnableMotionControllerHitSensor(IInteractable* inter, EVRControllerHand hand, bool enable);
	FORCEINLINE bool GetControllerButtonsState(FVRControllerButtonsState& state, EVRControllerHand hand, APawn* itemOwner);
private:
	IInteractable* m_interactable;
	UMaterialInstanceDynamic* GlowMat;
};
