// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/DamageProtectionComponent.h"
#include "BoxDamageProtectionComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UBoxDamageProtectionComponent : public UDamageProtectionComponent
{
	GENERATED_BODY()
public:
	UBoxDamageProtectionComponent(const FObjectInitializer& init);
};
