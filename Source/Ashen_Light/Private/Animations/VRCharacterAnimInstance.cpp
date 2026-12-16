// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/VRCharacterAnimInstance.h"
#include "Characters/VRCharacter.h"
#include "Camera/CameraComponent.h"
#include "MotionControllerComponent.h"
#include "DrawDebugHelpers.h"
#include "Components/CapsuleComponent.h"
#include "Utilities/Sensors/SensorTraceUtility.h"
#include "Components/Base/HitSensor.h"
#include "Macro.h"


UVRCharacterAnimInstance::UVRCharacterAnimInstance(const FObjectInitializer& init) : Super(init)
{
	m_Initialized = false;
	RightElbowJointTargetLocation = DefRightElbowJointTarget;
	LeftElbowJointTargetLocation = DefLeftElbowJointTarget;
}

void UVRCharacterAnimInstance::Initialize()
{
	if (!m_Initialized)
	{
		//Get Owning Sekeltal Mesh Component
		SkeletalMesh = GetSkelMeshComponent();
		APawn* pawn = TryGetPawnOwner();
		if (!pawn) return;
		//Fail to Cast To Self
		Self = Cast<AVRCharacter>(pawn);
		if (!Self) return;
		//Init local pointers
		CameraComponent = Self->GetVRCamera();
		RightController = Self->GetMotionController(true);
		LeftController = Self->GetMotionController(false);
		m_Initialized = true;
		return;
	}
}

bool UVRCharacterAnimInstance::IsGrounded() const
{
	if (!Self) return false;
	return Self->IsGrounded();
}

float UVRCharacterAnimInstance::GetProjAngleInRad(const FVector& v1, const FVector& v2, const FVector& n,
	bool debug, const FVector& debugLocation) const
{
	const FVector v1Prj = FVector::VectorPlaneProject(v1, n).GetSafeNormal();
	const FVector v2Prj = FVector::VectorPlaneProject(v2, n).GetSafeNormal();
	//Get an angle in radians
	float Dot = FVector::DotProduct(v1Prj, v2Prj);
	Dot = FMath::Clamp(Dot, -1.0f, 1.0f);
	float AngleRad = FMath::Acos(Dot);
	//Cross product to determine rotation direction
	const FVector Cross = FVector::CrossProduct(v1Prj, v2Prj);
	if (FVector::DotProduct(Cross, n) < 0.0f)
	{
		AngleRad = -AngleRad;
	}
	if (debug)
	{
		UWorld* w = this->GetWorld();
		DrawDebugDirectionalArrow(w, debugLocation, debugLocation + v1Prj * 40.f, 20.f, FColor::Red);
		DrawDebugDirectionalArrow(w, debugLocation, debugLocation + v2Prj * 40.f, 20.f, FColor::Green);
	}
	return AngleRad;
}

bool UVRCharacterAnimInstance::IsInGameWorld()
{
	UWorld* world = GetWorld();
	return world && world->IsGameWorld();
}

void UVRCharacterAnimInstance::GetCameraIKPositionForPreview()
{	
	FTransform headTransform = GetBoneTransform(HeadName);
	CameraIKTransform.SetRotation(FQuat(FVector(0.f, 1.f, 0.f), -90.f * (PI / 180.f)));
	CameraIKTransform.SetLocation(headTransform.GetLocation() + PreviewVRCameraLocation);
	CameraIKTransform.SetScale3D(FVector::OneVector);
}

void UVRCharacterAnimInstance::GetLeftMotionControllerPositionForPreview()
{
	FTransform rightHandTransform = GetBoneTransform(LeftLowerArmBoneName);
	RightMotionControllerIKTransform.SetRotation(rightHandTransform.GetRotation());
	RightMotionControllerIKTransform.SetLocation(rightHandTransform.GetLocation() + RightMotionControllerLocation);
	RightMotionControllerIKTransform.SetScale3D(FVector::OneVector);
}

void UVRCharacterAnimInstance::GetRightMotionControllerPositionForPreview()
{
	FTransform leftHandTransform = GetBoneTransform(RightLowerArmBoneName);
	LeftMotionControllerIKTransform.SetRotation(leftHandTransform.GetRotation());
	LeftMotionControllerIKTransform.SetLocation(leftHandTransform.GetLocation() + LeftMotionControllerLocation);
	LeftMotionControllerIKTransform.SetScale3D(FVector::OneVector);
}

FTransform UVRCharacterAnimInstance::GetBoneTransform(FName boneName)
{
	if (!SkeletalMesh || boneName.IsNone() || !SkeletalMesh->DoesSocketExist(boneName)) return FTransform::Identity;
	//Socket == bone
	return SkeletalMesh->GetSocketTransform(boneName, ERelativeTransformSpace::RTS_Component);
}

FTransform UVRCharacterAnimInstance::GetBoneTransform(FName boneName, ERelativeTransformSpace space)
{
	if (!SkeletalMesh || boneName.IsNone() || !SkeletalMesh->DoesSocketExist(boneName)) return FTransform::Identity;
	//Socket == bone
	return SkeletalMesh->GetSocketTransform(boneName, space);
}

void UVRCharacterAnimInstance::UpdateControllerStates()
{
	if (bIsRightTriggerPressed)
	{
		RightMotionControllerAnimState = EVRControllerState::VRCS_Triggering;
		RightHandParam = 1.f;
	}
	else if (bIsRightGripPressed)
	{
		RightMotionControllerAnimState = EVRControllerState::VRCS_Grabbing;
		RightHandParam = 0.5f;
	}
	else
	{
		RightMotionControllerAnimState = EVRControllerState::VRCS_Neutral;
		RightHandParam = 0.f;
	}
	
	if (bIsLeftTriggerPressed)
	{
		LeftMotionControllerAnimState = EVRControllerState::VRCS_Triggering;
		LeftHandParam = 1.f;
	}
	else if (bIsLeftGripPressed)
	{
		LeftMotionControllerAnimState = EVRControllerState::VRCS_Grabbing;
		LeftHandParam = 0.5f;
	}
	else
	{
		LeftMotionControllerAnimState = EVRControllerState::VRCS_Neutral;
		LeftHandParam = 0.f;
	}
}

