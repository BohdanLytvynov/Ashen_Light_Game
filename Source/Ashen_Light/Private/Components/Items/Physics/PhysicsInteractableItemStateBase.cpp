// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Items/Physics/PhysicsInteractableItemStateBase.h"
#include "Components/ShapeComponent.h"

UPhysicsInteractableItemStateBase::UPhysicsInteractableItemStateBase(const FObjectInitializer& init) : Super(init)
{

}

void UPhysicsInteractableItemStateBase::ResetCollisionToDefault(UPrimitiveComponent* root)
{
	if (!root) return;
	for (auto c : DefaultCollisionState)
	{
		root->SetCollisionResponseToChannel(c.CollisionChannel, c.CollisionResponse);
	}
}
