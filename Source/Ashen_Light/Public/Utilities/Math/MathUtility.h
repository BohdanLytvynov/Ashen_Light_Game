// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class ASHEN_LIGHT_API FMathUtility
{
public:
	FMathUtility() = delete;
	~FMathUtility() = delete;

	static float GetAngleBetweenVectorsDeg(const FVector& v1, const FVector& ref, const FVector& planeNormal)
	{
        const FVector A = v1.GetSafeNormal();
        const FVector B = ref.GetSafeNormal();
        const FVector Normal = planeNormal.GetSafeNormal();
        const float Dot = FVector::DotProduct(A, B);
        const FVector Cross = FVector::CrossProduct(A, B);
        const float SineSign = FVector::DotProduct(Cross, Normal);
        const float AngleRad = FMath::Atan2(SineSign, Dot);
        return FMath::RadiansToDegrees(AngleRad);
	}
};
