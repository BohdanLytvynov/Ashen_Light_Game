// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ImpactPhysicalMaterial.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UImpactPhysicalMaterial : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	UImpactPhysicalMaterial(const FObjectInitializer& init);

	UPROPERTY(meta = (ToolTip = "Yield Strength Sigma [Pa] = [N / m^2]", ClampMin = "0.001"))
	float YieldStrength;

	UPROPERTY(meta = (ToolTip = "Thickness of the material [cm]", ClampMin = "0.001"))
	float LayerThickness;

	UPROPERTY(meta = (ToolTip = "Energy of destruction", ClampMin = "0.001"))
	float Gc;


};
