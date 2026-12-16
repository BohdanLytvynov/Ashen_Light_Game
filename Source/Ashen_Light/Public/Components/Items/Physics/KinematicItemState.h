// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Items/Physics/PhysicsInteractableItemStateBase.h"
#include "KinematicItemState.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UKinematicItemState : public UPhysicsInteractableItemStateBase
{
	GENERATED_BODY()
public:
	UKinematicItemState(const FObjectInitializer& init);
	void OnStateEnter() override;
};
