// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Base/DamageReceiverComponent.h"
#include "Utilities/Collision/CollisionUtility.h"

// Sets default values for this component's properties
UDamageReceiverComponent::UDamageReceiverComponent(const FObjectInitializer& init) : Super(init)
{
	PrimaryComponentTick.bCanEverTick = false;
	//We don't need the construction of the DA cause we use construction only for the Subcomponents
	ImpactMaterial = nullptr;
}

float UDamageReceiverComponent::HandleDamage(const FDamageContext& context)
{
	return 0.f;//Full Ek Absorbtion
}

void UDamageReceiverComponent::ConfigurePhysics(UPrimitiveComponent* comp)
{
	if (!comp) return;
	comp->SetSimulatePhysics(false);
}

void UDamageReceiverComponent::ConfigureRootCollision(UPrimitiveComponent* comp)
{
	if (!comp) return;
	FCollisionUtility::ConfigureCollisionShapeForTraceQueries(comp);
	comp->SetCollisionObjectType(ECC_WorldDynamic);
}
