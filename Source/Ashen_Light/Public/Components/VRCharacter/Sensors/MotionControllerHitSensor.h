// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Base/HitSensor.h"
#include "MotionControllerHitSensor.generated.h"

/**
 Sensor that responsible for Interaction with Items and VR IK. 
 It is ActorComponent.
 */
UCLASS()
class ASHEN_LIGHT_API UMotionControllerHitSensor : public UHitSensor
{
	GENERATED_BODY()
public:
	UMotionControllerHitSensor(const FObjectInitializer& init);
	void DoScan(float DeltaTime) override;
	float FORCEINLINE GetScanDistance() const
	{
		return ScanDistance;
	}
	void FORCEINLINE SetHitTarget(USceneComponent* hitTarget)
	{
		m_hitTarget = hitTarget;
	}
protected:
	UPROPERTY(EditAnywhere, Category = "Sensor Config")
	float ScanDistance = 200.f;

	UPROPERTY(EditAnywhere, Category = "Sensor Config")
	float TraceSphereRadius = 10.f;

private:
	USceneComponent* m_hitTarget;
	void ProcessHit(const FHitResult& hit);
	void ProcessNoHit(const FVector& loc);
};
