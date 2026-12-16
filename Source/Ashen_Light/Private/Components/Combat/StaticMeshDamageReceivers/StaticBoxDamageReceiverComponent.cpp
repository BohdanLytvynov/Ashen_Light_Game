// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/StaticMeshDamageReceivers/StaticBoxDamageReceiverComponent.h"
#include "Components/BoxComponent.h"

UStaticBoxDamageReceiverComponent::UStaticBoxDamageReceiverComponent(const FObjectInitializer& init) : Super(init)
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
