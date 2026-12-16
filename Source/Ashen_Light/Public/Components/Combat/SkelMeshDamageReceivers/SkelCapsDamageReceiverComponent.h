// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/Base/SkelMeshDamageReceiver.h"
#include "SkelCapsDamageReceiverComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API USkelCapsDamageReceiverComponent : public USkelMeshDamageReceiver
{
	GENERATED_BODY()
public:
	USkelCapsDamageReceiverComponent(const FObjectInitializer& init);
};
