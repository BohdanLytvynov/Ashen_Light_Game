// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/// <summary>
/// Please keep all values in CI
/// </summary>
class ASHEN_LIGHT_API FDamageContext
{
public:
	FDamageContext() = default;
	FDamageContext(
		float eKin,
		const FVector& endLocation,
		float impactTime,
		float effectiveMass,
		const FHitResult& hit,
		const FVector& normImpactVector)
		: Ekin(eKin)
		, EndLocation(endLocation)
		, Hit(hit)
		, ImpactTime(impactTime)
		, EffectiveMass(effectiveMass)
		, NormImpactVector(normImpactVector)
	{		
		
	}
	~FDamageContext() = default;
	/// <summary>
	/// Kinetic Energy [J] = [(kg*m^2)/s^2]
	/// </summary>
	UPROPERTY()
	float Ekin;
	/// <summary>
	/// Current layer hit result
	/// </summary>
	UPROPERTY()
	FHitResult Hit;
	/// <summary>
	/// Location of the MC when hit finished [cm]
	/// </summary>
	UPROPERTY()
	FVector EndLocation;
	/// <summary>
	/// Time of Impact [s]
	/// </summary>
	UPROPERTY()
	float ImpactTime;
	/// <summary>
	/// Mass that forms Kinetic Energy [kg]
	/// </summary>
	UPROPERTY()
	float EffectiveMass;
	/// <summary>
	/// Normalized Impact Vector [cm]
	/// </summary>
	UPROPERTY()
	FVector NormImpactVector;
	/// <summary>
	/// Radius of the sphere used in a trace
	/// </summary>
	UPROPERTY()
	float TraceSphereRadius;

	void ToString(FString& str) const
	{
		str = FString::Printf(TEXT("Ek: %f J, Dt: %f s, Meff: %f kg, TrRad: %f cm"), Ekin, ImpactTime, EffectiveMass, TraceSphereRadius);
	}
};
