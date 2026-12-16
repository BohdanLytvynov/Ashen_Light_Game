// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class ASHEN_LIGHT_API FDebugHelper
{
public:
	FDebugHelper() = delete;
	~FDebugHelper() = delete;

	static void DrawDebugMessage(int32 key, float timeToDisplay, const FColor& color, const FString& msg)
	{
		if (!GEngine) return;
		GEngine->AddOnScreenDebugMessage(key, timeToDisplay, color, msg);
	}
};
