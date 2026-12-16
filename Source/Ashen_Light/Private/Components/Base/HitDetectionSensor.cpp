// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Base/HitDetectionSensor.h"
#include "Components/Base/VelocitySensor.h"
#include "DrawDebugHelpers.h"
#include "Interfaces/Combat/DamageReceiver.h"
#include "Subsystems/PhysicsSolverSubsystem.h"
#include "Interfaces/PhysicsBody.h"

struct FImpactTargetRef
{
	/// <summary>
	/// MC location that was captured during the hit of the first target, this is the start of the punch sequence
	/// </summary>
	FVector HitTraceStart = FVector::ZeroVector;
	/// <summary>
	/// Actor or Component
	/// </summary>
	TWeakObjectPtr<UObject> TargetObject = nullptr;
	/// <summary>
	/// Damage Receiver Object
	/// </summary>
	TScriptInterface<IDamageReceiver> Receiver = nullptr;
	/// <summary>
	/// Hit result pointer
	/// </summary>
	const FHitResult* HitResultPtr = nullptr;//Pointer to avoid value copy
	/// <summary>
	/// Comparator for Sorting
	/// </summary>
	/// <param name="Other"></param>
	/// <returns></returns>
	FORCEINLINE bool operator<(const FImpactTargetRef& Other) const
	{
		if (!HitResultPtr) return false;
		if (!Other.HitResultPtr) return true;
		return GetDistSqFromStartToCurrent() < Other.GetDistSqFromStartToCurrent();
	}
	/// <summary>
	/// Gets the squared distance from the punch sequence start to the current ImpactPoint
	/// </summary>
	/// <returns></returns>
	FORCEINLINE float GetDistSqFromStartToCurrent() const
	{
		if (!HitResultPtr) return 0.f;
		return FVector::DistSquared(HitTraceStart, HitResultPtr->ImpactPoint);
	}
};

UHitDetectionSensor::UHitDetectionSensor(const FObjectInitializer& init) : Super(init)
{
}

void UHitDetectionSensor::SyncPosition()
{
	m_PrevPosition = GetComponentLocation();
}

void UHitDetectionSensor::DoScan(float DeltaTime)
{
	if (!m_Enable) return;
	// End is the current location of the sensor
	FVector end = GetComponentLocation();
	// Prev position is (0 0 0). We skip the scan until correct prev position will be set
	if (m_PrevPosition.IsZero())
	{
		m_PrevPosition = end;
		return;
	}
	//We need energy so we can't use this sensor without Velocity Sensor
	if (!VelocitySensor) return;
	UWorld* w = GetWorld();
	if (!w) return;
	// Start is the prev position of the sensor
	FVector start = m_PrevPosition;
	// Single source of truth
	FVector currentVelocity = VelocitySensor->GetVelocity();//cm/s
	float currentSpeed = currentVelocity.Size();//cm/s
	if (!m_PrevInstantVelocity.IsZero())
	{		
		// Kime or stopping happened
		if ((FVector::DotProduct(currentVelocity.GetSafeNormal(), m_PrevInstantVelocity.GetSafeNormal()) < KimeDotThreshold) ||
			(currentSpeed < MinStrikeSpeedThreshold))
		{
			mcLocEnd = GetComponentLocation();
			hitTimeEnd = w->GetTimeSeconds();
			//Process Damage to components / Actors
			if (ActorsHitDuringTrace.Num() > 0 || ComponentsHitDuringTrace.Num() > 0)
			{
				mcLocEnd = GetComponentLocation();
				hitTimeEnd = w->GetTimeSeconds();
				ProcessHitTrace();
			}
			//Reset state of the punch sequence
			ResetHitHistory();
		}
	}
	//Update prev Instant Velocity
	m_PrevInstantVelocity = currentVelocity;
	// Case when distance between start and end is nearly zero
	if (FMath::IsNearlyZero(FVector::DistSquared(start, end)))
	{
		m_PrevPosition = end;
		return;
	}
	// Do trace
	FHitResult hitRes;
	FCollisionShape shape = FCollisionShape::MakeSphere(TraceSphereRadius);
	bool hit = DoScanInternal(w, hitRes, start, end, FQuat::Identity, shape, false);
	//We hit Damage Protector or Receiver
	if (hit && hitRes.bBlockingHit)
	{
		//The time of the first hit before Kime happened
		if (!ImactStartTimeSet)
		{
			hitTimeStart = w->GetTimeSeconds();
			ImactStartTimeSet = true;
		}
		//Init Kinetic Energy
		if (!initEKCalculated)
		{
			effMass = GetEffectiveMass(currentSpeed);
			initEk = UPhysicsSolverSubsystem::CalculateKineticEnergy_S(effMass, currentSpeed / 100);//[J]
			initEKCalculated = true;
		}
		//MC location when we hit the target
		if (!mcLocFirstHitSet)
		{
			mcLocFirstHit = GetComponentLocation();
			mcLocFirstHitSet = true;
		}
		//Get hit actor and component
		AActor* hitActor = hitRes.GetActor();
		UPrimitiveComponent* hitComp = hitRes.GetComponent();
		//We hit actor add it to ignore list
		if (hitActor && !ActorsHitDuringTrace.Contains(hitActor))
		{
			ActorsHitDuringTrace.Add(hitActor, hitRes);
		}
		//We hit component for the first time
		if (hitComp && !ComponentsHitDuringTrace.Contains(hitComp))
		{
			ComponentsHitDuringTrace.Add(hitComp, hitRes);
		}
	}
	m_PrevPosition = end;//Prev position is the end of the current position.
	if (!EnableDebug) return;
	Debug(w, start, end, TraceSphereRadius, hit, hitRes);
}

