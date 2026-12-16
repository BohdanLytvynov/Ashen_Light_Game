// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/Base/SkelMeshDamageReceiver.h"
#include "Utilities/Collision/CollisionUtility.h"

USkelMeshDamageReceiver::USkelMeshDamageReceiver(const FObjectInitializer& init) : Super(init)
{
	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Skeletal Mesh"));
	FCollisionUtility::DisablePhysicsAndCollision(SkeletalMesh);
}
