// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/Base/StaticMeshDamageReceiver.h"
#include "StaticCapsuleDamageReceiverComp.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UStaticCapsuleDamageReceiverComp : public UStaticMeshDamageReceiver
{
	GENERATED_BODY()
public:
	UStaticCapsuleDamageReceiverComp(const FObjectInitializer& init);
};