bool UHitDetectionSensor::DoScanInternal(UWorld* w, FHitResult& outHit,
	const FVector& start, const FVector& end,
	const FQuat& quat,
	const FCollisionShape& shape, bool traceComplex) const
{
	if (!w) return false;
	FCollisionQueryParams QueryParams;
	ConfigureCollisionQueryParams(QueryParams);
	QueryParams.bTraceComplex = traceComplex;
	FCollisionObjectQueryParams CollisionObjectQueryParams;
	ConfigureCollisionObjectQueryParams(CollisionObjectQueryParams);
	return w->SweepSingleByObjectType(outHit, start, end, quat, CollisionObjectQueryParams,
		shape, QueryParams);
}

void UHitDetectionSensor::ConfigureCollisionQueryParams(FCollisionQueryParams& params) const
{
	if (ActorsToIgnore && ActorsToIgnore->Num() > 0)
	{
		params.AddIgnoredActors(*ActorsToIgnore);
	}
	if (ActorsHitDuringTrace.Num() > 0)
	{
		for (const auto& p : ActorsHitDuringTrace)
		{
			if(AActor* a = p.Key.Get())
				params.AddIgnoredActor(a);
		}
	}
	if (ComponentsHitDuringTrace.Num() > 0)
	{
		for (const auto& p : ComponentsHitDuringTrace)
		{
			if(UPrimitiveComponent* pc = p.Key.Get())
				params.AddIgnoredComponent(pc);
		}
	}
}

void UHitDetectionSensor::ConfigureCollisionObjectQueryParams(FCollisionObjectQueryParams& params) const
{
	for (const EObjectTypeQuery ObjectType : CollisionObjectTypes)
	{
		ECollisionChannel CollisionChannel = UEngineTypes::ConvertToCollisionChannel(ObjectType);
		if (CollisionChannel != ECC_MAX)
		{
			params.AddObjectTypesToQuery(CollisionChannel);
		}
	}
}

void UHitDetectionSensor::Debug(UWorld* w, const FVector& start, const FVector& end, float traceShapeRadius, bool hit, const FHitResult& hitRes) const
{
	if (!w) return;
	if (hit)
	{
		DrawDebugSphere(w, hitRes.ImpactPoint, traceShapeRadius, DebugSphereSegments, TraceHitColor, false, DebugDrawTime);
		const FVector start = hitRes.ImpactNormal;
		DrawDebugDirectionalArrow(w, start, start + ImpactNormalArrowLength * start, ImpactNormalArrowSize, FColor::Blue, false, DebugDrawTime);
	}
	DrawDebugSphere(w, start, traceShapeRadius, DebugSphereSegments, TraceColorStart, false, DebugDrawTime);
	DrawDebugSphere(w, end, traceShapeRadius, DebugSphereSegments, TraceColorEnd, false, DebugDrawTime);
}

