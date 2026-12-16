// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interfaces/Combat/DamageReceiver.h"
#include "DamageReceiverComponent.generated.h"


UCLASS(Abstract, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ASHEN_LIGHT_API UDamageReceiverComponent : public USceneComponent, public IDamageReceiver
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UDamageReceiverComponent(const FObjectInitializer& init);
#pragma region IDamageReciever
	/// <summary>
	/// Responsible for sending damage to the Object that was hit by the Kinetic Impact
	/// </summary>
	/// <param name="context">Damage Properties</param>
	/// <returns>The amount of the Ek in [J] that must be sent to the next layer</returns>
	virtual float HandleDamage(const FDamageContext& context) override;
#pragma endregion
protected:
	virtual void ConfigurePhysics(UPrimitiveComponent* comp);
	virtual void ConfigureRootCollision(UPrimitiveComponent* comp);
	virtual USceneComponent* GetMeshComponent() { return nullptr; }
#pragma region Components
	UPROPERTY(VisibleAnywhere)
	class UShapeComponent* CollisionShape;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Impact Physics")
	class UImpactPhysicalMaterial* ImpactMaterial;
#pragma endregion

};