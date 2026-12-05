#include "VSHeroCharacter.h"

#include "VSPartyFollower.h"
#include "VSSpriteComponent.h"
#include "VSSpriteLibrary.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/CapsuleComponent.h"
#include "Components/DecalComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Misc/CommandLine.h"
#include "Misc/PackageName.h"

AVSHeroCharacter::AVSHeroCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Capsule : 56 cm de large, 1,60 m de haut — cohérente avec le sprite (40 px x 4 cm).
	GetCapsuleComponent()->InitCapsuleSize(26.f, 80.f);
	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Pawn"));

	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* Move = GetCharacterMovement();
	Move->bOrientRotationToMovement = false;
	Move->MaxWalkSpeed = 340.f;
	Move->MaxAcceleration = 2200.f;
	Move->BrakingDecelerationWalking = 2600.f;
	Move->GroundFriction = 10.f;
	Move->MaxStepHeight = 30.f;
	Move->SetWalkableFloorAngle(46.f);

	// Pas de mannequin : le maillage squelettique reste vide et invisible.
	GetMesh()->SetVisibility(false);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	const float HalfHeight = GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();

	Sprite = CreateDefaultSubobject<UVSSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(GetCapsuleComponent());
	Sprite->SetRelativeLocation(FVector(0.f, 0.f, -HalfHeight));
	VSSpriteLibrary::ConfigureHero(Sprite);
	// Profondeur personnalisée : le fantôme d'un compagnon (M_VSSpriteXRay) ne traverse pas le héros.
	Sprite->SetRenderCustomDepth(true);

	ShadowProxy = CreateDefaultSubobject<UVSSpriteComponent>(TEXT("ShadowProxy"));
	ShadowProxy->SetupAttachment(GetCapsuleComponent());
	ShadowProxy->SetRelativeLocation(FVector(0.f, 0.f, -HalfHeight));

	OcclusionGhost = CreateDefaultSubobject<UVSSpriteComponent>(TEXT("OcclusionGhost"));
	OcclusionGhost->SetupAttachment(GetCapsuleComponent());
	OcclusionGhost->SetRelativeLocation(FVector(0.f, 0.f, -HalfHeight));

	BlobShadow = CreateDefaultSubobject<UDecalComponent>(TEXT("BlobShadow"));
	BlobShadow->SetupAttachment(GetCapsuleComponent());
	VSSpriteLibrary::ConfigureBlobShadow(BlobShadow, 30.f);
	BlobShadow->SetRelativeLocation(FVector(0.f, 0.f, -HalfHeight + 10.f));
}

void AVSHeroCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	VSSpriteLibrary::ConfigureShadowProxy(ShadowProxy, Sprite);
	VSSpriteLibrary::SetShadowProxyEnabled(Sprite, ShadowProxy, bUseShadowProxy);
	VSSpriteLibrary::ConfigureOcclusionGhost(OcclusionGhost, Sprite);
	OcclusionGhost->SetVisibility(bShowOcclusionGhost);
	VSSpriteLibrary::ApplyBlobShadowMaterial(BlobShadow);
}

void AVSHeroCharacter::SetOcclusionGhostEnabled(bool bEnabled)
{
	bShowOcclusionGhost = bEnabled;
	if (OcclusionGhost)
	{
		OcclusionGhost->SetVisibility(bEnabled);
	}
}

void AVSHeroCharacter::BeginPlay()
{
	// Planche d'essai locale (-VSHeroSheet=...) : à appliquer avant le BeginPlay des composants.
	if (VSSpriteLibrary::ApplyHeroSheetOverride(Sprite))
	{
		VSSpriteLibrary::ConfigureShadowProxy(ShadowProxy, Sprite);
	}
	else if (!FPackageName::DoesPackageExist(Sprite->SpriteSheet.ToSoftObjectPath().GetLongPackageName()))
	{
		UE_LOG(LogTemp, Warning, TEXT("[ValSerra] planche d'Aren absente (%s) : ressource locale, à importer avec Scripts/Unreal/vs_import_local_sprites.py"),
			*Sprite->SpriteSheet.ToString());
	}
	VSSpriteLibrary::ConfigureOcclusionGhost(OcclusionGhost, Sprite);
	if (FParse::Param(FCommandLine::Get(), TEXT("VSNoOcclusionGhost")))
	{
		bShowOcclusionGhost = false;
	}
	OcclusionGhost->SetVisibility(bShowOcclusionGhost);
	Super::BeginPlay();
	VSSpriteLibrary::ApplyBlobShadowMaterial(BlobShadow);
	SetShadowProxyEnabled(bUseShadowProxy);
	AVSPartyFollower::SpawnParty(this); // le groupe marche derrière le héros
}

void AVSHeroCharacter::SetShadowProxyEnabled(bool bEnabled)
{
	bUseShadowProxy = bEnabled;
	VSSpriteLibrary::SetShadowProxyEnabled(Sprite, ShadowProxy, bEnabled);
}

void AVSHeroCharacter::SetMoveInput(FVector2D ScreenInput)
{
	MoveInput = ScreenInput.GetClampedToMaxSize(1.f);
}

float AVSHeroCharacter::GetViewYaw() const
{
	if (const APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (PC->PlayerCameraManager)
		{
			return PC->PlayerCameraManager->GetCameraRotation().Yaw;
		}
	}
	return 0.f;
}

void AVSHeroCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!MoveInput.IsNearlyZero())
	{
		// Déplacement relatif à la caméra : haut de l'écran = s'éloigner de l'objectif.
		const FRotator YawRot(0.f, GetViewYaw(), 0.f);
		const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
		AddMovementInput(Forward, MoveInput.Y);
		AddMovementInput(Right, MoveInput.X);
	}

	Facing = VSLogic::ComputeFacing(MoveInput.X, MoveInput.Y, Facing);
	UpdateAnimation();
}

void AVSHeroCharacter::UpdateAnimation()
{
	const bool bMoving = GetVelocity().Size2D() > WalkAnimThreshold;
	const FName Anim = VSSpriteLibrary::FacingAnim(bMoving ? TEXT("walk") : TEXT("idle"), static_cast<uint8>(Facing.Facing));
	Sprite->PlayAnimation(Anim);
	Sprite->SetFlipX(Facing.bFlipX);
}
