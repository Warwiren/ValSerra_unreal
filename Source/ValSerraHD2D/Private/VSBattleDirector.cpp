#include "VSBattleDirector.h"

#include "ValSerraHD2D.h"
#include "VSBattleActors.h"
#include "VSLook.h"
#include "VSPlayerController.h"
#include "VSSpriteComponent.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Engine/Texture2D.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/PackageName.h"

using namespace VSLogic;

AVSBattleDirector::AVSBattleDirector()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	VictorySpeaker = NSLOCTEXT("ValSerra", "VictorySpeaker", "Aren");
	// Réplique provisoire, à remplacer par le texte du créateur.
	VictoryLine = NSLOCTEXT("ValSerra", "VictoryLine", "Et voilà ! On peut reprendre la route.");

	BattleCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("BattleCamera"));
	BattleCamera->SetupAttachment(Root);
	BattleCamera->SetUsingAbsoluteLocation(true);
	BattleCamera->SetUsingAbsoluteRotation(true);
	BattleCamera->bConstrainAspectRatio = false;
}

AVSBattleCombatant* AVSBattleDirector::GetHero() const
{
	return Hero.Get();
}

AVSBattleCombatant* AVSBattleDirector::GetEnemy() const
{
	return Enemy.Get();
}

TArray<FText> AVSBattleDirector::GetCommandLabels()
{
	return {
		NSLOCTEXT("ValSerra", "CmdAttack", "Attaquer"),
		NSLOCTEXT("ValSerra", "CmdDefend", "Se défendre")
	};
}

void AVSBattleDirector::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	UpdateCamera(0.f); // aperçu du cadrage dans l'éditeur
}

void AVSBattleDirector::BeginPlay()
{
	{
		// Même étalonnage que l'exploration (VSLook.h), et mêmes options d'essai.
		FVSLook Look;
		FVSLightOverrides Light;
		const FString Spec = VSLook::CommandLineSpec();
		if (!Spec.IsEmpty())
		{
			VSLook::Parse(Spec, Look, Light);
			VSLook::ApplyLights(GetWorld(), Light);
		}
		VSLook::ApplyPostProcess(Look, BattleCamera->PostProcessSettings);
	}
	Super::BeginPlay();

	for (TActorIterator<AVSBattleCombatant> It(GetWorld()); It; ++It)
	{
		if (!Hero && It->CombatRole == EVSCombatRole::Hero) Hero = *It;
		if (!Enemy && It->CombatRole == EVSCombatRole::Enemy) Enemy = *It;
	}
	if (!Hero || !Enemy)
	{
		UE_LOG(LogValSerra, Error, TEXT("AVSBattleDirector : héros ou ennemi introuvable dans le niveau."));
	}

	// Essai de la défaite (animation de K.O.) : -VSBattleHeroHP=1.
	int32 HeroHP = Hero ? Hero->MaxHP : 100;
	FParse::Value(FCommandLine::Get(), TEXT("VSBattleHeroHP="), HeroHP);
	Logic = FBattleLogic(FBattleTuning(), FMath::Max(1, HeroHP), Enemy ? Enemy->MaxHP : 100);

	// Portrait de victoire : texture locale (hors dépôt public) ; sans elle, la victoire garde le seul gros plan.
	if (VictoryPortrait.IsNull())
	{
		VictoryPortrait = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(VSAssetPaths::HeroVictoryPortrait));
	}
	const FString PortraitPackage = VictoryPortrait.ToSoftObjectPath().GetLongPackageName();
	if (FPackageName::DoesPackageExist(PortraitPackage))
	{
		LoadedVictoryPortrait = VictoryPortrait.LoadSynchronous();
	}
	UE_LOG(LogValSerra, Log, TEXT("Portrait de victoire : %s"), LoadedVictoryPortrait ? *LoadedVictoryPortrait->GetName() : TEXT("absent"));
	LastRealTime = GetWorld()->GetRealTimeSeconds();
	OnPhaseEntered(Logic.GetPhase());
	UpdateCamera(0.f);
}

void AVSBattleDirector::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
	Super::EndPlay(EndPlayReason);
}

