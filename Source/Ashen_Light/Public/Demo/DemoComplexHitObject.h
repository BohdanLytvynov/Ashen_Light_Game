// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DemoComplexHitObject.generated.h"

UCLASS()
class ASHEN_LIGHT_API ADemoComplexHitObject : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADemoComplexHitObject();

#pragma region Components
	UPROPERTY(VisibleAnywhere)
	class UStaticSphereDamageReceiverComponent* DamageReciever;

	UPROPERTY(VisibleAnywhere)
	class UStaticBoxDamageReceiverComponent* DamageProtector;
#pragma endregion


};
