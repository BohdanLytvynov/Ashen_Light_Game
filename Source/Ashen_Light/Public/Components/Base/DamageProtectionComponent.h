// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "Interfaces/Combat/DamageReceiver.h"
#include "Components/ShapeComponent.h"
#include "DamageProtectionComponent.generated.h"


UCLASS(Abstract, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ASHEN_LIGHT_API UDamageProtectionComponent : public USceneComponent, public IDamageReceiver
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDamageProtectionComponent(const FObjectInitializer& init);
	void FORCEINLINE SetOwner(AActor* owner)
	{
		Owner = owner;
	}
#pragma region IDamageReciever
	virtual float HandleDamage(const FDamageContext& context) override { return 0.f; /*Absorb all kinetic energy*/ }
#pragma endregion
protected:
	AActor* Owner;
	virtual void ConfigurePhysics(UPrimitiveComponent* comp);
	virtual void ConfigureCollision(UPrimitiveComponent* comp);
#pragma region Components
	UPROPERTY(VisibleAnywhere)
	UShapeComponent* CollisionShape;
#pragma endregion

};