void UVRCharacterAnimInstance::CalculateUniversalScaleFactor(float cameraLocation)
{
	if (!SkeletalMesh || !Self) return;
	//Now we need reference skeleton. In the initial pose.
	const FReferenceSkeleton& RefSkeleton = SkeletalMesh->SkeletalMesh->GetRefSkeleton();
	//Get index of the Bone
	int32 HeadIndex = RefSkeleton.FindBoneIndex(HeadName);
	if (HeadIndex == INDEX_NONE) return;
	FTransform RefHeadTransform = FTransform::Identity;
	int32 CurrBoneIndex = HeadIndex;
	//Head bone is located within the hierarchy of the bones.
	// We need to go from current bone to its root bone and multiply Transformation Matrices
	const FTransformArrayA2 trArray = RefSkeleton.GetRefBonePose();
	while (CurrBoneIndex != INDEX_NONE)
	{
		RefHeadTransform = RefHeadTransform * trArray[CurrBoneIndex];
		//Parent Bone index
		CurrBoneIndex = RefSkeleton.GetParentIndex(CurrBoneIndex);
	}
	//Transform of the bone relative to the root bone of the Skeletal mesh
	float BaseHeadZ = RefHeadTransform.GetLocation().Z;
	if (FMath::IsNearlyZero(BaseHeadZ)) return;
	UniversalScaleFactor = cameraLocation / BaseHeadZ;//Scale factor
	//Difference between the base head bone Z and Camera Z
	CameraHeadDelta = cameraLocation - BaseHeadZ;
	//As we change scale factor we need to recalculate distances for IK
	CalculateIKDistances();
}

void UVRCharacterAnimInstance::CalculateElbowJointTarget(float DeltaTime)
{
	CalculateElbowJointTarget(true, DeltaTime);
	CalculateElbowJointTarget(false, DeltaTime);
}

void UVRCharacterAnimInstance::CalculateSpineRotation(float DeltaTime)
{
	CalculateSpineRotationAccordingToTheControllerLocation(true, DeltaTime);
	CalculateSpineRotationAccordingToTheControllerLocation(false, DeltaTime);
}

void UVRCharacterAnimInstance::CalculateFootIKEffectors(AActor* current, float DeltaTime)
{
	CalculateFootIKEffector(current, true, DeltaTime);
	CalculateFootIKEffector(current, false, DeltaTime);
}

void UVRCharacterAnimInstance::CalculateFootHeight()
{
	if (!SkeletalMesh) return;
	FVector start = SkeletalMesh->GetSocketLocation(RightFootBoneSocketName);
	FVector end = SkeletalMesh->GetSocketLocation(RightBallSocketName);
	footHeight = start.Z - end.Z;
}

float UVRCharacterAnimInstance::GetUniversalScaleFactorForPreview()
{
	//Here logic is simple we use value from the editor
	if (!SkeletalMesh) return 1.0f;
	FTransform headBoneTransform = GetBoneTransform(HeadName);
	float headZ = headBoneTransform.GetLocation().Z;
	if (FMath::IsNearlyZero(headZ))
	{
		return 1.0f;
	}
	float factor = PreviewVRCameraLocation.Z / headZ;
	return FMath::IsNearlyZero(factor) ? 1.f : factor;
}

void UVRCharacterAnimInstance::CalculateCrouching(float DeltaTime)
{
	if (!Self) return;
	float depth = 0.f;
	bool crouching = Self->IsCrouching(&depth);	

	if (crouching)
	{
		CrouchDepth = depth;
		UseHeadIK = FMath::FInterpTo(UseHeadIK, 0.f, DeltaTime, HeadIKInterpolationConstant);
	}
	else
	{
		CrouchDepth = 0.f;
		UseHeadIK = FMath::FInterpTo(UseHeadIK, 1.f, DeltaTime, HeadIKInterpolationConstant);
	}
}

void UVRCharacterAnimInstance::CalculateIKDistances()
{
	if (!SkeletalMesh) return;
	FVector shoulderPos = SkeletalMesh->GetSocketTransform(RightUpperArmSocketName, ERelativeTransformSpace::RTS_Component).GetLocation();
	FVector elbowPos = SkeletalMesh->GetSocketTransform(RightLowerArmSocketName, ERelativeTransformSpace::RTS_Component).GetLocation();
	FVector wristPos = SkeletalMesh->GetSocketTransform(RightHandSocketName, ERelativeTransformSpace::RTS_Component).GetLocation();
	FVector midStart = SkeletalMesh->GetSocketTransform(LeftMiddleSocketName, ERelativeTransformSpace::RTS_Component).GetLocation();
	FVector midEnd = SkeletalMesh->GetSocketTransform(LeftThirdDistalSocketName, ERelativeTransformSpace::RTS_Component).GetLocation();
	lowerArmLength = FVector::Distance(shoulderPos, elbowPos);
	handLength = FVector::Distance(elbowPos, wristPos);
	elbowJointTargetDistance = (lowerArmLength + handLength) * 0.5f;
	middleFingerLength = FVector::Distance(midStart, midEnd) + middleDistantFalangLength;
}

