// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Base/DamageReceiverComponent.h"
#include "CollisionChannelsMapping.h"

// Sets default values for this component's properties
UDamageReceiverComponent::UDamageReceiverComponent(const FObjectInitializer& init) : Super(init)
{
	
}

float UDamageReceiverComponent::HandleDamage(const FDamageContext& context)
{
	return 0.f;//No absorbtion full impact
}

void UDamageReceiverComponent::ConfigureCollision(UPrimitiveComponent* comp)
{
	if (!comp) return;
	comp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	comp->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	comp->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
	comp->SetCollisionObjectType(ECC_DamageReceiver);
}
