// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/StaticMeshDamageReceivers/StaticCapsuleDamageReceiverComp.h"
#include "Components/CapsuleComponent.h"

UStaticCapsuleDamageReceiverComp::UStaticCapsuleDamageReceiverComp(const FObjectInitializer& init) : Super(init)
{
	CollisionShape = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Collision Shape"));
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
