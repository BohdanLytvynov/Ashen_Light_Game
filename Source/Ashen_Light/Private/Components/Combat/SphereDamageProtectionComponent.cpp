// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/SphereDamageProtectionComponent.h"
#include "Components/SphereComponent.h"

USphereDamageProtectionComponent::USphereDamageProtectionComponent(const FObjectInitializer& init) : Super(init)
{
	CollisionShape = CreateDefaultSubobject<USphereComponent>(TEXT("Collision Shape"));
	if (!CollisionShape) return;
	ConfigurePhysics(CollisionShape);
	ConfigureCollision(CollisionShape);
}
