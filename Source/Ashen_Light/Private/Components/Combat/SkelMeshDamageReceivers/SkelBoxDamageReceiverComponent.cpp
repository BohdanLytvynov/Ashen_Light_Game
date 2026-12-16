// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/SkelMeshDamageReceivers/SkelBoxDamageReceiverComponent.h"
#include "Components/BoxComponent.h"

USkelBoxDamageReceiverComponent::USkelBoxDamageReceiverComponent(const FObjectInitializer& init) : Super(init)
{
	CollisionShape = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision Shape"));
	if (!CollisionShape) return;
	CollisionShape->SetupAttachment(this);
	ConfigurePhysics(CollisionShape);
	ConfigureRootCollision(CollisionShape);
	USceneComponent* mesh = GetMeshComponent();
	if (mesh)
	{
		mesh->SetupAttachment(CollisionShape);
	}
}
