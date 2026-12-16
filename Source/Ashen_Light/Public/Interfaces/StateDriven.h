// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "StateDriven.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UStateDriven : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ASHEN_LIGHT_API IStateDriven
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	//Gets Actor World Transform
	virtual FTransform GetActorTransform() const = 0;
	virtual void SetNewActorLocation(const FVector& worldLocation, bool sweep, FHitResult* outHit, ETeleportType teleType) = 0;
	virtual void SetNewActorTransform(const FTransform& newTransform, bool sweep, FHitResult* outHit, ETeleportType teleType) = 0;
	virtual FVector GetUnitAxisVector(EAxis::Type axis) const = 0;
	virtual void SetRelativeLocation(const FVector& location) = 0;
	virtual void SetRelativeTransform(const FTransform& t) = 0;
};
