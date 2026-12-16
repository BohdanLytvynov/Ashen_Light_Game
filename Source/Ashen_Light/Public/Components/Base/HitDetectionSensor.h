// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HitDetectionSensor.generated.h"

/// <summary>
/// Use this for fist combat
/// </summary>
UCLASS()
class ASHEN_LIGHT_API UHitDetectionSensor : public USceneComponent
{
	GENERATED_BODY()
public:
	// Sets default values for this component's properties
	UHitDetectionSensor(const FObjectInitializer& init);
	virtual void DoScan(float DeltaTime);
	void SyncPosition();	
	FORCEINLINE void SetIgnoredActors(TArray<AActor*>* ignoredActors)
	{
		ActorsToIgnore = ignoredActors;
	}

	FORCEINLINE void AddIgnoredActor(AActor* actor)
	{
		if (!actor || !ActorsToIgnore) return;
		ActorsToIgnore->AddUnique(actor);
	}

	FORCEINLINE void RemoveIgnoredActor(AActor* actor)
	{
		if (!actor || !ActorsToIgnore) return;
		ActorsToIgnore->Remove(actor);
	}
	FORCEINLINE void SetScanEnable(bool enable)
	{
		m_Enable = enable;
		ResetHitHistory();
	}

	FORCEINLINE void SetVelocitySensor(class UVelocitySensor* velSensor)
	{
		VelocitySensor = velSensor;
	}

	FORCEINLINE void AddCollisionObjectType(EObjectTypeQuery obj)
	{
		CollisionObjectTypes.Add(obj);
	}
protected:
	UPROPERTY(EditAnywhere, Category = "Sensor Config")
	float TraceSphereRadius = 5.f;

	UPROPERTY(EditAnywhere, Category = "Sensor Config", meta = (ToolTip = "Max hit speed in m/s.", ClampMin = "1"))
	float MaxHitSpeed = 8.0;

	UPROPERTY(EditAnywhere, Category = "Fist Mass", meta = (ToolTip = "Mass of the Fist in kg"))
	float PropriateMass = 4.f;

	UPROPERTY(EditAnywhere, Category = "Sensor Config")
	float KimeDotThreshold = 0.1f;

	UPROPERTY(EditAnywhere, Category = "Sensor Config")
	float MinStrikeSpeedThreshold = 100;

	UPROPERTY(EditAnywhere, Category = "Sensor Debug")
	bool EnableDebug = false;

	UPROPERTY(EditAnywhere, Category = "Sensor Debug")
	FColor TraceColorStart = FColor::Green;

	UPROPERTY(EditAnywhere, Category = "Sensor Debug")
	FColor TraceColorEnd = FColor::Blue;

	UPROPERTY(EditAnywhere, Category = "Sensor Debug")
	FColor TraceHitColor = FColor::Red;

	UPROPERTY(EditAnywhere, Category = "Sensor Debug")
	float DebugDrawTime = 1.f;

	UPROPERTY(EditAnywhere, Category = "Sensor Debug")
	float DebugSphereSegments = 8.f;

	UPROPERTY(EditAnywhere, Category = "Sensor Debug")
	float ImpactNormalArrowSize = 20.f;

	UPROPERTY(EditAnywhere, Category = "Sensor Debug")
	float ImpactNormalArrowLength = 30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sensor Config")
	TArray<TEnumAsByte<EObjectTypeQuery>> CollisionObjectTypes;
	bool DoScanInternal(UWorld* w, FHitResult& outHit, const FVector& start,
		const FVector& end, const FQuat& quat,
		const FCollisionShape& shape, bool traceComplex) const;
	FORCEINLINE void ConfigureCollisionQueryParams(FCollisionQueryParams& params) const;
	FORCEINLINE void ConfigureCollisionObjectQueryParams(FCollisionObjectQueryParams& params) const;
	virtual void Debug(UWorld* w, const FVector& start, const FVector& end, float traceShapeRadius, bool hit, const FHitResult& hitRes) const;
	TArray<AActor*>* ActorsToIgnore;//Common actors to ignore
	TMap<TWeakObjectPtr<AActor>, FHitResult> ActorsHitDuringTrace;
	TMap<TWeakObjectPtr<UPrimitiveComponent>, FHitResult> ComponentsHitDuringTrace;
	FVector m_PrevPosition;
	bool m_Enable;
	FVector m_PrevInstantVelocity;
	UVelocitySensor* VelocitySensor;
	virtual float GetContactArea() const
	{
		//Just return A = pi*R^2 
		return PI * TraceSphereRadius * TraceSphereRadius;
	}
private:
	/// <summary>
	/// Calculates Effective speed based on MC Speed
	/// </summary>
	/// <param name="speed">[cm/s]</param>
	/// <returns></returns>
	float GetEffectiveMass(float speed);
	/// <summary>
	/// Clean punch cache
	/// </summary>
	void ResetHitHistory();
	/// <summary>
	/// Called when we finish punch sequence
	/// </summary>
	/// <param name="currVelocity">[cm / s]</param>
	/// <param name="currVelocityModule">[cm / s]</param>
	void ProcessHitTrace();
	class IPhysicsBody* GetPhysicsBody();
	IPhysicsBody* m_physicsBody;
	float hitTimeStart;
	float hitTimeEnd;
	bool ImactStartTimeSet;
	float initEk;
	bool initEKCalculated;
	float effMass;
	FVector mcLocFirstHit;
	bool mcLocFirstHitSet;
	FVector mcLocEnd;
};
