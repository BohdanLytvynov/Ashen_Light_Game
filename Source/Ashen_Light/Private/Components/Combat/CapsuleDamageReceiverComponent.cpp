// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/CapsuleDamageReceiverComponent.h"
#include "Components/CapsuleComponent.h"

UCapsuleDamageReceiverComponent::UCapsuleDamageReceiverComponent(const FObjectInitializer& init) : Super(init)
{
	CollisionShape = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Collision Shape"));
	if (!CollisionShape) return;
	ConfigurePhysics(CollisionShape);
	ConfigureCollision(CollisionShape);
}