void UVRCharacterAnimInstance::CalculateElbowJointTarget(bool right, float deltaTime)
{
	if (!SkeletalMesh) return;
	UMotionControllerComponent* controller = right ? RightController : LeftController;
	if (!controller) return;
	//Get All required Sockets	
	FName handSocket = right ? RightHandSocketName : LeftHandSocketName;
	FName middleSocket = right ? RightMiddleSocketName : LeftMiddleSocketName;
	FName indexSocket = right ? RightIndexSocketName : LeftIndexSocketName;
	FName shoulderSocket = right ? RightUpperArmSocketName : LeftUpperArmSocketName;
	FName elbowSocket = right ? RightLowerArmSocketName : LeftLowerArmSocketName;
	//Build Palm Plane
	FVector middleToHand = (SkeletalMesh->GetSocketLocation(middleSocket) - SkeletalMesh->GetSocketLocation(handSocket)).GetSafeNormal();
	FVector middleToIndex = (SkeletalMesh->GetSocketLocation(indexSocket) - SkeletalMesh->GetSocketLocation(handSocket)).GetSafeNormal();
	FVector planeNormal = FVector::CrossProduct(middleToHand, middleToIndex);
	FVector handAxis = (SkeletalMesh->GetSocketLocation(handSocket) - SkeletalMesh->GetSocketLocation(shoulderSocket)).GetSafeNormal();
	FVector elbowLocation = SkeletalMesh->GetSocketLocation(elbowSocket);
	FVector referencedNormalPlane;
	if (right)
	{
		planeNormal *= -1.f;
	}
	float rightAngle = 0.f;
	float leftAngle = 0.f;
	FVector prjPlaneNormal = FVector::VectorPlaneProject(planeNormal, handAxis).GetSafeNormal();	
	FTransform skelMeshTransform = SkeletalMesh->GetComponentTransform();
	FVector elbowDir = FVector::CrossProduct(handAxis, prjPlaneNormal).GetSafeNormal();
	if (right)
	{
		elbowDir *= -1.f;
	}
	FVector newElbowJointTarget = elbowLocation + elbowDir * elbowJointTargetDistance;
	FVector newElbowJointTargetLocal = skelMeshTransform.InverseTransformPosition(newElbowJointTarget);
	if (right)
	{
		RightPalmPlaneNormal = prjPlaneNormal;
		referencedNormalPlane = RightPalmPlaneNormal;
		//Always Clamp [-1 ; 1]
		const float DotVal = FMath::Clamp(FVector::DotProduct(RightPalmPlaneNormal, prjPlaneNormal), -1.f, 1.f);
		rightAngle = FMath::RadiansToDegrees(FMath::Acos(DotVal));
		if (rightAngle > RightElbowIKThreshold)
		{
			RightElbowJointTargetLocation = FMath::VInterpTo(RightElbowJointTargetLocation, newElbowJointTargetLocal,
				deltaTime, ElbowJointTargetInterpolationConstant);
		}
		else
		{
			RightElbowJointTargetLocation = FMath::VInterpTo(RightElbowJointTargetLocation, DefRightElbowJointTarget, 
				deltaTime, ElbowJointTargetInterpolationConstant);
		}
	}
	else
	{
		LeftPalmPlaneNormal = prjPlaneNormal;
		referencedNormalPlane = LeftPalmPlaneNormal;
		//Always Clamp [-1 ; 1]
		const float DotVal = FMath::Clamp(FVector::DotProduct(LeftPalmPlaneNormal, prjPlaneNormal), -1.f, 1.f);
		leftAngle = FMath::RadiansToDegrees(FMath::Acos(DotVal));
		if (leftAngle > LeftElbowIKThreshold)
		{
			LeftElbowJointTargetLocation = FMath::VInterpTo(LeftElbowJointTargetLocation, newElbowJointTargetLocal,
				deltaTime,  ElbowJointTargetInterpolationConstant);
		}
		else
		{
			LeftElbowJointTargetLocation = FMath::VInterpTo(LeftElbowJointTargetLocation, DefLeftElbowJointTarget,
				deltaTime, ElbowJointTargetInterpolationConstant);
		}
	}

	if (!DebugElbowJointTarget)	return;
	FVector controllerPos = controller->GetComponentLocation();
	UWorld* w = GetWorld();
	DrawDebugDirectionalArrow(w, controllerPos, controllerPos + handAxis * 60.f, 10.f, FColor::Orange);
	DrawDebugDirectionalArrow(w, controllerPos, controllerPos + prjPlaneNormal * 40.f, 10.f, FColor::Blue);
	DrawDebugDirectionalArrow(w, controllerPos, controllerPos + referencedNormalPlane * 40.f, 10.f, FColor::Red);
	DrawDebugDirectionalArrow(w, controllerPos, controllerPos + referencedNormalPlane * 40.f, 10.f, FColor::Red);
	DrawDebugDirectionalArrow(w, elbowLocation, elbowLocation + elbowDir * 40.f, 10.f, FColor::Green);
	DrawDebugDirectionalArrow(w, elbowLocation, elbowLocation + elbowDir * 40.f, 10.f, FColor::Green);
	if (right)
	{
		if (GEngine)
			GEngine->AddOnScreenDebugMessage(1, 5, FColor::Red, FString::Printf(TEXT("Right Angle: %f"), rightAngle));
		DrawDebugSphere(w, skelMeshTransform.TransformPosition(RightElbowJointTargetLocation), 10.f, 8, FColor::Red);
	}
	else
	{
		if (GEngine)
			GEngine->AddOnScreenDebugMessage(2, 5, FColor::Red, FString::Printf(TEXT("Left Angle: %f"), leftAngle));
		DrawDebugSphere(w, skelMeshTransform.TransformPosition(LeftElbowJointTargetLocation), 10.f, 8, FColor::Green);
	}
}

