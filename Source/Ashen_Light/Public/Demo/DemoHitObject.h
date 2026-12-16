// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Combat/DamageReceiver.h"
#include "Subsystems/PhysicsSolverSubsystem.h"
#include "DrawDebugHelpers.h"
#include "DemoHitObject.generated.h"

UCLASS()
class ASHEN_LIGHT_API ADemoHitObject : public AActor, public IDamageReceiver
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADemoHitObject(const FObjectInitializer& init);

public:
#pragma region IDamageReceiver

	virtual float HandleDamage(const FDamageContext& context) override
	{
		if (GEngine)
		{
			FString str;
			context.ToString(str);
			GEngine->AddOnScreenDebugMessage(100, 1.f, FColor::Cyan, str);
			float linMom = UPhysicsSolverSubsystem::GetLinearMomentumModule(context.EffectiveMass, context.Ekin);
			float effForce = UPhysicsSolverSubsystem::GetEffectiveForce(linMom, context.ImpactTime);
			GEngine->AddOnScreenDebugMessage(101, 1.f, FColor::Orange, FString::Printf(TEXT("Lin mom: %f [kg*m*s^2], Eff force: %f [N]"), linMom, effForce));
		}
		//Draw Common Hit Direction Vector
		FVector start = context.Hit.ImpactNormal;
		FVector end = start + context.NormImpactVector * 100;
		DrawDebugDirectionalArrow(GetWorld(), start, end, 30, FColor::Red);
		return 0.f; //Absorb all Energy
	}

#pragma endregion
protected:
#pragma region Components
	UPROPERTY(VisibleAnywhere)
	class UCapsuleComponent* CollisionRoot;

	UPROPERTY(VisibleAnywhere)
	class UStaticMeshComponent* StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Impact Physics")
	class UImpactPhysicalMaterial* ImpactMaterial;
#pragma endregion

};
