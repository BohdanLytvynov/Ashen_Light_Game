// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/DamageReceiverComponent.h"
#include "SphereDamageReceiverComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API USphereDamageReceiverComponent : public UDamageReceiverComponent
{
	GENERATED_BODY()
public:
	USphereDamageReceiverComponent(const FObjectInitializer& init);
};
