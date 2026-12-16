// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Items/Base/InteractableItemStateBase.h"
#include "Enums.h"
#include "GrabItemInteractionState.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UGrabItemInteractionState : public UInteractableItemStateBase
{
	GENERATED_BODY()
public:
	UGrabItemInteractionState(const FObjectInitializer& init);
	void OnStateEnter() override;
	void OnStateTick(float DeltaTime) override;
protected:
	UPROPERTY(EditAnywhere, Category = "Grab State Component")
	float HandDistanceExchangeThreshold = 20.f;

	UPROPERTY(EditAnywhere, Category = "Grab State Component")
	EItemGripType ItemGripBehavior = EItemGripType::EIGT_SocketAttach;

	UPROPERTY(EditAnywhere, Category = "Grab State Component")
	bool EnableSecondarySocket = false;

	UPROPERTY(EditAnywhere, Category = "Grab State Component")
	float SecondarySocketGrabThreshold = 5.f;

	UPROPERTY(EditAnywhere, Category = "Grab State Component")
	EItemSocketMappingMode ItemSocketMappingMode = EItemSocketMappingMode::EISM_AxisSymmetrical;
private:
	UPROPERTY()
	APawn* m_OwningActor;
	USkeletalMeshComponent* m_ownersSkelMesh;
	/// <summary>
	/// Attaches an IInteractable item to the primary or secondary socket of the object
	/// </summary>
	/// <param name="inter"> - Interactable item</param>
	/// <param name="hand"> - Hand that grabs an Item</param>
	/// <param name="primary"> - True - if we want to attach to the primary socket, else - to secondary socket</param>
	/// <returns>True if attachment was successful</returns>
	bool TryAttachBySocket(IInteractable* inter, EVRControllerHand hand, bool primary);
	bool TryDetachBySocket(IInteractable* inter);
	EVRHandleType m_currHandle = EVRHandleType::EVRHT_None;
	void HandleOneHandedSimpleGrip(IInteractable* inter, class UStateManagerComponent* stateManager, EVRControllerHand primHand);
	void HandleTwoHandedGrip();
	FORCEINLINE EVRControllerHand GetSecondaryHand(EVRControllerHand primary, APawn* owner) const;
	bool GetItemsGrabSocket(EVRControllerHand hand) const;
};
