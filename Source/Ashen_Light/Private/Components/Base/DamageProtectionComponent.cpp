// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Base/DamageProtectionComponent.h"
#include "CollisionChannelsMapping.h"

// Sets default values for this component's properties
UDamageProtectionComponent::UDamageProtectionComponent(const FObjectInitializer& init) : Super(init)
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

void UDamageProtectionComponent::ConfigurePhysics(UPrimitiveComponent* comp)
{
	if (!comp) return;
	comp->SetSimulatePhysics(false);
}

void UDamageProtectionComponent::ConfigureCollision(UPrimitiveComponent* comp)
{
	if (!comp) return;
	comp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	comp->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	comp->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
	comp->SetCollisionObjectType(ECC_DamageProtector);
}
