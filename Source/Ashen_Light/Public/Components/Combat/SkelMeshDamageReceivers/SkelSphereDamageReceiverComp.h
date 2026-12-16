// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/Base/SkelMeshDamageReceiver.h"
#include "SkelSphereDamageReceiverComp.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API USkelSphereDamageReceiverComp : public USkelMeshDamageReceiver
{
	GENERATED_BODY()
public:
	USkelSphereDamageReceiverComp(const FObjectInitializer& init);
};
