// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/CapsuleDamageProtectionComponent.h"
#include "Components/CapsuleComponent.h"

UCapsuleDamageProtectionComponent::UCapsuleDamageProtectionComponent(const FObjectInitializer& init) : Super(init)
{
	CollisionShape = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Collision Shape"));
	if (!CollisionShape) return;
	ConfigurePhysics(CollisionShape);
	ConfigureCollision(CollisionShape);
}
