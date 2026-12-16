// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/Base/StaticMeshDamageReceiver.h"
#include "StaticBoxDamageReceiverComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UStaticBoxDamageReceiverComponent : public UStaticMeshDamageReceiver
{
	GENERATED_BODY()
public:
	UStaticBoxDamageReceiverComponent(const FObjectInitializer& init);
};
