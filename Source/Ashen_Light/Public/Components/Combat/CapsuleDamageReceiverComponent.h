// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/DamageReceiverComponent.h"
#include "CapsuleDamageReceiverComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UCapsuleDamageReceiverComponent : public UDamageReceiverComponent
{
	GENERATED_BODY()
public:
	UCapsuleDamageReceiverComponent(const FObjectInitializer& init);
};
