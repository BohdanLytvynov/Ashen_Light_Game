// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/DamageReceiverComponent.h"
#include "StaticMeshDamageReceiver.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class ASHEN_LIGHT_API UStaticMeshDamageReceiver : public UDamageReceiverComponent
{
	GENERATED_BODY()
public:
	UStaticMeshDamageReceiver(const FObjectInitializer& init);

protected:
#pragma region Components

	UPROPERTY(VisibleAnywhere, Category = "DR Visualization")
	UStaticMeshComponent* StaticMesh;

#pragma endregion
	virtual USceneComponent* GetMeshComponent() override { return StaticMesh; }

};
