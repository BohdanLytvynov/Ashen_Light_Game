#include "Components/Items/Interaction/GrabItemInteractionState.h"
#include "Components/Base/StateManagerComponent.h"
#include "Dto/FVRControllerButtonsState.h"
#include "Interfaces/Animations/IVRCharacterAnimInstance.h"
#include "Enums.h"
#include "Components/ShapeComponent.h"
#include "DrawDebugHelpers.h"
#include "Debug/DebugHelper.h"
#include "Constants.h"

UGrabItemInteractionState::UGrabItemInteractionState(const FObjectInitializer& init) : Super(init)
{
}

void UGrabItemInteractionState::OnStateEnter()
{
	IInteractable* inter = GetContext();
	if (!inter) return;
	//Get Item Owner
	m_OwningActor = inter->GetItemOwner();
	if (m_OwningActor)
	{
		//Get Item owners Skeletal Mesh
		m_ownersSkelMesh = m_OwningActor->FindComponentByClass<USkeletalMeshComponent>();
	}
	IVRCharacterAnimInstanceInterface* anim = inter->GetVRCharacterAnimInstanceInterface();
	if (!anim) return;
	// Get the current hand initiating the grab (can be left or right)
	EVRControllerHand primaryHand = inter->GetVRHand(true);
	bool socketToGrab = true;//Always primary usually
	//Decide the socket to grab
	if (ItemSocketMappingMode == EItemSocketMappingMode::EISM_HandSpecific)
	{
		//Override Socket according to the grabbing hand
		socketToGrab = GetItemsGrabSocket(primaryHand);

	}
	// If the hand is valid, perform the socket-based attachment
	if (primaryHand != EVRControllerHand::None)
	{
		if (ItemGripBehavior == EItemGripType::EIGT_SocketAttach)
		{
			// Switch item to kinematic mode for precise following of the controller movement
			inter->SwitchPhysicsManager(EItemPhysicsState::EIGS_Kinematic);
			EnableMotionControllerHitSensor(inter, primaryHand, false);
			TryDetachBySocket(inter);
			TryAttachBySocket(inter, primaryHand, socketToGrab);
		}
		else if(ItemGripBehavior == EItemGripType::EIGT_PhysicalConstraint)
		{
			// To do....
		}
		//Set Grip type to OneHanded because it is the Item with simple Socket Attach
		m_currHandle = EVRHandleType::EVRHT_OneHanded;
		bool hand = false;
		VRHandToBool(primaryHand, hand);
		UMeshComponent* mesh = inter->GetMesh();
		if (mesh)
		{
			mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		}
		//Detect finger Positions
		anim->PerformFingerTraces(hand);
		//Enable Finger position Adjustments
		anim->EnableHandAdjustment(hand, true);
	}
}

void UGrabItemInteractionState::OnStateTick(float DeltaTime)
{
	Super::OnStateTick(DeltaTime);

	UStateManagerComponent* stateManager = GetStateManager();
	IInteractable* inter = GetContext();
	if (!stateManager || !inter) return;

	const EVRControllerHand primHand = inter->GetVRHand(true);//Left || Right
	const EVRControllerHand secHand = inter->GetVRHand(false);//Left || Right

	// 1. Verify primary hand input state
	bool isPrimaryStillGrabbing = false;
	if (primHand != EVRControllerHand::None)
	{
		FVRControllerButtonsState primButtons;
		inter->GetVRControllerButtonState(primHand, primButtons);
		isPrimaryStillGrabbing = primButtons.bGripPressed;
	}

	// 2. Verify secondary hand input state
	bool isSecondaryStillGrabbing = false;
	if (secHand != EVRControllerHand::None)
	{
		FVRControllerButtonsState secButtons;
		inter->GetVRControllerButtonState(secHand, secButtons);
		isSecondaryStillGrabbing = secButtons.bGripPressed;
	}

	HandleOneHandedSimpleGrip(inter, stateManager, primHand);

	if (CurrentOpacity > 0.f)
	{
		//UpdateGlowMatOpacity(0.f); -- for testing
	}
}

bool UGrabItemInteractionState::TryAttachBySocket(IInteractable* inter, EVRControllerHand hand, bool primary)
{
	if (!EnableSecondarySocket && !primary) return false;
	if (!m_ownersSkelMesh || !m_OwningActor || !inter) return false;
	IVRCharacterAnimInstanceInterface* charI = inter->GetVRCharacterAnimInstanceInterface();
	if (!charI) return false;

	bool right = false;
	if (!VRHandToBool(hand, right)) return false;

	const FName socketName = charI->GetHandGrabSocketName(right);
	if (socketName.IsNone() || !m_ownersSkelMesh->DoesSocketExist(socketName)) return false;

	UShapeComponent* root = inter->GetCollisionShape();
	if (!root) return false;

	const FAttachmentTransformRules rules(
		EAttachmentRule::SnapToTarget,
		EAttachmentRule::SnapToTarget,
		EAttachmentRule::KeepWorld,
		true
	);
	if (!root->AttachToComponent(m_ownersSkelMesh, rules, socketName)) return false;

	// Transform of the Item Socket relative to the Root Component
	FTransform itemSocketRel;
	if (!inter->GetItemSocketTransform(itemSocketRel, ERelativeTransformSpace::RTS_Component, primary))
	{
		return false;
	}

	// Offset from Socket to Root in Socket space, rotated into parent (handSocket) space
	const FVector rootOffsetInSocketSpace = itemSocketRel.Inverse().GetLocation();
	const FVector adjustedRelLoc = root->GetRelativeRotation().RotateVector(rootOffsetInSocketSpace);
	root->SetRelativeLocation(adjustedRelLoc);

	return true;
}

