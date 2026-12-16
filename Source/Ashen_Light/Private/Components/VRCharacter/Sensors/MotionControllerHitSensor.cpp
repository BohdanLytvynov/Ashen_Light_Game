// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/VRCharacter/Sensors/MotionControllerHitSensor.h"

UMotionControllerHitSensor::UMotionControllerHitSensor(const FObjectInitializer& init) : Super(init)
{
	CollisionObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_WorldDynamic));
}

void UMotionControllerHitSensor::DoScan(float DeltaTime)
{
	if (!CanScan())
	{
		if (m_hitTarget)
		{
			m_hitTarget->SetVisibility(false);
		}
		return;
	}
	else
	{
		if (m_hitTarget)
		{
			m_hitTarget->SetVisibility(true);
		}
	}
	UWorld* w = GetWorld();
	if (!w) return;	
	USceneComponent* comp = USensorBase::GetTrackingComponent();
	if (!comp) return;
	FVector start = comp->GetComponentLocation() + SensorOffset;
	FVector dir = comp->GetUpVector() * -1.f;
	FVector end = start + dir * ScanDistance;
	FCollisionShape shape = FCollisionShape::MakeSphere(TraceSphereRadius);
	FHitResult outHit;
	const bool hit = DoScanInternal(w, outHit, start, end, FQuat::Identity, shape, false);

	if (hit && outHit.bBlockingHit)
	{
		ObjectHit = true;
		Hit = outHit;
		ProcessHit(Hit);
	}
	else
	{
		ObjectHit = false;
		ProcessNoHit(end);
	}
	if (!EnableDebug) return;
	Debug(w, start, end, TraceSphereRadius);
}

void UMotionControllerHitSensor::ProcessHit(const FHitResult& hit)
{
	if (!m_hitTarget) return;
	FVector SurfaceLocation = hit.ImpactPoint + (hit.ImpactNormal * 0.1f);
	FQuat TargetRotation = FRotationMatrix::MakeFromZ(hit.ImpactNormal).ToQuat();
	m_hitTarget->SetWorldLocationAndRotation(SurfaceLocation, TargetRotation);
}

void UMotionControllerHitSensor::ProcessNoHit(const FVector& loc)
{
	if (!m_hitTarget) return;
	m_hitTarget->SetWorldLocation(loc);
}
