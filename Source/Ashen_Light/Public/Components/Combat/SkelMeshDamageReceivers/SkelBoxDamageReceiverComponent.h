// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/Base/SkelMeshDamageReceiver.h"
#include "SkelBoxDamageReceiverComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API USkelBoxDamageReceiverComponent : public USkelMeshDamageReceiver
{
	GENERATED_BODY()
public:
	USkelBoxDamageReceiverComponent(const FObjectInitializer& init);
	
};
