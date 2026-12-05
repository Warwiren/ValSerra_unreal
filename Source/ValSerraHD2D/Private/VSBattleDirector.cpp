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

	BattleCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("BattleCamera"));
	BattleCamera->SetupAttachment(Root);
	BattleCamera->SetUsingAbsoluteLocation(true);
	BattleCamera->SetUsingAbsoluteRotation(true);
	BattleCamera->bConstrainAspectRatio = false;
}

AVSBattleCombatant* AVSBattleDirector::GetHero() const
{
	return Party.Num() > 0 ? Party[0].Get() : Hero.Get();
}

FText AVSBattleDirector::GetActorName(int32 Actor) const
{
	if (Actor == FBattleLogic::EnemyActor)
	{
		return Enemy ? Enemy->DisplayName : FText::GetEmpty();
	}
	const AVSBattleCombatant* C = GetHeroAt(Actor);
	return C ? C->DisplayName : FText::GetEmpty();
}

void AVSBattleDirector::SpawnCompanions()
{
	// Ilya rejoint le combat si sa planche locale existe (même règle qu'en exploration ; -VSParty=1 : héros seul).
	int32 PartySize = 2;
	FParse::Value(FCommandLine::Get(), TEXT("VSParty="), PartySize);
	PartySize = FMath::Clamp(PartySize, 1, FBattleLogic::MaxHeroes);
	if (Party.Num() >= PartySize || !Hero)
	{
		return;
	}
	if (!FPackageName::DoesPackageExist(FSoftObjectPath(VSAssetPaths::CompanionSheet).GetLongPackageName()))
	{
		UE_LOG(LogValSerra, Log, TEXT("Combat : planche d'Ilya absente, Aren combat seul"));
		return;
	}
	FActorSpawnParameters P;
	P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector Location = Hero->GetHomeLocation() + CompanionOffset;
	if (AVSBattleCombatant* C = GetWorld()->SpawnActor<AVSCompanionCombatant>(AVSCompanionCombatant::StaticClass(), Location, FRotator::ZeroRotator, P))
	{
		Party.Add(C);
		UE_LOG(LogValSerra, Log, TEXT("Combat : %s rejoint le groupe"), *C->DisplayName.ToString());
	}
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
	Party.Reset();
	if (Hero)
	{
		Party.Add(Hero);
	}
	for (TActorIterator<AVSBattleCombatant> It(GetWorld()); It; ++It)
	{
		if (It->CombatRole == EVSCombatRole::Hero && *It != Hero && Party.Num() < FBattleLogic::MaxHeroes)
		{
			Party.Add(*It);
		}
	}
	SpawnCompanions();

	// Statistiques des combattants ; essai de la défaite (animation de K.O.) : -VSBattleHeroHP=1 pour tout le groupe.
	int32 ForcedHP = 0;
	FParse::Value(FCommandLine::Get(), TEXT("VSBattleHeroHP="), ForcedHP);
	TArray<FBattlerStats> Stats;
	for (const AVSBattleCombatant* C : Party)
	{
		Stats.Add(FBattlerStats{ForcedHP > 0 ? ForcedHP : C->MaxHP, C->Attack, C->Speed});
	}
	if (Stats.Num() == 0)
	{
		Stats.Add(FBattlerStats());
	}
	FBattlerStats EnemyStats = Enemy ? FBattlerStats{Enemy->MaxHP, Enemy->Attack, Enemy->Speed} : FBattlerStats{100, 18, 9};
	FParse::Value(FCommandLine::Get(), TEXT("VSBattleEnemyHP="), EnemyStats.MaxHP); // essai : -VSBattleEnemyHP=20, Ilya achève d'un tir
	Logic = FBattleLogic(FBattleTuning(), Stats.GetData(), Stats.Num(), EnemyStats);
	UE_LOG(LogValSerra, Log, TEXT("Combat : %d héros contre %s"), Party.Num(), Enemy ? *Enemy->DisplayName.ToString() : TEXT("?"));
	LastRealTime = GetWorld()->GetRealTimeSeconds();
	OnPhaseEntered(Logic.GetPhase());
	UpdateCamera(0.f);

	// Préchauffage, pendant l'ouverture : clignotement et recul imperceptibles de chaque combattant, et un effet
	// d'impact invisible sous le sol. Dans le village, la première fois qu'un sprite clignotait et reculait (le tir
	// d'Ilya), son quad s'affichait en carré noir le temps que le moteur prépare ses shaders (« Preparing Shaders ») ;
	// déclenchés dès l'ouverture, ils sont prêts au premier coup (vérifié au village le 5 décembre 2026).
	SpawnImpact(TEXT("burst"), GetActorLocation() - FVector(0.f, 0.f, 3000.f), FLinearColor::Black, 0.1f, 0.f);
	TArray<AVSBattleCombatant*> Everyone;
	for (AVSBattleCombatant* C : Party)
	{
		Everyone.Add(C);
	}
	Everyone.Add(Enemy);
	for (AVSBattleCombatant* C : Everyone)
	{
		if (C)
		{
			C->Flash(FLinearColor::White, 0.02f);
			C->AddKnockback(FVector(0.f, 1.f, 0.f));
		}
	}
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
		MenuIndex = 0; // le héros suivant commence sur « Attaquer »
	}
	else if ((Phase == EBattlePhase::Victory || Phase == EBattlePhase::Defeat) && VictoryClock > 1.2f && !bLeaving)
	{
		bLeaving = true;
		if (AVSPlayerController* PC = Cast<AVSPlayerController>(UGameplayStatics::GetPlayerController(this, 0)))
		{
			// Victoire : retour à la carte d'exploration d'origine ; défaite : le combat recommence, même retour.
			const FString Return = AVSPlayerController::GetReturnMap(this);
			const FString Options = Return.IsEmpty() ? FString() : TEXT("VSReturn=") + Return;
			if (Phase == EBattlePhase::Victory)
			{
				PC->TravelToMap(Return.IsEmpty() ? ExplorationMapName : FName(*Return), 0.6f);
			}
			else
			{
				PC->TravelToMap(FName(*UWorld::RemovePIEPrefix(GetWorld()->GetOutermost()->GetName())), 0.6f, Options);
			}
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

void AVSBattleDirector::ResetPartyPoses()
{
	// Pose de repos de chaque héros : K.O. tenu, garde tenue jusqu'à son prochain tour, sinon attente.
	for (int32 I = 0; I < Party.Num(); ++I)
	{
		if (AVSBattleCombatant* C = Party[I])
		{
			C->PlayAnim(Logic.IsHeroKO(I) ? TEXT("ko") : Logic.IsHeroDefending(I) ? TEXT("guard_side") : TEXT("idle_side"));
		}
	}
}

void AVSBattleDirector::OnPhaseEntered(EBattlePhase Phase)
{
	AVSBattleCombatant* Active = GetActiveHero();
	AVSBattleCombatant* Target = GetTargetHero();
	if (!Active || !Enemy)
	{
		return;
	}
	switch (Phase)
	{
	case EBattlePhase::Intro:
	case EBattlePhase::Command:
		ResetPartyPoses();
		Enemy->PlayAnim(TEXT("idle_side"));
		break;
	case EBattlePhase::HeroAdvance:
		// Au corps à corps, bond vers l'ennemi ; à distance, le tireur reste en place et vise.
		Active->PlayAnim(Active->bRanged ? TEXT("idle_side") : TEXT("dash_side"), true);
		break;
	case EBattlePhase::HeroStrike:
		Active->PlayAnim(TEXT("attack_side"), true);
		break;
	case EBattlePhase::HeroReturn:
		if (!Active->bRanged)
		{
			Active->PlayAnim(TEXT("dash_side"), true);
		}
		break;
	case EBattlePhase::EnemyAdvance:
		ResetPartyPoses();
		if (Target)
		{
			Target->PlayAnim(Logic.IsTargetDefending() ? TEXT("guard_side") : TEXT("idle_side"), true);
		}
		break;
	case EBattlePhase::EnemyStrike:
		Enemy->PlayAnim(TEXT("attack_side"), true);
		break;
	case EBattlePhase::EnemyReturn:
		Enemy->PlayAnim(TEXT("walk_side"), true);
		break;
	case EBattlePhase::Victory:
	{
		VictoryClock = 0.f;
		for (int32 I = 0; I < Party.Num(); ++I)
		{
			Party[I]->PlayAnim(Logic.IsHeroKO(I) ? TEXT("ko") : TEXT("victory"), !Logic.IsHeroKO(I));
		}
		Enemy->PlayAnim(TEXT("ko"), true);
		// Le héros du coup final dit la réplique, avec son portrait s'il existe (texture locale, hors dépôt public).
		const AVSBattleCombatant* F = GetFinisher() ? GetFinisher() : GetHero();
		VictorySpeaker = F->DisplayName;
		VictoryLine = F->VictoryLine;
		LoadedVictoryPortrait = nullptr;
		if (!F->VictoryPortrait.IsNull() && FPackageName::DoesPackageExist(F->VictoryPortrait.ToSoftObjectPath().GetLongPackageName()))
		{
			LoadedVictoryPortrait = F->VictoryPortrait.LoadSynchronous();
		}
		UE_LOG(LogValSerra, Log, TEXT("Victoire : coup final de %s, portrait %s"), *F->DisplayName.ToString(),
			LoadedVictoryPortrait ? *LoadedVictoryPortrait->GetName() : TEXT("absent"));
		break;
	}
	case EBattlePhase::Defeat:
		VictoryClock = 0.f;
		for (AVSBattleCombatant* C : Party)
		{
			C->PlayAnim(TEXT("ko"), true);
		}
		Enemy->PlayAnim(TEXT("victory"), true);
		break;
	}
}

void AVSBattleDirector::HandleEvents(uint32 Events)
{
	AVSBattleCombatant* Active = GetActiveHero();
	AVSBattleCombatant* Target = GetTargetHero();
	if (!Active || !Enemy)
	{
		return;
	}
	// Les effets sont avancés vers la caméra pour ne pas être coupés par le sprite.
	const FVector TowardCamera = -BattleCamera->GetForwardVector() * 40.f;

	if (Events & BE_EnemyHit)
	{
		const FVector Dir = (Active->GetHomeLocation() - Enemy->GetHomeLocation()).GetSafeNormal();
		const FVector P = Enemy->GetHitPoint() + TowardCamera;
		if (Active->bRanged)
		{
			// Tir d'Aether : éclair cyan au canon, impact cyan sur la cible, recul du tireur.
			const FVector Muzzle = Active->GetHitPoint() - Dir * 55.f + FVector(0.f, 0.f, 15.f) + TowardCamera;
			SpawnImpact(TEXT("burst"), Muzzle, FLinearColor(0.35f, 0.9f, 1.f), 0.8f, ImpactLightCandelas * 0.5f);
			SpawnImpact(TEXT("burst"), P, FLinearColor(0.45f, 0.95f, 1.f), 1.4f, ImpactLightCandelas * 0.8f);
			Active->AddKnockback(Dir * 260.f);
		}
		else
		{
			SpawnImpact(TEXT("slash"), P + FVector(0.f, 0.f, 10.f), FLinearColor(1.f, 0.93f, 0.75f), 2.2f, 0.f);
			SpawnImpact(TEXT("burst"), P, FLinearColor(1.f, 0.72f, 0.35f), 1.7f, ImpactLightCandelas);
		}
		Enemy->Flash(FLinearColor::White, 1.f);
		Enemy->AddKnockback(-Dir * (Active->bRanged ? 600.f : 900.f));
		if (!(Events & BE_EnemyKO))
		{
			Enemy->PlayAnim(TEXT("hurt_side"), true);
		}
		Popups.Add({Enemy->GetHitPoint() + FVector(0.f, 0.f, 60.f), Logic.GetLastDamage(), 0.f, false});
		StartHitStop(HitStopSeconds * ((Events & BE_EnemyKO) ? 2.5f : 1.f));
		AddShake((Events & BE_EnemyKO) ? 1.6f : (Active->bRanged ? 0.6f : 1.f));
	}
	if ((Events & BE_HeroHit) && Target)
	{
		const FVector Dir = (Target->GetHomeLocation() - Enemy->GetHomeLocation()).GetSafeNormal();
		const FVector P = Target->GetHitPoint() + TowardCamera;
		const bool bGuard = Logic.IsTargetDefending();
		SpawnImpact(TEXT("claw"), P, FLinearColor(0.75f, 1.f, 0.55f), 1.8f, ImpactLightCandelas * 0.6f);
		Target->Flash(bGuard ? FLinearColor(0.6f, 0.8f, 1.f) : FLinearColor(1.f, 0.35f, 0.3f), 0.85f);
		Target->AddKnockback(Dir * (bGuard ? 350.f : 700.f));
		if (Events & BE_HeroKO)
		{
			Target->PlayAnim(TEXT("ko"), true);
		}
		else
		{
			// En parade, le blocage déjà en place est tenu (pas de retour à la mise en garde).
			Target->PlayAnim(bGuard ? TEXT("guard_side") : TEXT("hurt_side"), !bGuard);
		}
		Popups.Add({Target->GetHitPoint() + FVector(0.f, 0.f, 60.f), Logic.GetLastDamage(), 0.f, true});
		StartHitStop(HitStopSeconds * 0.8f);
		AddShake(bGuard ? 0.4f : 0.8f);
	}
}

void AVSBattleDirector::UpdateCombatants()
{
	AVSBattleCombatant* Active = GetActiveHero();
	AVSBattleCombatant* Target = GetTargetHero();
	if (!Active || !Enemy)
	{
		return;
	}
	const FVector EnemyHome = Enemy->GetHomeLocation();
	const FBattleTuning& T = Logic.GetTuning();
	const float Alpha = Logic.GetPhaseAlpha();
	const EBattlePhase Phase = Logic.GetPhase();

	// Tous les héros à leur place ; seul le héros actif (au corps à corps) se déplace.
	for (AVSBattleCombatant* C : Party)
	{
		if (C != Active || Active->bRanged)
		{
			C->SetBattleLocation(C->GetHomeLocation());
		}
	}
	if (!Active->bRanged)
	{
		const FVector Home = Active->GetHomeLocation();
		const FVector StrikePos = EnemyHome + (Home - EnemyHome).GetSafeNormal() * StrikeDistance;
		FVector Pos = Home;
		if (Phase == EBattlePhase::HeroAdvance)
		{
			const float A = EaseInOutCubic(Alpha);
			Pos = FMath::Lerp(Home, StrikePos, A) + FVector(0.f, 0.f, FMath::Sin(A * PI) * AdvanceArcHeight);
		}
		else if (Phase == EBattlePhase::HeroStrike)
		{
			Pos = StrikePos;
		}
		else if (Phase == EBattlePhase::HeroReturn)
		{
			const float A = EaseInOutCubic(Alpha);
			Pos = FMath::Lerp(StrikePos, Home, A) + FVector(0.f, 0.f, FMath::Sin(A * PI) * AdvanceArcHeight * 1.5f);
			if (Alpha >= 0.98f)
			{
				Active->PlayAnim(TEXT("idle_side"));
			}
		}
		Active->SetBattleLocation(Pos);
	}
	else if (Phase == EBattlePhase::HeroReturn && Alpha >= 0.98f)
	{
		Active->PlayAnim(TEXT("idle_side"));
	}

	FVector EnemyPos = EnemyHome;
	const FVector TargetHome = Target ? Target->GetHomeLocation() : Active->GetHomeLocation();
	const FVector EnemyStrikePos = TargetHome - (TargetHome - EnemyHome).GetSafeNormal() * StrikeDistance;
	switch (Phase)
	{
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
			ResetPartyPoses();
		}
		break;
	default:
		break;
	}
	Enemy->SetBattleLocation(EnemyPos);

	if (Phase == EBattlePhase::Victory)
	{
		if (AVSBattleCombatant* F = GetFinisher())
		{
			// Petit saut au moment du cri : arc parabolique, retombée sur place.
			const float H = VictoryHopDuration > 0.f ? FMath::Clamp((VictoryClock - VictoryHopStart) / VictoryHopDuration, 0.f, 1.f) : 0.f;
			F->SetBattleLocation(F->GetHomeLocation() + FVector(0.f, 0.f, 4.f * H * (1.f - H) * VictoryHopHeight));
		}
		Enemy->SetDissolve(1.f - FMath::Clamp((VictoryClock - 0.7f) / 0.9f, 0.f, 1.f));
	}
}

void AVSBattleDirector::UpdateCamera(float RealDelta)
{
	FVector Focus = GetActorLocation() + FocusOffset;
	float FOV = CameraFieldOfView;

	const EBattlePhase Phase = Logic.GetPhase();
	const AVSBattleCombatant* Target = GetTargetHero();
	const AVSBattleCombatant* Finisher = GetFinisher();
	if (Target && Finisher && Enemy && HasActorBegunPlay())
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
			Focus = FMath::Lerp(Focus, Target->GetHitPoint(), StrikePushIn * 0.7f);
			FOV = CameraFieldOfView * 0.92f;
		}
		else if (Phase == EBattlePhase::Victory)
		{
			// Gros plan sur le héros du coup final, placé à droite ; la gauche reste au portrait.
			const float A = EaseInOutCubic(FMath::Clamp(VictoryClock / FMath::Max(VictoryCloseUpTime, 0.01f), 0.f, 1.f));
			const float CloseFOV = CameraFieldOfView * VictoryCloseUpFOVScale;
			const FVector Right = FRotationMatrix(FRotator(CameraPitch, CameraYaw, 0.f)).GetUnitAxis(EAxis::Y);
			const float HalfWidth = CameraDistance * FMath::Tan(FMath::DegreesToRadians(CloseFOV * 0.5f));
			const FVector HeroFocus = Finisher->GetHomeLocation() + FVector(0.f, 0.f, VictoryHeroFocusHeight)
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
