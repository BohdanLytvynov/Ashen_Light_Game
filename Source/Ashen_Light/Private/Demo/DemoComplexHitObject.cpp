// Fill out your copyright notice in the Description page of Project Settings.


#include "Demo/DemoComplexHitObject.h"
#include "Components/Combat/StaticMeshDamageReceivers/StaticBoxDamageReceiverComponent.h"
#include "Components/Combat/StaticMeshDamageReceivers/StaticSphereDamageReceiverComponent.h"

// Sets default values
ADemoComplexHitObject::ADemoComplexHitObject()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	if (!root) return;
	SetRootComponent(root);

	DamageProtector = CreateDefaultSubobject<UStaticBoxDamageReceiverComponent>(TEXT("Damage Protector"));
	if (DamageProtector)
	{
		DamageProtector->SetupAttachment(root);
	}
	DamageReciever = CreateDefaultSubobject<UStaticSphereDamageReceiverComponent>(TEXT("Damage Reciever"));
	if (DamageReciever)
	{
		DamageReciever->SetupAttachment(root);
	}

}