void AVSBattleDirector::Confirm()
{
	const EBattlePhase Phase = Logic.GetPhase();
	if (Phase == EBattlePhase::Command)
	{
		Logic.IssueCommand(MenuIndex == 0 ? ECommand::Attack : ECommand::Defend);
	}
	else if ((Phase == EBattlePhase::Victory || Phase == EBattlePhase::Defeat) && VictoryClock > 1.2f && !bLeaving)
	{
		bLeaving = true;
		if (AVSPlayerController* PC = Cast<AVSPlayerController>(UGameplayStatics::GetPlayerController(this, 0)))
		{
			const FName Target = Phase == EBattlePhase::Victory ? ExplorationMapName : FName(*UGameplayStatics::GetCurrentLevelName(this));
			PC->TravelToMap(Target, 0.6f);
		}
	}
}

void AVSBattleDirector::Cancel()
{
	MenuIndex = 0;
}

void AVSBattleDirector::MoveCursor(int32 Delta)
{
	if (Logic.GetPhase() != EBattlePhase::Command)
	{
		return;
	}
	const int32 Count = GetCommandLabels().Num();
	MenuIndex = (MenuIndex + Delta + Count) % Count;
}

void AVSBattleDirector::SetDOFEnabled(bool bEnabled)
{
	bDOF = bEnabled;
}

FText AVSBattleDirector::GetBannerText() const
{
	switch (Logic.GetPhase())
	{
	case EBattlePhase::Intro: return NSLOCTEXT("ValSerra", "BannerIntro", "Un Ronceux surgit des broussailles !");
	case EBattlePhase::Victory: return NSLOCTEXT("ValSerra", "BannerWin", "Victoire");
	case EBattlePhase::Defeat: return NSLOCTEXT("ValSerra", "BannerLose", "Défaite…");
	default: return FText::GetEmpty();
	}
}

float AVSBattleDirector::GetVictoryPortraitAlpha() const
{
	if (!LoadedVictoryPortrait || Logic.GetPhase() != EBattlePhase::Victory)
	{
		return 0.f;
	}
	return FMath::Clamp((VictoryClock - VictoryPortraitDelay) / 0.25f, 0.f, 1.f);
}

float AVSBattleDirector::GetVictoryPortraitTime() const
{
	return GetVictoryPortraitAlpha() > 0.f ? VictoryClock - VictoryPortraitDelay : 0.f;
}

FText AVSBattleDirector::GetHintText() const
{
	switch (Logic.GetPhase())
	{
	case EBattlePhase::Command: return NSLOCTEXT("ValSerra", "HintCmd", "Haut/Bas : choisir   Espace/Entrée : valider");
	case EBattlePhase::Victory: return NSLOCTEXT("ValSerra", "HintWin", "Entrée : retour à l'exploration");
	case EBattlePhase::Defeat: return NSLOCTEXT("ValSerra", "HintLose", "Entrée : recommencer");
	default: return FText::GetEmpty();
	}
}

void AVSBattleDirector::OnPhaseEntered(EBattlePhase Phase)
{
	if (!Hero || !Enemy)
	{
		return;
	}
	switch (Phase)
	{
	case EBattlePhase::Intro:
	case EBattlePhase::Command:
		Hero->PlayAnim(TEXT("idle_side"));
		Enemy->PlayAnim(TEXT("idle_side"));
		break;
	case EBattlePhase::HeroAdvance:
		Hero->PlayAnim(TEXT("dash_side"), true);
		break;
	case EBattlePhase::HeroStrike:
		Hero->PlayAnim(TEXT("attack_side"), true);
		break;
	case EBattlePhase::HeroReturn:
		Hero->PlayAnim(TEXT("dash_side"), true);
		break;
	case EBattlePhase::EnemyAdvance:
		Hero->PlayAnim(Logic.IsHeroDefending() ? TEXT("guard_side") : TEXT("idle_side"), true);
		break;
	case EBattlePhase::EnemyStrike:
		Enemy->PlayAnim(TEXT("attack_side"), true);
		break;
	case EBattlePhase::EnemyReturn:
		Enemy->PlayAnim(TEXT("walk_side"), true);
		break;
	case EBattlePhase::Victory:
		VictoryClock = 0.f;
		Hero->PlayAnim(TEXT("victory"), true);
		Enemy->PlayAnim(TEXT("ko"), true);
		break;
	case EBattlePhase::Defeat:
		VictoryClock = 0.f;
		Hero->PlayAnim(TEXT("ko"), true);
		Enemy->PlayAnim(TEXT("victory"), true);
		break;
	}
}

