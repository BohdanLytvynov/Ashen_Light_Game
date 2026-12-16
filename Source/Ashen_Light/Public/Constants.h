#pragma once

namespace Constants
{
	namespace Gravity
	{
		constexpr static wchar_t* GravityConstant = TEXT("GravityConstant");
		constexpr static wchar_t* LastVerticalVelocity = TEXT("LastVerticalVelocity");
		constexpr static wchar_t* GlobalVerticalVelocity = TEXT("GlobalVerticalVelocity");
	}
	namespace JumpState
	{
		constexpr static wchar_t* PendingJumping = TEXT("PendingJumping");
	}
	namespace LocomotionState
	{
		constexpr static wchar_t* MeshSync = TEXT("MeshSync");
		constexpr static wchar_t* EnableMoveTrigger = TEXT("EnableMoveTrigger");
		constexpr static wchar_t* MoveTriggerHand = TEXT("MoveTriggerHand");
		constexpr static wchar_t* MoveTriggerButton = TEXT("MoveTriggerButton");
		constexpr static wchar_t* MaxStepHeight = TEXT("MaxStepHeight");
		constexpr static wchar_t* InMesh = TEXT("InMesh");
		constexpr static wchar_t* StopMovementAngleThreshold = TEXT("StopMovementAngleThreshold");
	}
}
