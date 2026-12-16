// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/SkelMeshDamageReceivers/SkelSphereDamageReceiverComp.h"
#include "Components/SphereComponent.h"

USkelSphereDamageReceiverComp::USkelSphereDamageReceiverComp(const FObjectInitializer& init) : Super(init)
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
