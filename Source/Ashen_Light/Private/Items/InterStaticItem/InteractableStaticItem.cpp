// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/InterStaticItem/InteractableStaticItem.h"
#include "Utilities/Collision/CollisionUtility.h"

AInteractableStaticItem::AInteractableStaticItem(const FObjectInitializer& init) : Super(init)
{
	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Static Mesh Component"));
	if (ItemMesh)
	{
		FCollisionUtility::ConfigureGrabableItem(ItemMesh);
	}
	GlowMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Glow Static Mesh Component"));
	if (GlowMesh)
	{
		FCollisionUtility::DisablePhysicsAndCollision(GlowMesh);
	}
}
