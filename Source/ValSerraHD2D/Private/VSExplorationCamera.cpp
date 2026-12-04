#include "VSExplorationCamera.h"

#include "VSAmbientMotes.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"

AVSExplorationCamera::AVSExplorationCamera()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	FocusBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("FocusBounds"));
	FocusBounds->SetupAttachment(Root);
	FocusBounds->SetBoxExtent(FVector(500.f, 700.f, 50.f));
	FocusBounds->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	FocusBounds->SetHiddenInGame(true);
	FocusBounds->ShapeColor = FColor(255, 190, 60);
	FocusBounds->SetUsingAbsoluteRotation(true);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Root);
	Camera->SetUsingAbsoluteLocation(true);
	Camera->SetUsingAbsoluteRotation(true);
	Camera->bConstrainAspectRatio = false;
}

void AVSExplorationCamera::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	Focus = GetActorLocation();
	SetLook(Look);
	ApplyFraming();
}

void AVSExplorationCamera::BeginPlay()
{
	Super::BeginPlay();
	const FString Spec = VSLook::CommandLineSpec();
	if (!Spec.IsEmpty())
	{
		FVSLightOverrides Light;
		VSLook::Parse(Spec, Look, Light);
		VSLook::ApplyLights(GetWorld(), Light);
		UE_LOG(LogTemp, Log, TEXT("[ValSerra] étalonnage d'essai : %s"), *Spec);
	}
	SetLook(Look);
	Focus = ClampFocus(GetActorLocation());
	ApplyFraming();
	AVSAmbientMotes::SpawnFor(GetWorld());
}

void AVSExplorationCamera::SetLook(const FVSLook& NewLook)
{
	Look = NewLook;
	if (Camera)
	{
		VSLook::ApplyPostProcess(Look, Camera->PostProcessSettings);
		ApplyFraming();
	}
}

void AVSExplorationCamera::SetFollowTarget(AActor* Target)
{
	FollowTarget = Target;
	SnapToTarget();
}

void AVSExplorationCamera::SnapToTarget()
{
	if (FollowTarget)
	{
		Focus = ClampFocus(FollowTarget->GetActorLocation() + FVector(0.f, 0.f, FocusHeight));
	}
	ApplyFraming();
}

void AVSExplorationCamera::SetDOFEnabled(bool bEnabled)
{
	bEnableDepthOfField = bEnabled;
	ApplyFraming();
}

FVector AVSExplorationCamera::ClampFocus(const FVector& InFocus) const
{
	if (!bClampToBounds || !FocusBounds)
	{
		return InFocus;
	}
	const FVector C = FocusBounds->GetComponentLocation();
	const FVector E = FocusBounds->GetScaledBoxExtent();
	return FVector(
		FMath::Clamp(InFocus.X, C.X - E.X, C.X + E.X),
		FMath::Clamp(InFocus.Y, C.Y - E.Y, C.Y + E.Y),
		InFocus.Z);
}

void AVSExplorationCamera::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (FollowTarget)
	{
		const FVector Desired = FollowTarget->GetActorLocation() + FVector(0.f, 0.f, FocusHeight);
		const FRotator YawRot(0.f, Yaw, 0.f);
		const FVector Fwd = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);

		// Zone morte exprimée dans le repère de la caméra (droite / profondeur).
		const FVector Delta = Desired - Focus;
		const float DR = FVector::DotProduct(Delta, Right);
		const float DF = FVector::DotProduct(Delta, Fwd);
		const float ExR = FMath::Sign(DR) * FMath::Max(0.f, FMath::Abs(DR) - DeadZone.X);
		const float ExF = FMath::Sign(DF) * FMath::Max(0.f, FMath::Abs(DF) - DeadZone.Y);

		FVector Goal = Focus + Right * ExR + Fwd * ExF;
		Goal.Z = Desired.Z;
		Goal = ClampFocus(Goal);
		Focus = FollowSpeed > 0.f ? FMath::VInterpTo(Focus, Goal, DeltaSeconds, FollowSpeed) : Goal;
	}
	ApplyFraming();
}

void AVSExplorationCamera::ApplyFraming()
{
	if (!Camera)
	{
		return;
	}
	const FRotator Rot(Pitch, Yaw, 0.f);
	Camera->SetWorldLocationAndRotation(Focus - Rot.Vector() * Distance, Rot);
	Camera->SetFieldOfView(FieldOfView);

	FPostProcessSettings& PP = Camera->PostProcessSettings;
	PP.bOverride_DepthOfFieldFocalDistance = true;
	PP.bOverride_DepthOfFieldFstop = true;
	PP.bOverride_DepthOfFieldSensorWidth = true;
	PP.DepthOfFieldFocalDistance = bEnableDepthOfField ? Distance + DepthOfFieldFocusOffset : 0.f; // 0 = DOF désactivée
	PP.DepthOfFieldFstop = Look.DofFstop > 0.f ? Look.DofFstop : DepthOfFieldFstop;
	PP.DepthOfFieldSensorWidth = Look.DofSensorWidth > 0.f ? Look.DofSensorWidth : DepthOfFieldSensorWidth;
	Camera->PostProcessBlendWeight = 1.f;
}