void UVRCharacterAnimInstance::CalculateFootIKEffector(AActor* currentActor, bool right, float DeltaTime)
{
	UWorld* w = GetWorld();
	if (!SkeletalMesh || !Self || !w || !currentActor) return;
	FName footSocket = right ? RightFootBoneSocketName : LeftFootBoneSocketName;
	FVector wFootSocketPos = SkeletalMesh->GetSocketLocation(footSocket);
	UCapsuleComponent* caps = Self->GetCapsuleComponent();
	if (!caps) return;
	FVector wCaps = caps->GetComponentLocation();
	FVector start = FVector(wFootSocketPos.X, wFootSocketPos.Y, wCaps.Z);
	FVector end = start - FVector(0.f, 0.f, caps->GetScaledCapsuleHalfHeight() + FloorDetectionThreshold);
	FHitResult outHit;
	bool obstacleHit;
	FHitResult obstacleHitResult;
	AActor* obstacle = Self->GetObstacle(obstacleHit, obstacleHitResult);
	FCollisionQueryParams queryParams;
	if (obstacleHit && obstacle)
	{
		queryParams.AddIgnoredActor(obstacle);
	}
	queryParams.AddIgnoredActor(currentActor);
	FCollisionObjectQueryParams queryObjParams;
	queryObjParams.AddObjectTypesToQuery(ECC_WorldStatic);
	queryObjParams.AddObjectTypesToQuery(ECC_WorldDynamic);
	bool gHit = w->LineTraceSingleByObjectType(outHit, start, end, queryObjParams, queryParams);
	FVector TargetEffector = FVector::ZeroVector;
	if (gHit && outHit.bBlockingHit)
	{
		float rawFloorDelta = outHit.ImpactPoint.Z - wFootSocketPos.Z;
		float crouchDepth = 0.f;
		bool isCrouching = Self->IsCrouching(&crouchDepth);
		float finalDelta = 0.f;
		if (right)
		{
			finalDelta = -(rawFloorDelta + crouchDepth);
			if (isCrouching)
			{
				finalDelta += footHeight;
			}
		}
		else
		{
			finalDelta = rawFloorDelta + crouchDepth;
			if (isCrouching)
			{
				finalDelta -= footHeight;
			}
		}
		
		TargetEffector = FVector(finalDelta, 0.f, 0.f);
	}
	float InterpSpeed = 15.0f;
	if (right)
	{
		RightFootEffectorLocation = FMath::VInterpTo(RightFootEffectorLocation, TargetEffector, DeltaTime, InterpSpeed);
	}
	else
	{
		LeftFootEffectorLocation = FMath::VInterpTo(LeftFootEffectorLocation, TargetEffector, DeltaTime, InterpSpeed);
	}
	if (!DebugFootIKEffectors) return;
	if (gHit)
	{
		DrawDebugSphere(w, outHit.ImpactPoint, 5.f, 8, FColor::Red);
	}

	DrawDebugSphere(w, start, 5.f, 8, FColor::Blue);
	DrawDebugSphere(w, end, 5.f, 8, FColor::Green);
}

void UVRCharacterAnimInstance::CalculateSpineRotationAccordingToTheControllerLocation(bool right, float deltaTime)
{
	if (!SkeletalMesh) return;
	FName shoulderSocket = right ? RightUpperArmSocketName : LeftUpperArmSocketName;
	UMotionControllerComponent* controller = right ? RightController : LeftController;
	if (!controller) return;
	FVector shoulderPos = SkeletalMesh->GetSocketLocation(shoulderSocket);
	//Calculate arm Vector
	FVector armVector = controller->GetComponentLocation() - shoulderPos;
	//Calculate current distance from shoulder to controller (dist squared)
	float distFromShoulderToController = armVector.Size();
	//Length of the arm
	float handLengthCached = handLength + lowerArmLength;
	float delta = distFromShoulderToController - handLengthCached;
	//Get Forward Vector of the Skeletal Mesh Component
	FVector skelMeshForward = SkeletalMesh->GetRightVector();
	//Normalized armVector
	FVector armAxis = armVector.GetSafeNormal();
	float prjAxis = FVector::DotProduct(skelMeshForward, armAxis);
	float angle = 0.f;
	//Case when real Motion Controller Position is greater then hand socket position - Calculate Spine Rotation
	if (delta > 0.f && prjAxis > 0.f)
	{
		//Calculate Spine Rotation
		//Calculate angle for rotation
		FVector spine_03Location = SkeletalMesh->GetSocketLocation(FName(Spine03SocketName));
		float r = (shoulderPos - spine_03Location).Size();
		//sin(a) = delta / r, asin(sin(a)) = asin(delta / r) => a = asin(delta / r), asin(x) x in [-1 ; 1]
		angle = FMath::RadiansToDegrees(FMath::Asin(FMath::Clamp(delta / r, -1.f, 1.f)));
	}
	else 
	{
		EVRControllerState state = right ? RightMotionControllerAnimState : LeftMotionControllerAnimState;
		if (state == EVRControllerState::VRCS_Triggering)
		{
			//We should calculate Spine rotation cause we are going to deliver Hook punch
			//To do implement Horizontal Delta Logic
		}
	}
	//Cache angle for right and left hand
	if (right)
	{
		angle *= -1.f;
		rightSpineTargetAngle = angle;
	}
	else
	{
		leftSpineTargetAngle = angle;
	}

	float targetRotAngle = rightSpineTargetAngle + leftSpineTargetAngle;

	//Calculate the propriate rotations of spine03, spine02, spine01
	Spine03Rot = FMath::FInterpTo(Spine03Rot, targetRotAngle * Spine03BoneWeight, deltaTime, SpineIKInterpolationConstant);
	Spine02Rot = FMath::FInterpTo(Spine02Rot, targetRotAngle * Spine02BoneWeight, deltaTime, SpineIKInterpolationConstant);
	Spine01Rot = FMath::FInterpTo(Spine01Rot, targetRotAngle * Spine01BoneWeight, deltaTime, SpineIKInterpolationConstant);
	
	if (!DebugSpineRotation) return;
	UWorld* w = GetWorld();
	DrawDebugDirectionalArrow(w, controller->GetComponentLocation(),
		controller->GetComponentLocation() + armAxis * 20.f, 10.f, FColor::Orange);
	DrawDebugDirectionalArrow(w, controller->GetComponentLocation(),
		controller->GetComponentLocation() + skelMeshForward * 20.f, 10.f, FColor::Red);
	if (right)
	{
		if (GEngine)
			GEngine->AddOnScreenDebugMessage(4, 0.f, FColor::Red, FString::Printf(TEXT("Right Spine angle: %f"), angle));
	}
	else
	{
		if (GEngine)
			GEngine->AddOnScreenDebugMessage(5, 0.f, FColor::Red, FString::Printf(TEXT("Left Spine angle: %f"), angle));
	}
}

