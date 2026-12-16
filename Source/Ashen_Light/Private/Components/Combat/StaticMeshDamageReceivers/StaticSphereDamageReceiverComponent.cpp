// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/StaticMeshDamageReceivers/StaticSphereDamageReceiverComponent.h"
#include "Components/SphereComponent.h"

UStaticSphereDamageReceiverComponent::UStaticSphereDamageReceiverComponent(const FObjectInitializer& init) : Super(init)
{
	CollisionShape = CreateDefaultSubobject<USphereComponent>(TEXT("Collision Shape"));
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
