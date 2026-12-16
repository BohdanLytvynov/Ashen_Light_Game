// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Interfaces/StateDriven.h"
#include "StateComponentBase.generated.h"


UCLASS(Abstract, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ASHEN_LIGHT_API UStateComponentBase : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UStateComponentBase(const FObjectInitializer& init);

	virtual void InitializeState(uint8 stateEnum, IStateDriven* stateDriven, class UStateManagerComponent* stateManager);
	template<class Enum>
	void InitializeState(Enum stateEnum, IStateDriven* stateDriven, UStateManagerComponent* stateManager);
	virtual void OnStateEnter() {}
	virtual void OnStateExit() {}
	virtual void OnStateTick(float DeltaTime) {}
	virtual void BeginPlay() {}
	FORCEINLINE class UVRInteractionSubsystem* GetVRInterSubsystem() const;
	FORCEINLINE uint8 GetStateEnum() const
	{
		return m_StateEnum;
	}

	virtual IStateDriven* GetContext()
	{
		return m_Context;
	}

	virtual UStateManagerComponent* GetStateManager() const;
	template<class T>
	void SetGlobalBlackBoardValue(UStateManagerComponent* stateMan, const wchar_t* key, const T& value);
	template<class T>
	bool TryGetGlobalBlackBoardValue(UStateManagerComponent* stateMan, const wchar_t* key, T& value) const;

	template<class T>
	void SetLocalBlackBoardValue(UStateManagerComponent* stateMan, const wchar_t* key, const T& value);
	template<class T>
	bool TryGetLocalBlackBoardValue(UStateManagerComponent* stateMan, const wchar_t* key, T& value) const;
private:
	uint8 m_StateEnum;//Type of the current State
	IStateDriven* m_Context;//Context Object, to have an access to.
	UStateManagerComponent* m_StateManagerComponent;//Reference to the State Manager Component
	mutable UVRInteractionSubsystem* m_VRSub;
};

template<class Enum>
inline void UStateComponentBase::InitializeState(Enum stateEnum, IStateDriven* stateDriven, UStateManagerComponent* stateManager)
{
	uint8 e = static_cast<uint8>(stateEnum);
	InitializeState(e, stateDriven, stateManager);
}

template<class T>
inline void UStateComponentBase::SetGlobalBlackBoardValue(UStateManagerComponent* stateMan, const wchar_t* key, const T& value)
{
	if (!stateMan) return;
	UStateBlackboard* global = stateMan->GetGlobalBlackboard();
	if (!global) return;
	global->SetValue(key, value);
}

template<class T>
inline bool UStateComponentBase::TryGetGlobalBlackBoardValue(UStateManagerComponent* stateMan, const wchar_t* key, T& value) const
{
	if (!stateMan) return false;
	UStateBlackboard* global = stateMan->GetGlobalBlackboard();
	if (!global) return false;
	return global->TryGetValue(key, value);
}

template<class T>
inline void UStateComponentBase::SetLocalBlackBoardValue(UStateManagerComponent* stateMan, const wchar_t* key, const T& value)
{
	if (!stateMan) return;
	UStateBlackboard* global = stateMan->GetBlackboard();
	if (!global) return;
	global->SetValue(key, value);
}

template<class T>
inline bool UStateComponentBase::TryGetLocalBlackBoardValue(UStateManagerComponent* stateMan, const wchar_t* key, T& value) const
{
	if (!stateMan) return false;
	UStateBlackboard* global = stateMan->GetBlackboard();
	if (!global) return false;
	return global->TryGetValue(key, value);
}