void AVSBattleDirector::HandleEvents(uint32 Events)
{
	if (!Hero || !Enemy)
	{
		return;
	}
	const FVector Dir = (Hero->GetHomeLocation() - Enemy->GetHomeLocation()).GetSafeNormal();
	// Les effets sont avancés vers la caméra pour ne pas être coupés par le sprite.
	const FVector TowardCamera = -BattleCamera->GetForwardVector() * 40.f;

	if (Events & BE_EnemyHit)
	{
		const FVector P = Enemy->GetHitPoint() + TowardCamera;
		SpawnImpact(TEXT("slash"), P + FVector(0.f, 0.f, 10.f), FLinearColor(1.f, 0.93f, 0.75f), 2.2f, 0.f);
		SpawnImpact(TEXT("burst"), P, FLinearColor(1.f, 0.72f, 0.35f), 1.7f, ImpactLightCandelas);
		Enemy->Flash(FLinearColor::White, 1.f);
		Enemy->AddKnockback(-Dir * 900.f);
		if (!(Events & BE_EnemyKO))
		{
			Enemy->PlayAnim(TEXT("hurt_side"), true);
		}
		Popups.Add({Enemy->GetHitPoint() + FVector(0.f, 0.f, 60.f), Logic.GetLastDamage(), 0.f, false});
		StartHitStop(HitStopSeconds * ((Events & BE_EnemyKO) ? 2.5f : 1.f));
		AddShake((Events & BE_EnemyKO) ? 1.6f : 1.f);
	}
	if (Events & BE_HeroHit)
	{
		const FVector P = Hero->GetHitPoint() + TowardCamera;
		const bool bGuard = Logic.IsHeroDefending();
		SpawnImpact(TEXT("claw"), P, FLinearColor(0.75f, 1.f, 0.55f), 1.8f, ImpactLightCandelas * 0.6f);
		Hero->Flash(bGuard ? FLinearColor(0.6f, 0.8f, 1.f) : FLinearColor(1.f, 0.35f, 0.3f), 0.85f);
		Hero->AddKnockback(Dir * (bGuard ? 350.f : 700.f));
		// En parade, le blocage déjà en place est tenu (pas de retour à la mise en garde).
		Hero->PlayAnim(bGuard ? TEXT("guard_side") : TEXT("hurt_side"), !bGuard);
		Popups.Add({Hero->GetHitPoint() + FVector(0.f, 0.f, 60.f), Logic.GetLastDamage(), 0.f, true});
		StartHitStop(HitStopSeconds * 0.8f);
		AddShake(bGuard ? 0.4f : 0.8f);
	}
}