void UVRCharacterAnimInstance::CalculateLegIkEnable(float DeltaTime)
{
	if (!Self) return;
	const bool isGrounded = Self->IsGrounded();
	if (!isGrounded)
	{
		LegIkEnable = FMath::FInterpTo(LegIkEnable, 0.f, DeltaTime, LegIKInterpolationConstant);
	}
	else if(isGrounded && Self->IsCrouching())
	{
		LegIkEnable = FMath::FInterpTo(LegIkEnable, 1.f, DeltaTime, LegIKInterpolationConstant);
	}
	else
	{
		LegIkEnable = FMath::FInterpTo(LegIkEnable, 0.f, DeltaTime, LegIKInterpolationConstant);
	}
}

void UVRCharacterAnimInstance::CalculateLayerBlendForLegs(float DeltaTime)
{
	if (!Self) return;
	if (Self->IsJumping())
	{
		EnableLayerBlendForLegs = FMath::FInterpTo(EnableLayerBlendForLegs, 1.f, DeltaTime, LayerBlendInterpolationConstant);
	}
	else
	{
		EnableLayerBlendForLegs = FMath::FInterpTo(EnableLayerBlendForLegs, 0.f, DeltaTime, LayerBlendInterpolationConstant);
	}
}

void UVRCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	Initialize();
	if (IsInGameWorld())
	{
		//We are in real game World. We need real velocity and real IK Effectors Positions from devices
		//Don't compute the FTransforms of Bones and Sockets here use Pawn Tick for that
		GetGroundVelocity();
		GetCameraIKTransform(DeltaSeconds);
		HandleJumpAnim();
		CalculateCrouching(DeltaSeconds);
		CalculateLegIkEnable(DeltaSeconds);
		CalculateLayerBlendForLegs(DeltaSeconds);
		CalculateFootIKEffectors(Self, DeltaSeconds);
		CalculateSpineRotation(DeltaSeconds);
		CalculateMotionControllerTransform(RightController, true, DeltaSeconds);
		CalculateMotionControllerTransform(LeftController, false, DeltaSeconds);
		DrawDebugHandSockets();
		//Use only for debug
		DrawHandTraces();
		//Calculate hand fingers effectors positions
		CalculateHandFingersPositions();
	}
}

void UVRCharacterAnimInstance::NativePostEvaluateAnimation()
{
	if (!m_Initialized)
	{
		SkeletalMesh = GetSkelMeshComponent();
		UniversalScaleFactor = GetUniversalScaleFactorForPreview();
		m_Initialized = true;
	}

	//Not in PIE
	if (!IsInGameWorld())
	{
		GetCameraIKPositionForPreview();
		GetLeftMotionControllerPositionForPreview();
		GetRightMotionControllerPositionForPreview();
	}
}

void UVRCharacterAnimInstance::GetCameraIKTransform(float deltaTime)
{
	if (!SkeletalMesh || !CameraComponent) return;
	//Get Global Mesh Transform
	const FTransform MeshTransform = SkeletalMesh->GetComponentTransform();
	//Get Global VR Camera Transform
	const FTransform HMDTransform = CameraComponent->GetComponentTransform();
	//Suppose that the origin of the mesh is the origin of the coordinate system where Camera is located
	FTransform RelativeHMD = HMDTransform.GetRelativeTransform(MeshTransform);
	//Location of the camera relative to the mesh origin
	FVector NeckLocation = RelativeHMD.GetLocation();
	//Adjust Offsets according to US
	float adjEyeZOffset = EyeZOffset;
	if (CameraHeadDelta < 0)
	{
		adjEyeZOffset = EyeZOffset * -1.f;
	}	
	//Apply adjustments
	NeckLocation.Y -= EyeYOffset;
	NeckLocation.Z -= adjEyeZOffset;
	//Set location of the Transform
	CameraIKTransform.SetLocation(NeckLocation);
	// Get Euler Angles:
	FVector e = RelativeHMD.GetRotation().Euler();
	float clampedPitch = FMath::Clamp(e.Y, -MaxHeadPitchDownDeg, MaxHeadPitchUpDeg);
	if (e.Y >= -MaxHeadPitchDownDeg && e.Y < MaxHeadPitchUpDeg)
	{
		UseHeadRotation = FMath::FInterpTo(UseHeadRotation, 1.f, deltaTime, HeadIKInterpolationConstant);
		UseHeadIK = FMath::FInterpTo(UseHeadRotation, 1.f, deltaTime, HeadIKInterpolationConstant);;
	}
	else
	{
		UseHeadIK = FMath::FInterpTo(UseHeadRotation, 0.f, deltaTime, HeadIKInterpolationConstant);;
		UseHeadRotation = FMath::FInterpTo(UseHeadRotation, 0.f, deltaTime, HeadIKInterpolationConstant);;
	}
	// Degrees to Radians
	float pitchRad = FMath::DegreesToRadians(clampedPitch);
	float yawRad = FMath::DegreesToRadians(e.Z);
	// Pure rotation quats for Z and then Y rotation
	const FQuat YawQuat(RelativeHMD.GetUnitAxis(EAxis::Z), yawRad);
	const FQuat PitchQuat(RelativeHMD.GetUnitAxis(EAxis::Y), -pitchRad);
	// Skeleton fixes
	const FQuat FixupY(FVector(0.f, 1.f, 0.f), FMath::DegreesToRadians(-90.f));
	const FQuat FixupX(FVector(1.f, 0.f, 0.f), FMath::DegreesToRadians(-90.f));
	// Building final Quat
	FQuat FinalHeadQuat = YawQuat * PitchQuat * FixupY * FixupX;
	CameraIKTransform.SetRotation(FinalHeadQuat);
	CameraIKTransform.SetScale3D(FVector::OneVector);
}