float UHitDetectionSensor::GetEffectiveMass(float speed)
{
	//Mass for this punch sequence was calculated just return it
	if (effMass > 0) return effMass;
	IPhysicsBody* pb = GetPhysicsBody();
	if (!pb) return 0.f;
	//convert MaxHitSpeed from m/s -> cm/s
	return PropriateMass + pb->GetMass() * FMath::Clamp(speed / (FMath::Max(MaxHitSpeed, 0.001f) * 100), 0.f, 1.f);
}

void UHitDetectionSensor::ResetHitHistory()
{
	ActorsHitDuringTrace.Empty();
	ComponentsHitDuringTrace.Empty();
	m_PrevInstantVelocity = FVector::ZeroVector;
	hitTimeStart = 0.f;
	ImactStartTimeSet = false;
	hitTimeEnd = 0.f;
	effMass = 0.f;
	initEk = 0.f;
	initEKCalculated = false;
	mcLocFirstHitSet = false;
	mcLocFirstHit = FVector::ZeroVector;
	mcLocEnd = FVector::ZeroVector;
}

void UHitDetectionSensor::ProcessHitTrace()
{
	//Use linear array to avoid memory jumps.
	TArray<FImpactTargetRef> OrderedImpactChain;
	//Reserve capacity to avoid additional array reallocations during processing
	OrderedImpactChain.Reserve(ActorsHitDuringTrace.Num() + ComponentsHitDuringTrace.Num());
	//Move values as ptrs to the linear array from the Hitted Actors
	for (const auto& KVP : ActorsHitDuringTrace)
	{
		if (!KVP.Key.IsValid()) continue;
		AActor* Actor = KVP.Key.Get();
		if (Actor && Actor->Implements<UDamageReceiver>())
		{
			FImpactTargetRef ImpactRef;
			ImpactRef.TargetObject = Actor;
			ImpactRef.Receiver = Actor;
			ImpactRef.HitResultPtr = &KVP.Value;
			ImpactRef.HitTraceStart = mcLocFirstHit;
			OrderedImpactChain.Add(ImpactRef);
		}
	}
	//Add values as ptrs to the linear array from the Hitted Components
	for (const auto& KVP : ComponentsHitDuringTrace)
	{
		if (!KVP.Key.IsValid()) continue;
		UPrimitiveComponent* Comp = KVP.Key.Get();
		if (Comp && Comp->Implements<UDamageReceiver>())
		{
			FImpactTargetRef ImpactRef;
			ImpactRef.TargetObject = Comp;
			ImpactRef.Receiver = Comp;
			ImpactRef.HitResultPtr = &KVP.Value;
			ImpactRef.HitTraceStart = mcLocFirstHit;
			OrderedImpactChain.Add(ImpactRef);
		}
	}
	//By sorting we reconstruct the hit trace sequence
	OrderedImpactChain.Sort();

	//Process Hit results
	float CurrEk = initEk; //[J]
	FVector impactDir = mcLocEnd - mcLocFirstHit;
	FVector impactVectorNorm = impactDir.IsNearlyZero() ?
		m_PrevInstantVelocity.GetSafeNormal() : impactDir.GetSafeNormal();
	float effectiveHitStart = ImactStartTimeSet ? hitTimeStart : hitTimeEnd;
	float impactTime = FMath::Max(hitTimeEnd - effectiveHitStart, 0.001f);
	for (FImpactTargetRef& TargetNode : OrderedImpactChain)
	{	
		if (CurrEk <= 0.f) break;
		if (TargetNode.Receiver.GetInterface())
		{
			FDamageContext dc(CurrEk, mcLocEnd, impactTime, effMass, *TargetNode.HitResultPtr, impactVectorNorm);
			CurrEk = TargetNode.Receiver->HandleDamage(dc);
		}
	}
}

IPhysicsBody* UHitDetectionSensor::GetPhysicsBody()
{
	if (!m_physicsBody)
	{
		AActor* owner = GetAttachmentRootActor();
		if (!owner) return m_physicsBody;
		m_physicsBody = Cast<IPhysicsBody>(owner);
	}

	return m_physicsBody;
}
