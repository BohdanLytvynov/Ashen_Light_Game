// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/Base/StaticMeshDamageReceiver.h"
#include "StaticSphereDamageReceiverComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UStaticSphereDamageReceiverComponent : public UStaticMeshDamageReceiver
{
	GENERATED_BODY()
public:
	UStaticSphereDamageReceiverComponent(const FObjectInitializer& init);
};
