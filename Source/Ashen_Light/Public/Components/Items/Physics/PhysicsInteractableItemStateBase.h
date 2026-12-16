// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Items/Base/InteractableItemStateBase.h"
#include "Dto/FStateCollisionSetting.h"
#include "PhysicsInteractableItemStateBase.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class ASHEN_LIGHT_API UPhysicsInteractableItemStateBase : public UInteractableItemStateBase
{
	GENERATED_BODY()
public:
	UPhysicsInteractableItemStateBase(const FObjectInitializer& init);	
protected:
	UPROPERTY(EditAnywhere, Category = "Default Collision State")
	TArray<FStateCollisionSetting> DefaultCollisionState;

	void ResetCollisionToDefault(UPrimitiveComponent* root);
};