void UVRCharacterAnimInstance::CalculateTracePath()
{
	CalculateHandTracePath(true);
	CalculateHandTracePath(false);
}

void UVRCharacterAnimInstance::BuildHandTraceDictionaries()
{
	m_LeftHandTracePoints.Add(k1);
	m_LeftHandTracePoints.Add(k2);
	m_LeftHandTracePoints.Add(k3);
	m_LeftHandTracePoints.Add(k4);
	m_LeftHandTracePoints.Add(k5);

	m_RightHandTracePoints.Add(k1);
	m_RightHandTracePoints.Add(k2);
	m_RightHandTracePoints.Add(k3);
	m_RightHandTracePoints.Add(k4);
	m_RightHandTracePoints.Add(k5);

	m_LeftHandEffectorPositionsInHandSpace.Add(k1);
	m_LeftHandEffectorPositionsInHandSpace.Add(k2);
	m_LeftHandEffectorPositionsInHandSpace.Add(k3);
	m_LeftHandEffectorPositionsInHandSpace.Add(k4);
	m_LeftHandEffectorPositionsInHandSpace.Add(k5);

	m_RightHandEffectorPositionsInHandSpace.Add(k1);
	m_RightHandEffectorPositionsInHandSpace.Add(k2);
	m_RightHandEffectorPositionsInHandSpace.Add(k3);
	m_RightHandEffectorPositionsInHandSpace.Add(k4);
	m_RightHandEffectorPositionsInHandSpace.Add(k5);
	
	LeftHandEffectorPositions.Add(k1);
	LeftHandEffectorPositions.Add(k2);
	LeftHandEffectorPositions.Add(k3);
	LeftHandEffectorPositions.Add(k4);
	LeftHandEffectorPositions.Add(k5);
	
	RightHandEffectorPositions.Add(k1);
	RightHandEffectorPositions.Add(k2);
	RightHandEffectorPositions.Add(k3);
	RightHandEffectorPositions.Add(k4);
	RightHandEffectorPositions.Add(k5);
}

void UVRCharacterAnimInstance::DrawHandTraces()
{
	if (!DebugHandTraces) return;
	if (!SkeletalMesh) return;
	//Left hand
	FTransform handTransform = SkeletalMesh->GetSocketTransform(LeftHandSocketName);	
	UWorld* w = GetWorld();
	if (!w) return;
	for (const auto& kv : m_LeftHandTracePoints)//O(N^2)
	{
		for (const FVector v : m_LeftHandTracePoints[kv.Key])
		{
			DrawDebugSphere(w, handTransform.TransformPosition(v), DebugSphereRadius, 6, FColor::Green);
		}
	}
	//Right hand
	handTransform = SkeletalMesh->GetSocketTransform(RightHandSocketName);
	
	for (const auto& kv : m_RightHandTracePoints)//O(N^2)
	{
		for (const FVector v : m_RightHandTracePoints[kv.Key])
		{
			DrawDebugSphere(w, handTransform.TransformPosition(v), DebugSphereRadius, 6, FColor::Green);
		}
	}
}

void UVRCharacterAnimInstance::CalculateStepsForTracePathes()
{
	if (LeftHandTracePointAmount > 0)
	{
		m_LeftHandTraceStep = 0.5f / (float)LeftHandTracePointAmount;
	}
	if (RightHandTracePointAmount > 0)
	{
		m_RightHandTraceStep = 0.5f / (float)RightHandTracePointAmount;
	}
}

void UVRCharacterAnimInstance::SetInterpTimeForTracePathCalculations()
{
	m_RightHandAnimInterpTime = GetBlendSpaceInterpTime(true);
	m_LeftHandAnimInterpTime = GetBlendSpaceInterpTime(false);
	SetBlendSpaceInterpTime(true, 0.f);
	SetBlendSpaceInterpTime(false, 0.f);
}

void UVRCharacterAnimInstance::CalculateHandFingersPositions()
{
	if (bIsRightGripPressed && EnableRightHandGrabAdjustment == True)
	{
		CalculateHandFingerPosition(true);
	}
	else if (bIsLeftGripPressed && EnableLeftHandGrabAdjustment == True)
	{
		CalculateHandFingerPosition(false);
	}
}