void AVSBattleDirector::UpdateCombatants()
{
	if (!Hero || !Enemy)
	{
		return;
	}
	const FVector HeroHome = Hero->GetHomeLocation();
	const FVector EnemyHome = Enemy->GetHomeLocation();
	const FVector Dir = (HeroHome - EnemyHome).GetSafeNormal();
	const FVector HeroStrikePos = EnemyHome + Dir * StrikeDistance;
	const FVector EnemyStrikePos = HeroHome - Dir * StrikeDistance;
	const FBattleTuning& T = Logic.GetTuning();
	const float Alpha = Logic.GetPhaseAlpha();

	FVector HeroPos = HeroHome;
	FVector EnemyPos = EnemyHome;

	switch (Logic.GetPhase())
	{
	case EBattlePhase::HeroAdvance:
	{
		const float A = EaseInOutCubic(Alpha);
		HeroPos = FMath::Lerp(HeroHome, HeroStrikePos, A) + FVector(0.f, 0.f, FMath::Sin(A * PI) * AdvanceArcHeight);
		break;
	}
	case EBattlePhase::HeroStrike:
		HeroPos = HeroStrikePos;
		break;
	case EBattlePhase::HeroReturn:
	{
		const float A = EaseInOutCubic(Alpha);
		HeroPos = FMath::Lerp(HeroStrikePos, HeroHome, A) + FVector(0.f, 0.f, FMath::Sin(A * PI) * AdvanceArcHeight * 1.5f);
		if (Alpha >= 0.98f)
		{
			Hero->PlayAnim(TEXT("idle_side"));
		}
		break;
	}
	case EBattlePhase::EnemyAdvance:
	{
		const float A = EaseInOutCubic(FMath::Clamp((Logic.GetPhaseTime() - T.EnemyDelay) / FMath::Max(T.AdvanceTime, 0.01f), 0.f, 1.f));
		if (A > 0.f)
		{
			Enemy->PlayAnim(TEXT("dash_side"));
		}
		EnemyPos = FMath::Lerp(EnemyHome, EnemyStrikePos, A) + FVector(0.f, 0.f, FMath::Sin(A * PI) * AdvanceArcHeight * 0.6f);
		break;
	}
	case EBattlePhase::EnemyStrike:
		EnemyPos = EnemyStrikePos;
		break;
	case EBattlePhase::EnemyReturn:
		EnemyPos = FMath::Lerp(EnemyStrikePos, EnemyHome, EaseInOutCubic(Alpha));
		if (Alpha >= 0.98f)
		{
			Enemy->PlayAnim(TEXT("idle_side"));
			Hero->PlayAnim(TEXT("idle_side"));
		}
		break;
	default:
		break;
	}

	if (Logic.GetPhase() == EBattlePhase::Victory && VictoryHopDuration > 0.f)
	{
		// Petit saut au moment du cri : arc parabolique, retombée sur place.
		const float H = FMath::Clamp((VictoryClock - VictoryHopStart) / VictoryHopDuration, 0.f, 1.f);
		HeroPos.Z += 4.f * H * (1.f - H) * VictoryHopHeight;
	}

	Hero->SetBattleLocation(HeroPos);
	Enemy->SetBattleLocation(EnemyPos);

	if (Logic.GetPhase() == EBattlePhase::Victory)
	{
		Enemy->SetDissolve(1.f - FMath::Clamp((VictoryClock - 0.7f) / 0.9f, 0.f, 1.f));
	}
}

