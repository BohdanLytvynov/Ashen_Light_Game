// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PhysicsSolverSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class ASHEN_LIGHT_API UPhysicsSolverSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:	
	UFUNCTION(BlueprintPure)
	FVector CalculateLinearMomentum(float mass, const FVector& velocity) const
	{
		return CalculateLinearMomentum_S(mass, velocity);
	}
	UFUNCTION(BlueprintPure)
	float CalculateKineticEnergy(float mass, float speed)
	{
		return CalculateKineticEnergy_S(mass, speed);
	}

	static FORCEINLINE float CalculateKineticEnergy_S(float mass, float speed)
	{
		return (mass * speed * speed) / (float)2.f;
	}

	static FORCEINLINE FVector CalculateLinearMomentum_S(float mass, const FVector& velocity)
	{
		return mass * velocity;
	}

	/// <summary>
	/// Gets module of the Linear Momentum [(kg * m) / s]
	/// </summary>
	/// <returns></returns>
	static FORCEINLINE float GetLinearMomentumModule(float mass, float Ekin)
	{
		float t = 2 * mass * Ekin;
		return t > 0 ? FMath::Sqrt(t) : 0.f;
	}
	/// <summary>
	/// Calculates Linear Momentum Vector [(kg * m) / s]
	/// </summary>
	/// <returns></returns>
	static FORCEINLINE FVector GetLinearMomentum(float mass, float Ekin, const FVector& dir)
	{
		return GetLinearMomentumModule(mass , Ekin) * dir;
	}
	/// <summary>
	/// Gets module of the Linear Momentum [(kg * cm) / s]
	/// </summary>
	/// <returns></returns>
	static FORCEINLINE float GetLinearMomentumModuleForChaos(float mass, float Ekin)
	{
		return GetLinearMomentumModule(mass , Ekin) * 100.f;
	}
	/// <summary>
	/// Calculates Linear Momentum Vector [(kg * cm) / s]
	/// </summary>
	/// <returns></returns>
	static FORCEINLINE FVector GetLinearMomentumForChaos(float mass, float Ekin, const FVector& dir)
	{
		return GetLinearMomentum(mass, Ekin, dir) * 100.f;
	}

	static FORCEINLINE FVector GetEffectiveForce(const FVector& linMomentum, float interTime)
	{
		if (FMath::IsNearlyZero(interTime)) return FVector::ZeroVector;
		return linMomentum / interTime;
	}

	static FORCEINLINE float GetEffectiveForce(float linMomentum, float interTime)
	{
		if (FMath::IsNearlyZero(interTime)) return 0.f;
		return linMomentum / interTime;
	}
};