void UVRCharacterAnimInstance::GetGroundVelocity()
{
	if (!Self) return;
	GroundVelocity = Self->GetGroundVelocityRatio();
}

void UVRCharacterAnimInstance::CalculateMotionControllerTransform(
	UMotionControllerComponent* comp,
	bool right, float DeltaTime)
{
	if (!comp || !SkeletalMesh || !Self) return;

	FName elbowSocket = right ? RightLowerArmSocketName : LeftLowerArmSocketName;
	if (elbowSocket.IsNone()) return;

	const FVector elbowPos = SkeletalMesh->GetSocketLocation(elbowSocket);
	const FVector motionContrPos = comp->GetComponentLocation();

	UHitSensor* hitSensor = (UHitSensor*)Self->GetMotionControllerHitSensor(right);
	FVector targetPushOutOffset = FVector::ZeroVector;
	FHitResult objHit;

	if (hitSensor)
	{
		const float SphereRadius = 10.0f;
		float multipl = right ? RightObstacleSensorDistanceMultipl : LeftObstacleSensorDistanceMultipl;
		FVector elbowToMotionContr = (motionContrPos - elbowPos) * multipl;
		FVector end = elbowPos + elbowToMotionContr;

		bool bHit = FSensorTraceUtility::PerformTraceWithSensorConfig(
			hitSensor,
			elbowPos,
			end,
			FQuat::Identity,
			FCollisionShape::MakeSphere(SphereRadius),
			false,
			objHit,
			DebugHandObstacleSensor
		);

		if (bHit && objHit.bBlockingHit)
		{
			FVector impactToMotionContr = motionContrPos - objHit.ImpactPoint;
			float depthAlongNormal = FVector::DotProduct(impactToMotionContr, objHit.ImpactNormal);
			if (depthAlongNormal < SphereRadius)
			{
				float pushDistance = SphereRadius - depthAlongNormal;
				EVRControllerState currState = right ? RightMotionControllerAnimState : LeftMotionControllerAnimState;
				if (currState == EVRControllerState::VRCS_Neutral)
				{
					pushDistance += middleFingerLength;
				}
				targetPushOutOffset = objHit.ImpactNormal * pushDistance;
			}
		}
	}

	// 1. Interpolate push-out offset
	FVector& currentOffset = right ? RightHandPushOutOffset : LeftHandPushOutOffset;
	currentOffset = FMath::VInterpTo(currentOffset, targetPushOutOffset, DeltaTime, PushOutInterpSpeed);
		
	// 3. Apply base transform + surface rotation together
	FTransform& targetIKTransform = right ? RightMotionControllerIKTransform : LeftMotionControllerIKTransform;
	CalculateDefaultMotionControllerIKTransform(comp, right, targetIKTransform, currentOffset);
}

void UVRCharacterAnimInstance::CalculateDefaultMotionControllerIKTransform(
	UMotionControllerComponent* comp,
	bool right,
	FTransform& mcTransform,
	const FVector& pushOutOffset)
{
	if (!SkeletalMesh || !comp) return;
	//Get World Mesh Transform
	const FTransform MeshTransform = SkeletalMesh->GetComponentTransform();
	//Calculate final world location of the hand
	FVector finalWorldLocation = comp->GetComponentLocation() + pushOutOffset;
	//Get current world rotation of the motion controller as a Q
	FQuat worldRotation = comp->GetComponentTransform().GetRotation();
	//Get default rotation offset for each Motion Controller
	FQuat offsetRot = right ? RightHandRotOffset.Quaternion() : LeftHandRotOffset.Quaternion();
	//Apply rotation offset
	FQuat baseHandWorldRotation = worldRotation * offsetRot;
	//Build final world transform
	FTransform worldTransform(baseHandWorldRotation, finalWorldLocation, FVector::OneVector);
	//Convert transform to the Skeletal Mesh origin
	mcTransform = worldTransform.GetRelativeTransform(MeshTransform);
}

void UVRCharacterAnimInstance::HandleJumpAnim()
{
	if (!Self) return;
	if (Self->IsJumping())
	{
		UseHeadIK = 0.f;
	}
	else
	{
		UseHeadIK = 1.f;
	}
}

void UVRCharacterAnimInstance::CalculateHandTracePath(bool right)
{
	if (!SkeletalMesh) return;
	bool& handTracePathCalculated = right ? m_RightHandTracePathCalculated : m_LeftHandTracePathCalculated;
	if (handTracePathCalculated) return;
	const float step =  right ? m_RightHandTraceStep : m_LeftHandTraceStep;

	const FName I = right ? RightFirstDistalSocketName : LeftFirstDistalSocketName;
	const FName II = right ? RightSecondtDistalSocketName : LeftSecondDistalSocketName;
	const FName III = right ? RightThirdDistalSocketName : LeftThirdDistalSocketName;
	const FName IV = right ? RightFourthDistalSocketName : LeftFourthDistalSocketName;
	const FName V = right ? RightFifthDistalSocketName : LeftFifthDistalSocketName;
	
	const FName handSocket = right ? RightHandSocketName : LeftHandSocketName;
	TMap<FName, TArray<FVector>>& map = right ? m_RightHandTracePoints : m_LeftHandTracePoints;
	const FTransform handSocketW = SkeletalMesh->GetSocketTransform(handSocket);
	//Get socket location in a world space distal
	const FVector IWpos = SkeletalMesh->GetSocketLocation(I);
	const FVector IIWpos = SkeletalMesh->GetSocketLocation(II);
	const FVector IIIWpos = SkeletalMesh->GetSocketLocation(III);
	const FVector IVWpos = SkeletalMesh->GetSocketLocation(IV);
	const FVector VWpos = SkeletalMesh->GetSocketLocation(V);

	map[k1].AddUnique(handSocketW.InverseTransformPosition(IWpos));
	map[k2].AddUnique(handSocketW.InverseTransformPosition(IIWpos));
	map[k3].AddUnique(handSocketW.InverseTransformPosition(IIIWpos));
	map[k4].AddUnique(handSocketW.InverseTransformPosition(IVWpos));
	map[k5].AddUnique(handSocketW.InverseTransformPosition(VWpos));

	float& handParam = right ? RightHandParam : LeftHandParam;
	handParam += step;
	if (handParam > 0.5f)
	{
		SetBlendSpaceInterpTime(true, m_RightHandAnimInterpTime);
		SetBlendSpaceInterpTime(false, m_LeftHandAnimInterpTime);
		handTracePathCalculated = true;
		handParam = 0.f;
	}	
}

