// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FStateCollisionSetting.generated.h"
/**
 * 
 */
USTRUCT(BlueprintType)
struct ASHEN_LIGHT_API FStateCollisionSetting
{
	GENERATED_BODY()
public:
	FStateCollisionSetting() = default;
	~FStateCollisionSetting() = default;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	TEnumAsByte<ECollisionChannel> CollisionChannel = ECC_WorldStatic;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	TEnumAsByte<ECollisionResponse> CollisionResponse = ECR_Block;
};
