#include "Utilities/Collision/CollisionUtility.h"
#include "Macro.h"

void FCollisionUtility::ConfigureCollisionShapeForTraceQueries(UPrimitiveComponent* comp)
{
	if (!comp) return;
	comp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	comp->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	comp->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
}

void FCollisionUtility::DisablePhysicsAndCollision(UPrimitiveComponent* comp)
{
	if (!comp) return;
	comp->SetSimulatePhysics(false);
	comp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	comp->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
}

void FCollisionUtility::ConfigureGrabableItem(UPrimitiveComponent* comp)
{
	if (!comp) return;
	comp->SetSimulatePhysics(false);
	comp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	comp->SetCollisionObjectType(FingerPosAdjustment);
}
