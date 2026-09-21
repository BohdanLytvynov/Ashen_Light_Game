// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/BoxDamageReceiverComponent.h"
#include "Components/BoxComponent.h"

UBoxDamageReceiverComponent::UBoxDamageReceiverComponent(const FObjectInitializer& init) : Super(init)
{
	CollisionShape = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision Shape"));
	if (!CollisionShape) return;
	ConfigurePhysics(CollisionShape);
	ConfigureCollision(CollisionShape);
}
