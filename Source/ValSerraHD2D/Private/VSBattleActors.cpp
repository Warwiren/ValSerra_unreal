#include "VSBattleActors.h"

#include "ValSerraHD2D.h"
#include "VSHeroCharacter.h"
#include "VSPlayerController.h"
#include "VSSpriteComponent.h"
#include "VSSpriteLibrary.h"
#include "Components/BoxComponent.h"
#include "Components/DecalComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/Texture2D.h"

// ---------------------------------------------------------------------------
// AVSBattleCombatant
// ---------------------------------------------------------------------------

AVSBattleCombatant::AVSBattleCombatant()
{
	PrimaryActorTick.bCanEverTick = true;
	BlobShadowRadius = 40.f;
}

void AVSBattleCombatant::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	// Avant tout BeginPlay : le directeur peut lire la position d'origine quel que soit l'ordre d'initialisation.
	HomeLocation = GetActorLocation();
	BattleLocation = HomeLocation;
}

void AVSBattleCombatant::BeginPlay()
{
	if (CombatRole == EVSCombatRole::Hero && bUseHeroBattleSheet)
	{
		VSSpriteLibrary::ApplyHeroBattleSheet(Sprite); // avant le BeginPlay du sprite
	}
	else if (CombatRole == EVSCombatRole::Enemy && VSSpriteLibrary::ApplyEnemySheetOverride(Sprite))
	{
		// Grand monstre d'essai : point d'impact et ombre de contact à sa taille.
		const float Height = Sprite->FramePixels.Y * Sprite->PixelSizeCm;
		HitHeight = Height * 0.3f;
		BlobShadowRadius = Height * 0.35f;
	}
	// La planche de combat change la taille des cases : la silhouette d'ombre suit.
	VSSpriteLibrary::ConfigureShadowProxy(ShadowProxy, Sprite);
	Super::BeginPlay();
	Sprite->SetFlipX(bFaceLeft);
}

FVector AVSBattleCombatant::GetHitPoint() const
{
	return GetActorLocation() + FVector(0.f, 0.f, HitHeight);
}

void AVSBattleCombatant::SetBattleLocation(const FVector& Location)
{
	BattleLocation = Location;
}

void AVSBattleCombatant::AddKnockback(const FVector& Impulse)
{
	KnockVelocity += Impulse;
	ShakeTime = 0.22f;
}

void AVSBattleCombatant::Flash(const FLinearColor& Color, float Strength)
{
	FlashColor = Color;
	FlashValue = FMath::Clamp(Strength, 0.f, 1.f);
}

void AVSBattleCombatant::PlayAnim(FName Name, bool bRestart)
{
	Sprite->PlayAnimation(Name, bRestart);
	Sprite->SetFlipX(bFaceLeft);
}

void AVSBattleCombatant::SetDissolve(float Opacity)
{
	Sprite->SetOpacity(Opacity);
	if (BlobShadow)
	{
		BlobShadow->SetVisibility(Opacity > 0.05f);
	}
}

void AVSBattleCombatant::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Ressort amorti : recul puis retour en place.
	const float Stiffness = 160.f;
	const float Damping = 16.f;
	const FVector Accel = -KnockOffset * Stiffness - KnockVelocity * Damping;
	KnockVelocity += Accel * DeltaSeconds;
	KnockOffset += KnockVelocity * DeltaSeconds;

	FVector Jitter = FVector::ZeroVector;
	if (ShakeTime > 0.f)
	{
		ShakeTime -= DeltaSeconds;
		// Tremblement « au pixel » : décalage de 1 pixel de sprite (4 cm) en alternance.
		const float Px = Sprite ? Sprite->PixelSizeCm : 4.f;
		Jitter.Y = (FMath::FloorToInt(ShakeTime * 60.f) % 2 == 0) ? Px : -Px;
	}

	SetActorLocation(BattleLocation + KnockOffset + Jitter);

	if (FlashValue > 0.f)
	{
		FlashValue = FMath::Max(0.f, FlashValue - DeltaSeconds * 5.f);
		Sprite->SetFlash(FlashValue, FlashColor);
	}
}

AVSHeroCombatant::AVSHeroCombatant()
{
	CombatRole = EVSCombatRole::Hero;
	DisplayName = NSLOCTEXT("ValSerra", "HeroName", "Aren");
	MaxHP = 100;
	Attack = 34;
	Speed = 10; // grande épée : lent
	bUseHeroBattleSheet = true;
	bFaceLeft = true;
	HitHeight = 80.f;
	VictoryPortrait = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(VSAssetPaths::HeroVictoryPortrait));
	// Réplique provisoire, à remplacer par le texte du créateur.
	VictoryLine = NSLOCTEXT("ValSerra", "VictoryLine", "Et voilà ! On peut reprendre la route.");
	VSSpriteLibrary::ConfigureHero(Sprite);
	Sprite->DefaultAnimation = TEXT("idle_side");
}

