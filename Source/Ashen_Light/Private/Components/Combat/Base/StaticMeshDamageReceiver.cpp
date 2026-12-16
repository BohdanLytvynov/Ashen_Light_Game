// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/Base/StaticMeshDamageReceiver.h"
#include "Utilities/Collision/CollisionUtility.h"

UStaticMeshDamageReceiver::UStaticMeshDamageReceiver(const FObjectInitializer& init) : Super(init)
{
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	FCollisionUtility::DisablePhysicsAndCollision(StaticMesh);
}