bool UGrabItemInteractionState::TryDetachBySocket(IInteractable* inter)
{
	if (!inter) return false;
	UShapeComponent* root = inter->GetCollisionShape();
	if (!root) return false;
	const FDetachmentTransformRules rules(EDetachmentRule::KeepWorld, true);
	root->DetachFromComponent(rules);
	return true;
}

void UGrabItemInteractionState::HandleOneHandedSimpleGrip(IInteractable* inter, UStateManagerComponent* stateManager, EVRControllerHand primHand)
{
	if (!inter || !m_OwningActor || !stateManager) return;
	if (m_currHandle != EVRHandleType::EVRHT_OneHanded) return;
	if (primHand == EVRControllerHand::None) return;
	//We assume if primary hand is right and we want to switch item's hand, then secondary will be left, otherwise - right
	const EVRControllerHand secHand = GetSecondaryHand(primHand, m_OwningActor);
	if (secHand == EVRControllerHand::None) return;
	FVRControllerButtonsState primButtons;
	if (!GetControllerButtonsState(primButtons, primHand, m_OwningActor)) return;
	const bool isPrimaryPressed = primButtons.bGripPressed;
	FVRControllerButtonsState secondButtons;
	if (!GetControllerButtonsState(secondButtons, secHand, m_OwningActor)) return;
	const bool isSecondaryPressed = secondButtons.bGripPressed;
	if (!isPrimaryPressed)
	{
		bool rightPrimary = false;//Right - true left - false
		IVRCharacterAnimInstanceInterface* anim = inter->GetVRCharacterAnimInstanceInterface();
		bool transfer = false;
		if (isSecondaryPressed)
		{
			UVRInteractionSubsystem* vrInter = GetVRInterSubsystem();
			if (!vrInter || !m_ownersSkelMesh) return;
			//Is Primary hand - Right or Left
			if(!VRHandToBool(primHand, rightPrimary)) return;
			//Get Hand Sockets on a mesh
			if (!anim) return;
			FName primSocketName = anim->GetHandGrabSocketName(rightPrimary);
			FName secSocketName = anim->GetHandGrabSocketName(!rightPrimary);
			if (!m_ownersSkelMesh->DoesSocketExist(primSocketName) || !m_ownersSkelMesh->DoesSocketExist(secSocketName))
				return;
			FVector primSocketLoc = m_ownersSkelMesh->GetSocketLocation(primSocketName);
			FVector secSocketLoc = m_ownersSkelMesh->GetSocketLocation(secSocketName);
			float distanceSq = FVector::DistSquared(primSocketLoc, secSocketLoc);
			if (distanceSq <= HandDistanceExchangeThreshold * HandDistanceExchangeThreshold)
			{
				//Switch hand
				if (ItemGripBehavior == EItemGripType::EIGT_SocketAttach)
				{
					TryDetachBySocket(inter);
				}
				//Enable Motion Controller of the curr primary hand before switch
				RemoveItemFromHitSensorIgnore(inter, primHand);
				EnableMotionControllerHitSensor(inter, primHand, true);
				AddItemToHitSensorIgnore(inter, secHand);
				EnableMotionControllerHitSensor(inter, secHand, false);
				bool itemsSocket = true;
				if (ItemSocketMappingMode == EItemSocketMappingMode::EISM_HandSpecific)
				{
					itemsSocket = GetItemsGrabSocket(secHand);
				}
				//Attach to the new hand
				if (ItemGripBehavior == EItemGripType::EIGT_SocketAttach)
				{
					transfer = TryAttachBySocket(inter, secHand, itemsSocket);
				}
				//Set the new primary hand
				inter->SetHand(secHand, true);
				//Clear Previous
				inter->SetHand(EVRControllerHand::None, false);
			}
		}

		//Case when switch failed
		if (!transfer)
		{
			//Need this, because we have the glitch when we release the item
			AddItemToHitSensorIgnore(inter, primHand);
			if (ItemGripBehavior == EItemGripType::EIGT_SocketAttach)
			{
				TryDetachBySocket(inter);
			}
			stateManager->SwitchState(EItemInteractiveState::EIIS_Idle);
		}
		else //Switch successful
		{
			//Turn off hand adjustment for previous hand
			anim->EnableHandAdjustment(rightPrimary, false);
			anim->ClearHandAdjustments(rightPrimary);
			//Turn on hand adjustment for new hand
			anim->PerformFingerTraces(!rightPrimary);
			anim->EnableHandAdjustment(!rightPrimary, true);
		}
	}
}

void UGrabItemInteractionState::HandleTwoHandedGrip()
{
	if (m_currHandle != EVRHandleType::EVRHT_TwoHanded) return;

}

EVRControllerHand UGrabItemInteractionState::GetSecondaryHand(EVRControllerHand primary, APawn* owner) const
{
	if (primary == EVRControllerHand::None) return primary;
	else if (primary == EVRControllerHand::Right) return EVRControllerHand::Left;
	else if (primary == EVRControllerHand::Left) return EVRControllerHand::Right;
	return EVRControllerHand::None;
}

bool UGrabItemInteractionState::GetItemsGrabSocket(EVRControllerHand hand) const
{
	if (hand == EVRControllerHand::None) return false;
	else if (hand == EVRControllerHand::Right) return true;
	else return false;
}
