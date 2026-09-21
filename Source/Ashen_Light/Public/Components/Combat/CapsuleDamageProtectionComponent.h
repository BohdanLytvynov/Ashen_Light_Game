// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/DamageProtectionComponent.h"
#include "CapsuleDamageProtectionComponent.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UCapsuleDamageProtectionComponent : public UDamageProtectionComponent
{
	GENERATED_BODY()
public:
	UCapsuleDamageProtectionComponent(const FObjectInitializer& init);
};