float UVRCharacterAnimInstance::GetBlendSpaceInterpTime(bool right) const
{
	const UBlendSpaceBase* bs = right ? RightHandAnimBlendSpace : LeftHandAnimBlendSpace;
	if (!bs) return 0.f;
	return bs->InterpolationParam[0].InterpolationTime;
}

void UVRCharacterAnimInstance::SetBlendSpaceInterpTime(bool right, float interpTime)
{
	UBlendSpaceBase* bs = right ? RightHandAnimBlendSpace : LeftHandAnimBlendSpace;
	if (!bs) return;
	bs->InterpolationParam[0].InterpolationTime = interpTime;
}

void UVRCharacterAnimInstance::PerformFingerTraces(bool right)
{
	if (!SkeletalMesh) return;
	const TMap<FName, TArray<FVector>>& map = right ? m_RightHandTracePoints : m_LeftHandTracePoints;
	TMap<FName, FVector>& handEffector = right ? m_RightHandEffectorPositionsInHandSpace : m_LeftHandEffectorPositionsInHandSpace;
	const FName handSocket = right ? RightHandSocketName : LeftHandSocketName;
	float traceSphereRadius = right ? RightHandTraceSphereRadius : LeftHandTraceSphereRadius;
	if (handSocket.IsNone() || !SkeletalMesh->DoesSocketExist(handSocket)) return;
	const FTransform handW = SkeletalMesh->GetSocketTransform(handSocket);
	UWorld* w = GetWorld();
	if (!w) return;
	FCollisionQueryParams colQueryParams;
	colQueryParams.bTraceComplex = true;
	FCollisionObjectQueryParams colObjQueryParams;
	FCollisionShape shape;
	colObjQueryParams.AddObjectTypesToQuery(FingerPosAdjustment);
	shape.SetSphere(traceSphereRadius);
	bool hit = false;
	for (const auto& kv : map)
	{
		for (int i = 0; i < kv.Value.Num() - 1; ++i)
		{
			//Transform position to world space
			FVector start = handW.TransformPosition(kv.Value[i]);
			FVector end = handW.TransformPosition(kv.Value[i + 1]);
			FHitResult hitRes;
			hit = w->SweepSingleByObjectType(hitRes, start, end, FQuat::Identity, colObjQueryParams, shape, colQueryParams);
			if (hit && hitRes.bBlockingHit)
			{
				//Transform position to the Hand Space
				FVector effectPos = handW.InverseTransformPosition(hitRes.ImpactPoint);
				handEffector[kv.Key] = effectPos;
				break;
			}
		}
		//If the trace completed and we don't hit anything
		if (!hit)
		{
			handEffector[kv.Key] = map[kv.Key][0];// Take the initial position of the finger in the opened hand
		}
	}
}

void UVRCharacterAnimInstance::CalculateHandFingerPosition(bool right)
{
	if (!SkeletalMesh || !Self) return;
	const FTransform skelMeshTransformW = SkeletalMesh->GetComponentTransform();
	const FName handSocketName = right ? RightHandSocketName : LeftHandSocketName;
	if (handSocketName.IsNone() || !SkeletalMesh->DoesSocketExist(handSocketName)) return;
	const FTransform handTransformW = SkeletalMesh->GetSocketTransform(handSocketName);
	const UWorld* w = GetWorld();
	TMap<FName, FVector>& handEffectorsPositions = right ? RightHandEffectorPositions : LeftHandEffectorPositions;
	const TMap<FName, FVector>& handEffectorPositionsHandSpace = right ? m_RightHandEffectorPositionsInHandSpace : m_LeftHandEffectorPositionsInHandSpace;
	const FTransform handRelToMesh = handTransformW.GetRelativeTransform(skelMeshTransformW);
	for (const auto& kv : handEffectorPositionsHandSpace)
	{
		handEffectorsPositions[kv.Key] = handRelToMesh.TransformPosition(kv.Value);
		if (DebugHandTracesCollisions && w)
		{
			DrawDebugSphere(w, handTransformW.TransformPosition(kv.Value), DebugHandTracesCollisionsSphereRadius, 8, FColor::Red);
		}
	}
}

void UVRCharacterAnimInstance::DrawDebugHandSockets()
{
	if (!DebugHandGrabSockets || !SkeletalMesh) return;
	UWorld* w = GetWorld();
	if (!w) return;
	//Right hand
	const FVector rightHand = SkeletalMesh->GetSocketLocation(RightHandGrabSocketName);
	DrawDebugSphere(w, rightHand, 2.f, 6, FColor::Green);
	//Left hand
	const FVector leftHand = SkeletalMesh->GetSocketLocation(LeftHandGrabSocketName);
	DrawDebugSphere(w, leftHand, 2.f, 6, FColor::Green);
}
