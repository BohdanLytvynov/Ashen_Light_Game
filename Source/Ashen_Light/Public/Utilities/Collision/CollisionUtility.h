#pragma once

#include "CoreMinimal.h"

class ASHEN_LIGHT_API FCollisionUtility
{
	FCollisionUtility() = delete;
	~FCollisionUtility() = delete;

public:
	static void ConfigureCollisionShapeForTraceQueries(UPrimitiveComponent* comp);
	static void DisablePhysicsAndCollision(UPrimitiveComponent* comp);
	static void ConfigureGrabableItem(UPrimitiveComponent* comp);
};