AVSCompanionCombatant::AVSCompanionCombatant()
{
	CombatRole = EVSCombatRole::Hero;
	DisplayName = NSLOCTEXT("ValSerra", "CompanionName", "Ilya");
	MaxHP = 90;
	Attack = 20;
	Speed = 12; // éclaireuse : agit avant Aren
	bRanged = true;
	bFaceLeft = true;
	HitHeight = 78.f;
	VictoryPortrait = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(VSAssetPaths::CompanionVictoryPortrait));
	// Réplique provisoire, à remplacer par le texte du créateur.
	VictoryLine = NSLOCTEXT("ValSerra", "CompanionVictoryLine", "Cible neutralisée. On repart ?");
	VSSpriteLibrary::ConfigureHero(Sprite); // même disposition que la planche d'Aren
	Sprite->DefaultAnimation = TEXT("idle_side");
}

void AVSCompanionCombatant::BeginPlay()
{
	// Avant le BeginPlay du sprite : planche de combat (lot 5), sinon planche d'exploration (attente pour toutes les poses).
	if (!VSSpriteLibrary::ApplyCompanionBattleSheet(Sprite))
	{
		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(VSAssetPaths::CompanionSheet));
	}
	Super::BeginPlay();
}

AVSRonceuxCombatant::AVSRonceuxCombatant()
{
	CombatRole = EVSCombatRole::Enemy;
	DisplayName = NSLOCTEXT("ValSerra", "RonceuxName", "Ronceux");
	MaxHP = 100;
	Attack = 18;
	Speed = 9;
	bFaceLeft = false;
	HitHeight = 95.f;
	BlobShadowRadius = 70.f;
	VSSpriteLibrary::ConfigureRonceux(Sprite);
}

// ---------------------------------------------------------------------------
// AVSEncounterActor
// ---------------------------------------------------------------------------

AVSEncounterActor::AVSEncounterActor()
{
	PrimaryActorTick.bCanEverTick = true;
	BlobShadowRadius = 70.f;
	VSSpriteLibrary::ConfigureRonceux(Sprite);

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Root);
	Trigger->SetBoxExtent(FVector(90.f, 110.f, 90.f));
	Trigger->SetRelativeLocation(FVector(0.f, 0.f, 90.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);
}

void AVSEncounterActor::BeginPlay()
{
	Super::BeginPlay();
	Origin = GetActorLocation();
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AVSEncounterActor::OnTriggerOverlap);
}

void AVSEncounterActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bTriggered || PatrolPeriod <= 0.f)
	{
		return;
	}
	Clock += DeltaSeconds;
	const float Phase = FMath::Sin(Clock * 2.f * PI / PatrolPeriod);
	const float Velocity = FMath::Cos(Clock * 2.f * PI / PatrolPeriod);
	SetActorLocation(Origin + FVector(0.f, Phase * PatrolAmplitude, 0.f));
	Sprite->SetFlipX(Velocity < 0.f);
	Sprite->PlayAnimation(FMath::Abs(Velocity) > 0.3f ? TEXT("walk_side") : TEXT("idle_side"));
}

void AVSEncounterActor::OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bTriggered)
	{
		return;
	}
	AVSHeroCharacter* Hero = Cast<AVSHeroCharacter>(OtherActor);
	if (!Hero)
	{
		return;
	}
	if (AVSPlayerController* PC = Cast<AVSPlayerController>(Hero->GetController()))
	{
		bTriggered = true;
		Sprite->PlayAnimation(TEXT("attack_side"), true);
		PC->TravelToBattle(BattleMapName, 0.6f);
	}
}

// ---------------------------------------------------------------------------
// AVSImpactEffect
// ---------------------------------------------------------------------------

AVSImpactEffect::AVSImpactEffect()
{
	PrimaryActorTick.bCanEverTick = true;
	InitialLifeSpan = 3.f;

	Sprite = CreateDefaultSubobject<UVSSpriteComponent>(TEXT("Sprite"));
	SetRootComponent(Sprite);
	VSSpriteLibrary::ConfigureFX(Sprite);

	FlashLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("FlashLight"));
	FlashLight->SetupAttachment(Sprite);
	FlashLight->SetIntensityUnits(ELightUnits::Candelas);
	FlashLight->SetIntensity(0.f);
	FlashLight->SetAttenuationRadius(650.f);
	FlashLight->SetCastShadows(false);
	FlashLight->SetRelativeLocation(FVector(60.f, 0.f, 0.f));
}

void AVSImpactEffect::Init(FName Anim, const FLinearColor& Color, float Scale, float LightIntensity)
{
	Sprite->PixelSizeCm = 4.f * FMath::Max(Scale, 0.1f);
	Sprite->RebuildQuad();
	Sprite->SetTint(Color);
	Sprite->PlayAnimation(Anim, true);
	PeakIntensity = LightIntensity;
	FlashLight->SetLightColor(Color);
	FlashLight->SetIntensity(LightIntensity);
	Age = 0.f;
}

void AVSImpactEffect::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Age += DeltaSeconds;
	const float A = FMath::Clamp(1.f - Age / LightDuration, 0.f, 1.f);
	FlashLight->SetIntensity(PeakIntensity * A * A);
	if (Sprite->IsAnimationFinished())
	{
		Destroy();
	}
}