void AVSBattleDirector::UpdateCamera(float RealDelta)
{
	FVector Focus = GetActorLocation() + FocusOffset;
	float FOV = CameraFieldOfView;

	const EBattlePhase Phase = Logic.GetPhase();
	if (Hero && Enemy && HasActorBegunPlay())
	{
		if (Phase == EBattlePhase::Intro)
		{
			// Ouverture : léger travelling avant.
			const float A = EaseInOutCubic(Logic.GetPhaseAlpha());
			FOV = FMath::Lerp(CameraFieldOfView * 1.25f, CameraFieldOfView, A);
		}
		else if (Phase == EBattlePhase::HeroStrike || Phase == EBattlePhase::HeroAdvance)
		{
			const float A = Phase == EBattlePhase::HeroStrike ? 1.f : EaseInOutCubic(Logic.GetPhaseAlpha());
			Focus = FMath::Lerp(Focus, Enemy->GetHitPoint(), StrikePushIn * A);
			FOV = FMath::Lerp(CameraFieldOfView, CameraFieldOfView * 0.86f, A);
		}
		else if (Phase == EBattlePhase::EnemyStrike)
		{
			Focus = FMath::Lerp(Focus, Hero->GetHitPoint(), StrikePushIn * 0.7f);
			FOV = CameraFieldOfView * 0.92f;
		}
		else if (Phase == EBattlePhase::Victory)
		{
			// Gros plan : la caméra se rapproche du héros et le place à droite, la gauche reste au portrait.
			const float A = EaseInOutCubic(FMath::Clamp(VictoryClock / FMath::Max(VictoryCloseUpTime, 0.01f), 0.f, 1.f));
			const float CloseFOV = CameraFieldOfView * VictoryCloseUpFOVScale;
			const FVector Right = FRotationMatrix(FRotator(CameraPitch, CameraYaw, 0.f)).GetUnitAxis(EAxis::Y);
			const float HalfWidth = CameraDistance * FMath::Tan(FMath::DegreesToRadians(CloseFOV * 0.5f));
			const FVector HeroFocus = Hero->GetHomeLocation() + FVector(0.f, 0.f, VictoryHeroFocusHeight)
				- Right * (VictoryHeroScreenX - 0.5f) * 2.f * HalfWidth;
			Focus = FMath::Lerp(Focus, HeroFocus, A);
			FOV = FMath::Lerp(CameraFieldOfView, CloseFOV, A);
		}
	}

	const FRotator Rot(CameraPitch, CameraYaw, 0.f);
	FVector Location = Focus - Rot.Vector() * CameraDistance;

	if (ShakeStrength > 0.f)
	{
		const float Amp = ShakeAmplitude * ShakeStrength;
		const FVector Right = FRotationMatrix(Rot).GetUnitAxis(EAxis::Y);
		const FVector Up = FRotationMatrix(Rot).GetUnitAxis(EAxis::Z);
		Location += Right * FMath::FRandRange(-Amp, Amp) + Up * FMath::FRandRange(-Amp, Amp) * 0.6f;
		ShakeStrength = FMath::Max(0.f, ShakeStrength - RealDelta * 4.5f);
	}

	BattleCamera->SetWorldLocationAndRotation(Location, Rot);
	BattleCamera->SetFieldOfView(FOV);

	FPostProcessSettings& PP = BattleCamera->PostProcessSettings;
	PP.bOverride_DepthOfFieldFocalDistance = true;
	PP.bOverride_DepthOfFieldFstop = true;
	PP.bOverride_DepthOfFieldSensorWidth = true;
	PP.DepthOfFieldFocalDistance = bDOF ? FVector::Dist(Location, Focus) : 0.f;
	PP.DepthOfFieldFstop = DepthOfFieldFstop;
	PP.DepthOfFieldSensorWidth = DepthOfFieldSensorWidth;
}

void AVSBattleDirector::SpawnImpact(FName Anim, const FVector& Location, const FLinearColor& Color, float Scale, float Intensity)
{
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	if (AVSImpactEffect* FX = GetWorld()->SpawnActor<AVSImpactEffect>(Location, FRotator::ZeroRotator, Params))
	{
		FX->Init(Anim, Color, Scale, Intensity);
	}
}

void AVSBattleDirector::StartHitStop(float Seconds)
{
	UGameplayStatics::SetGlobalTimeDilation(this, HitStopDilation);
	HitStopEndRealTime = GetWorld()->GetRealTimeSeconds() + Seconds;
}

void AVSBattleDirector::AddShake(float Strength)
{
	ShakeStrength = FMath::Max(ShakeStrength, Strength);
}

void AVSBattleDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const float Now = GetWorld()->GetRealTimeSeconds();
	const float RealDelta = FMath::Clamp(Now - LastRealTime, 0.f, 0.1f);
	LastRealTime = Now;

	if (HitStopEndRealTime > 0.f && Now >= HitStopEndRealTime)
	{
		HitStopEndRealTime = -1.f;
		UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
	}

	// Pendant le hit-stop, DeltaSeconds est quasi nul : l'automate se fige naturellement.
	const uint32 Events = Logic.Tick(DeltaSeconds);
	if (Events & BE_PhaseChanged)
	{
		OnPhaseEntered(Logic.GetPhase());
	}
	HandleEvents(Events);

	if (Logic.GetPhase() == EBattlePhase::Victory || Logic.GetPhase() == EBattlePhase::Defeat)
	{
		VictoryClock += DeltaSeconds;
	}

	UpdateCombatants();
	UpdateCamera(RealDelta);

	for (int32 i = Popups.Num() - 1; i >= 0; --i)
	{
		Popups[i].Age += RealDelta;
		if (Popups[i].Age > 1.4f)
		{
			Popups.RemoveAt(i);
		}
	}
}
