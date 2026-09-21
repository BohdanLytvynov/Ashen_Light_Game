// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/DamageProtectionComponent.h"
#include "SphereDamageProtectionComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API USphereDamageProtectionComponent : public UDamageProtectionComponent
{
	GENERATED_BODY()
public:
	USphereDamageProtectionComponent(const FObjectInitializer& init);
};
