// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Dto/DamageContext.h"
#include "DamageReceiver.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UDamageReceiver : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ASHEN_LIGHT_API IDamageReceiver
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	/// <summary>
	/// Responsible for sending damage to the Object that was hit by the Kinetic Impact
	/// </summary>
	/// <param name="context">Damage Properties</param>
	/// <returns>The amount of the Ek in [J] that must be sent to the next layer</returns>
	virtual float HandleDamage(const FDamageContext& context) = 0;
};
