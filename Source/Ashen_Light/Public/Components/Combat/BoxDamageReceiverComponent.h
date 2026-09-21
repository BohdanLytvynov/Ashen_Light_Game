// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/DamageReceiverComponent.h"
#include "BoxDamageReceiverComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UBoxDamageReceiverComponent : public UDamageReceiverComponent
{
	GENERATED_BODY()
public:
	UBoxDamageReceiverComponent(const FObjectInitializer& init);
};
