// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interfaces/Combat/DamageReceiver.h"
#include "DamageProtectionComponent.h"
#include "DamageReceiverComponent.generated.h"


UCLASS(Abstract, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ASHEN_LIGHT_API UDamageReceiverComponent : public UDamageProtectionComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDamageReceiverComponent(const FObjectInitializer& init);

#pragma region IDamageReceiver
	virtual float HandleDamage(const FDamageContext& context) override;
#pragma endregion
protected:
	virtual void ConfigureCollision(UPrimitiveComponent* comp) override;

};