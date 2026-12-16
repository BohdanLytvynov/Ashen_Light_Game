// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/DamageReceiverComponent.h"
#include "SkelMeshDamageReceiver.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class ASHEN_LIGHT_API USkelMeshDamageReceiver : public UDamageReceiverComponent
{
	GENERATED_BODY()
public:
	USkelMeshDamageReceiver(const FObjectInitializer& init);
protected:
#pragma region Components

	UPROPERTY(VisibleAnywhere, Category = "DR Visualization")
	USkeletalMeshComponent* SkeletalMesh;

#pragma endregion

	virtual USceneComponent* GetMeshComponent() override
	{
		return SkeletalMesh;
	}
};
