// Fill out your copyright notice in the Description page of Project Settings.


#include "Demo/DemoHitObject.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"

ADemoHitObject::ADemoHitObject(const FObjectInitializer& init) : Super(init)
{
	ImpactMaterial = nullptr;
	PrimaryActorTick.bCanEverTick = false;
	CollisionRoot = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Collision Root"));
	if (!CollisionRoot)	 return;

	CollisionRoot->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionRoot->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	CollisionRoot->SetCollisionObjectType(ECC_WorldDynamic);
	SetRootComponent(CollisionRoot);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh"));
	if (StaticMesh)
	{
		StaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		StaticMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
		StaticMesh->SetSimulatePhysics(false);
		StaticMesh->SetupAttachment(CollisionRoot);
	}
}
