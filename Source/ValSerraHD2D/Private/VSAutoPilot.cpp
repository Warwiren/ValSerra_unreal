// Val'Serra HD-2D — pilote automatique de vérification en jeu réel.
//
// Activé par l'argument de ligne de commande -VSAutoPilot (Scripts/Windows/AutoPlay.bat).
// Il joue la démonstration sans intervention humaine, dans le vrai moteur et avec le vrai rendu :
//   1. exploration : captures du cadrage par défaut, puis de chaque réglage visuel (touches 1 à 5) ;
//   2. collisions : le héros marche dans quatre directions, la distance parcourue et le blocage sont mesurés ;
//   3. combat : lancement (touche B), Attaquer / Se défendre jusqu'à la victoire, captures de l'impact ;
//   4. retour à l'exploration, capture, puis fermeture.
// Résultats : Saved/ValSerra/AutoPilot/*.png et Saved/ValSerra/AutoPilot/autopilot_report.txt.
// Le rapport se termine par « AUTOPILOT RESULT: PASS » ou « AUTOPILOT RESULT: FAIL ».
#include "VSPlayerController.h"

#include "ValSerraHD2D.h"
#include "VSBattleActors.h"
#include "VSBattleDirector.h"
#include "VSExplorationCamera.h"
#include "VSHeroCharacter.h"
#include "VSLook.h"
#include "VSSpriteComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HAL/PlatformMisc.h"
#include "HAL/PlatformTime.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ShaderCompiler.h"
#include "UnrealClient.h"

namespace
{
	// État conservé entre les changements de niveau (même processus).
	int32 GExplorationVisits = 0;
	double GProcessStart = -1.0;
	TArray<FString> GReport;
	int32 GFailures = 0;
	bool GFinished = false;
	double GQuitAt = -1.0;

	constexpr double GlobalTimeoutSeconds = 420.0;

	FString AutoDir()
	{
		return FPaths::ProjectSavedDir() / TEXT("ValSerra/AutoPilot");
	}

	bool ShadersBusy()
	{
		return GShaderCompilingManager && GShaderCompilingManager->GetNumRemainingJobs() > 0;
	}

	const TCHAR* PhaseName(VSLogic::EBattlePhase P)
	{
		using VSLogic::EBattlePhase;
		switch (P)
		{
		case EBattlePhase::Intro: return TEXT("Intro");
		case EBattlePhase::Command: return TEXT("Command");
		case EBattlePhase::HeroAdvance: return TEXT("HeroAdvance");
		case EBattlePhase::HeroStrike: return TEXT("HeroStrike");
		case EBattlePhase::HeroReturn: return TEXT("HeroReturn");
		case EBattlePhase::EnemyAdvance: return TEXT("EnemyAdvance");
		case EBattlePhase::EnemyStrike: return TEXT("EnemyStrike");
		case EBattlePhase::EnemyReturn: return TEXT("EnemyReturn");
		case EBattlePhase::Victory: return TEXT("Victory");
		case EBattlePhase::Defeat: return TEXT("Defeat");
		}
		return TEXT("?");
	}
}

void AVSPlayerController::AutoLog(const FString& Line)
{
	const double T = GProcessStart > 0.0 ? FPlatformTime::Seconds() - GProcessStart : 0.0;
	const FString Stamped = FString::Printf(TEXT("[%6.1fs] %s"), T, *Line);
	GReport.Add(Stamped);
	UE_LOG(LogValSerra, Display, TEXT("[AUTO] %s"), *Stamped);
}

void AVSPlayerController::AutoShot(const FString& Name)
{
	const FString File = AutoDir() / (Name + TEXT(".png"));
	FScreenshotRequest::RequestScreenshot(File, true, false);
	AutoLog(FString::Printf(TEXT("capture %s"), *File));
}

void AVSPlayerController::AutoFinish(bool bSuccess)
{
	if (GFinished)
	{
		return;
	}
	GFinished = true;
	if (!bSuccess)
	{
		++GFailures;
	}
	const bool bPass = GFailures == 0;
	AutoLog(FString::Printf(TEXT("AUTOPILOT RESULT: %s (%d échec(s))"), bPass ? TEXT("PASS") : TEXT("FAIL"), GFailures));
	IFileManager::Get().MakeDirectory(*AutoDir(), true);
	FFileHelper::SaveStringArrayToFile(GReport, *(AutoDir() / TEXT("autopilot_report.txt")), FFileHelper::EEncodingOptions::ForceUTF8);
	// Laisse le temps à la dernière capture d'être écrite.
	GQuitAt = FPlatformTime::Seconds() + 1.5;
}

void AVSPlayerController::TickAutoPilot()
{
	const double Now = FPlatformTime::Seconds();
	if (GQuitAt > 0.0)
	{
		if (Now >= GQuitAt)
		{
			GQuitAt = -1.0;
			FPlatformMisc::RequestExit(false);
		}
		return;
	}
	if (GFinished)
	{
		return;
	}
	if (GProcessStart < 0.0)
	{
		GProcessStart = Now;
		IFileManager::Get().MakeDirectory(*AutoDir(), true);
		AutoLog(TEXT("Démarrage du pilote automatique"));
	}
	if (Now - GProcessStart > GlobalTimeoutSeconds)
	{
		AutoLog(TEXT("ÉCHEC : délai global dépassé"));
		AutoFinish(false);
		return;
	}
	if (AutoStartTime < 0.0)
	{
		AutoStartTime = Now;
		AutoStep = 0;
		if (!IsBattleMode())
		{
			++GExplorationVisits;
		}
		AutoLog(FString::Printf(TEXT("Niveau %s (visite d'exploration n°%d, combat=%d)"), *UGameplayStatics::GetCurrentLevelName(this),
			GExplorationVisits, IsBattleMode() ? 1 : 0));
	}
	// Le minuteur ne démarre qu'une fois les shaders compilés (sinon les captures montrent des matériaux par défaut).
	if (ShadersBusy())
	{
		AutoStartTime = Now;
		return;
	}
	const double T = Now - AutoStartTime;

	// -------------------------------------------------------------- Combat
	if (IsBattleMode())
	{
		AVSBattleDirector* Dir = GetBattleDirector();
		const VSLogic::FBattleLogic& L = Dir->GetLogic();
		const VSLogic::EBattlePhase Phase = L.GetPhase();
		const int32 PhaseKey = static_cast<int32>(Phase) | (L.GetActiveHero() << 4) | (L.GetTurn() << 8);
		if (PhaseKey != AutoLastPhase)
		{
			AutoLastPhase = PhaseKey;
			FString HP;
			for (int32 I = 0; I < L.GetNumHeroes(); ++I)
			{
				HP += FString::Printf(TEXT(" %s %d"), Dir->GetHeroAt(I) ? *Dir->GetHeroAt(I)->DisplayName.ToString() : TEXT("?"), L.GetHeroHP(I));
			}
			FString Who;
			if (Phase == VSLogic::EBattlePhase::Command || Phase == VSLogic::EBattlePhase::HeroAdvance)
			{
				Who = FString::Printf(TEXT("  actif %s"), Dir->GetActiveHero() ? *Dir->GetActiveHero()->DisplayName.ToString() : TEXT("?"));
			}
			else if (Phase == VSLogic::EBattlePhase::EnemyAdvance)
			{
				Who = FString::Printf(TEXT("  cible %s%s"), Dir->GetTargetHero() ? *Dir->GetTargetHero()->DisplayName.ToString() : TEXT("?"),
					L.IsTargetDefending() ? TEXT(" (garde)") : TEXT(""));
				// Captures du coup reçu (premier coup sur Aren), puis de la parade (premier coup sur Aren en garde).
				const bool bOnLeader = L.GetEnemyTarget() == 0;
				bAutoCaptureEnemy = bOnLeader && (L.IsTargetDefending() ? !bAutoGuardDone : !bAutoHurtDone);
				bAutoCaptureGuard = L.IsTargetDefending();
			}
			AutoLog(FString::Printf(TEXT("combat : phase %s  PV%s  PV ennemi %d%s"), PhaseName(Phase), *HP, L.GetEnemyHP(), *Who));
			if (Phase != VSLogic::EBattlePhase::EnemyStrike && Phase != VSLogic::EBattlePhase::EnemyReturn && Phase != VSLogic::EBattlePhase::EnemyAdvance
				&& bAutoCaptureEnemy)
			{
				// Fin de la frappe capturée : série faite.
				(bAutoCaptureGuard ? bAutoGuardDone : bAutoHurtDone) = true;
				bAutoCaptureEnemy = false;
			}
			if (Phase == VSLogic::EBattlePhase::Command && L.GetNumHeroes() > 1)
			{
				int32 Order[6];
				const int32 N = L.GetTurnOrder(Order, 6);
				FString F;
				for (int32 I = 0; I < N; ++I) F += (I ? TEXT(" > ") : TEXT("")) + Dir->GetActorName(Order[I]).ToString();
				AutoLog(FString::Printf(TEXT("frise : %s ; l'ennemi vise %s"), *F, Dir->GetTargetHero() ? *Dir->GetTargetHero()->DisplayName.ToString() : TEXT("?")));
			}
			AutoStep = 0; // sous-étape par phase
		}
		if (AutoStep == 0 && T > 0.2 && Dir->GetHero() && Dir->GetEnemy())
		{
			// Une seule fois par combat : état des sprites (diagnostic de rendu).
			static bool bDumped = false;
			if (!bDumped)
			{
				bDumped = true;
				TArray<AVSBattleCombatant*> All;
				for (int32 I = 0; I < Dir->GetNumHeroes(); ++I) All.Add(Dir->GetHeroAt(I));
				All.Add(Dir->GetEnemy());
				for (AVSBattleCombatant* C : All)
				{
					UMaterialInterface* M = C->Sprite ? C->Sprite->GetMaterial(0) : nullptr;
					AutoLog(FString::Printf(TEXT("sprite %s : matériau=%s anim=%s"), *C->GetName(), M ? *M->GetName() : TEXT("AUCUN"),
						C->Sprite ? *C->Sprite->GetCurrentAnimation().ToString() : TEXT("-")));
					if (!M)
					{
						++GFailures;
					}
				}
			}
		}
		const float PT = L.GetPhaseTime();
		// Capture après le coup ennemi, avec l'image de planche affichée (coup reçu ou parade).
		auto HurtShot = [&](int32 Ms)
		{
			AVSBattleCombatant* H = Dir->GetHero();
			const TCHAR* Suffix = L.IsHeroDefending(0) ? TEXT("_guard") : TEXT("");
			AutoLog(FString::Printf(TEXT("coup ennemi +%d ms%s : anim=%s, image de planche %d"), Ms, Suffix,
				H && H->Sprite ? *H->Sprite->GetCurrentAnimation().ToString() : TEXT("-"),
				H && H->Sprite ? H->Sprite->GetCurrentSheetFrame() : -1));
			AutoShot(FString::Printf(TEXT("battle_04_enemy_after_turn%d%s_%03dms"), AutoTurn, Suffix, Ms));
		};
		switch (Phase)
		{
		case VSLogic::EBattlePhase::Intro:
			if (AutoStep == 0 && PT > 0.7f)
			{
				AutoShot(TEXT("battle_01_intro"));
				AutoStep = 1;
			}
			break;
		case VSLogic::EBattlePhase::Command:
		{
			// Aren attaque, sauf pour la capture de la parade : il se défend quand l'ennemi le vise et que son coup
			// reçu est déjà capturé. La compagne tire à son premier tour, puis se défend (le combat dure assez
			// longtemps pour capturer la parade d'Aren).
			const bool bLeader = L.GetActiveHero() == 0;
			const int32 Wanted = bLeader ? ((L.GetEnemyTarget() == 0 && bAutoHurtDone && !bAutoGuardDone) ? 1 : 0)
				: (AutoCompanionCmds == 0 ? 0 : 1);
			if (AutoStep == 0 && PT > 0.6f)
			{
				while (Dir->GetMenuIndex() != Wanted)
				{
					Dir->MoveCursor(1);
				}
				AutoStep = 1;
			}
			else if (AutoStep == 1 && PT > 0.9f)
			{
				if (bLeader && AutoTurn < 2)
				{
					AutoShot(FString::Printf(TEXT("battle_02_command_turn%d"), AutoTurn + 1));
				}
				else if (!bLeader && AutoCompanionCmds == 0)
				{
					AutoShot(TEXT("battle_02_command_companion"));
				}
				AutoStep = 2;
			}
			else if (AutoStep == 2 && PT > 1.3f)
			{
				AutoLog(FString::Printf(TEXT("ordre de %s : %s"), Dir->GetActiveHero() ? *Dir->GetActiveHero()->DisplayName.ToString() : TEXT("?"),
					Dir->GetMenuIndex() == 0 ? TEXT("Attaquer") : TEXT("Se défendre")));
				OnConfirm();
				++(bLeader ? AutoTurn : AutoCompanionCmds);
				AutoStep = 3;
			}
			break;
		}
		case VSLogic::EBattlePhase::HeroStrike:
		{
			// Premier tour : une capture toutes les 0,05 s pendant la frappe (animation d'attaque image par image,
			// jusqu'à 14 images/s). Chaque capture fige le jeu un instant : la frappe est jouée au ralenti (x0,2)
			// pour n'en manquer aucune image. Bits 0-7 : prochaine capture de la série ; bit 8 : capture de l'impact faite.
			const int32 K = AutoStep & 0xFF;
			const bool bLeader = L.GetActiveHero() == 0;
			if (!bLeader)
			{
				if (AutoStep == 0 && PT >= L.GetTuning().HitMoment && AutoCompanionCmds == 1)
				{
					AutoShot(TEXT("battle_03_companion_shot"));
					AutoStep = 1;
				}
				break;
			}
			UGameplayStatics::SetGlobalTimeDilation(this, (AutoTurn == 1 && K <= 12) ? 0.2f : 1.f);
			if (AutoTurn == 1 && K <= 12 && PT >= K * 0.05f)
			{
				AVSBattleCombatant* H = Dir->GetHero();
				AutoLog(FString::Printf(TEXT("frappe t=%.2f s : anim=%s, image de planche %d"), PT,
					H && H->Sprite ? *H->Sprite->GetCurrentAnimation().ToString() : TEXT("-"),
					H && H->Sprite ? H->Sprite->GetCurrentSheetFrame() : -1));
				if (K != 6) // à 0,3 s : capture de l'impact ci-dessous (une seule capture par image)
				{
					AutoShot(FString::Printf(TEXT("battle_03_strike_%03dms"), K * 50));
				}
				AutoStep = (AutoStep & ~0xFF) | (K + 1);
			}
			if (!(AutoStep & 0x100) && PT >= L.GetTuning().HitMoment && AutoTurn <= 2)
			{
				AutoShot(FString::Printf(TEXT("battle_03_hero_impact_turn%d"), AutoTurn));
				AutoStep |= 0x100;
			}
			break;
		}
		case VSLogic::EBattlePhase::HeroAdvance:
			// Premier tour : une capture au milieu du bond vers l'ennemi (pose tenue pendant le bond).
			if (L.GetActiveHero() == 0 && AutoTurn == 1 && AutoStep == 0 && PT >= L.GetTuning().AdvanceTime * 0.5f)
			{
				AVSBattleCombatant* H = Dir->GetHero();
				AutoLog(FString::Printf(TEXT("bond vers l'ennemi : anim=%s, image de planche %d"),
					H && H->Sprite ? *H->Sprite->GetCurrentAnimation().ToString() : TEXT("-"),
					H && H->Sprite ? H->Sprite->GetCurrentSheetFrame() : -1));
				AutoShot(TEXT("battle_03_advance_turn1"));
				AutoStep = 1;
			}
			break;
		case VSLogic::EBattlePhase::HeroReturn:
			UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
			if (L.GetActiveHero() == 0 && AutoTurn == 1 && AutoStep == 0 && PT >= 0.2f)
			{
				AutoShot(TEXT("battle_03_return_turn1"));
				AutoStep = 1;
			}
			break;
		case VSLogic::EBattlePhase::EnemyStrike:
			if (AutoStep == 0 && PT >= L.GetTuning().HitMoment && bAutoCaptureEnemy)
			{
				AutoShot(FString::Printf(TEXT("battle_04_enemy_impact_turn%d%s"), AutoTurn, L.IsTargetDefending() ? TEXT("_guard") : TEXT("")));
				AutoStep = 1;
			}
			else if (AutoStep == 0 && PT >= L.GetTuning().HitMoment && L.GetEnemyTarget() != 0)
			{
				AutoShot(FString::Printf(TEXT("battle_04_enemy_on_companion_turn%d"), L.GetTurn()));
				AutoStep = 10;
			}
			else if (AutoStep >= 1 && AutoStep <= 3 && PT >= L.GetTuning().HitMoment + 0.1f * AutoStep && bAutoCaptureEnemy)
			{
				// Suite du coup reçu ou de la parade (blocage tenu) : 0,1, 0,2 et 0,3 s après l'impact.
				HurtShot(100 * AutoStep);
				++AutoStep;
			}
			UGameplayStatics::SetGlobalTimeDilation(this, (bAutoCaptureEnemy && AutoStep >= 1) ? 0.25f : 1.f);
			break;
		case VSLogic::EBattlePhase::EnemyReturn:
		{
			// Reprise après le coup reçu (premier tour) : 0,45 et 0,65 s après l'impact.
			const float SinceHit = L.GetTuning().StrikeTime - L.GetTuning().HitMoment;
			static const float After[] = {0.45f, 0.65f};
			const bool bHurtSeries = bAutoCaptureEnemy && !L.IsTargetDefending();
			if (bHurtSeries && AutoStep < 2 && PT + SinceHit >= After[AutoStep])
			{
				HurtShot(FMath::RoundToInt(After[AutoStep] * 1000.f));
				++AutoStep;
			}
			UGameplayStatics::SetGlobalTimeDilation(this, (bHurtSeries && AutoStep < 2) ? 0.25f : 1.f);
			break;
		}
		case VSLogic::EBattlePhase::Victory:
		case VSLogic::EBattlePhase::Defeat:
		{
			// Série de captures de l'animation de fin (victoire, ou K.O. si -VSBattleHeroHP force la défaite) :
			// les trois premières au ralenti comme la frappe, puis 1,25 s (arrivée du portrait) et 2,7 s (portrait et
			// réplique entière, en victoire).
			const bool bWin = Phase == VSLogic::EBattlePhase::Victory;
			if (!bWin && !FCString::Strifind(FCommandLine::Get(), TEXT("VSBattleHeroHP=")))
			{
				AutoLog(TEXT("ÉCHEC : défaite inattendue"));
				AutoFinish(false);
				break;
			}
			static const float Times[] = {0.15f, 0.45f, 0.85f, 1.25f, 2.7f};
			constexpr int32 NumTimes = UE_ARRAY_COUNT(Times);
			UGameplayStatics::SetGlobalTimeDilation(this, AutoStep < 3 ? 0.25f : 1.f);
			if (AutoStep < NumTimes && PT >= Times[AutoStep])
			{
				AVSBattleCombatant* H = Dir->GetHero();
				AutoLog(FString::Printf(TEXT("%s t=%.2f s : anim=%s, image de planche %d"), bWin ? TEXT("victoire") : TEXT("K.O."), PT,
					H && H->Sprite ? *H->Sprite->GetCurrentAnimation().ToString() : TEXT("-"),
					H && H->Sprite ? H->Sprite->GetCurrentSheetFrame() : -1));
				AutoShot(FString::Printf(TEXT("battle_05_%s_%04dms"), bWin ? TEXT("victory") : TEXT("ko"), FMath::RoundToInt(Times[AutoStep] * 1000.f)));
				++AutoStep;
			}
			else if (AutoStep == NumTimes && PT > Times[NumTimes - 1] + 0.4f)
			{
				if (bWin)
				{
					AutoLog(TEXT("victoire : retour à l'exploration"));
					OnConfirm();
				}
				else
				{
					AutoLog(TEXT("défaite forcée (-VSBattleHeroHP) : K.O. capturé"));
					AutoFinish(true);
				}
				AutoStep = NumTimes + 1;
			}
			break;
		}
		default:
			break;
		}
		return;
	}

	// -------------------------------------------------------------- Exploration
	AVSHeroCharacter* Hero = Cast<AVSHeroCharacter>(GetPawn());
	if (!Hero)
	{
		if (T > 5.0)
		{
			AutoLog(TEXT("ÉCHEC : aucun héros possédé en exploration"));
			AutoFinish(false);
		}
		return;
	}

	if (GExplorationVisits >= 2)
	{
		if (AutoStep == 0 && T > 2.5)
		{
			AutoShot(TEXT("expl_90_return_from_battle"));
			AutoStep = 1;
		}
		else if (AutoStep == 1 && T > 3.5)
		{
			AutoLog(TEXT("retour d'exploration vérifié"));
			AutoFinish(true);
		}
		return;
	}

	// Chaque étape attend un délai RELATIF à l'étape précédente et une seule étape s'exécute
	// par image : un gel (compilation de shaders) ne peut plus regrouper plusieurs captures.
	struct FStep
	{
		double Delay;
		TFunction<void()> Fn;
	};
	static double NextStepAt = 0.0;
	auto Walk = [this, Hero](FVector2D Dir, const TCHAR* Label)
	{
		return [this, Hero, Dir, Label]()
		{
			AutoMove = Dir;
			AutoMoveStart = Hero->GetActorLocation();
			AutoMoveStartTime = FPlatformTime::Seconds();
			AutoLog(FString::Printf(TEXT("marche %s depuis %s"), Label, *AutoMoveStart.ToCompactString()));
		};
	};
	auto StopAndMeasure = [this, Hero](const TCHAR* Label)
	{
		return [this, Hero, Label]()
		{
			const FVector End = Hero->GetActorLocation();
			const double Dt = FPlatformTime::Seconds() - AutoMoveStartTime;
			const float Dist = FVector::Dist2D(AutoMoveStart, End);
			const float Speed = Hero->GetVelocity().Size2D();
			const float MaxDist = Hero->GetCharacterMovement()->MaxWalkSpeed * Dt;
			const bool bBlocked = Speed < 30.f && Dist < MaxDist * 0.9f;
			const bool bFell = End.Z < AutoMoveStart.Z - 200.f;
			AutoLog(FString::Printf(TEXT("marche %s : %.0f cm parcourus en %.1f s (libre : %.0f cm), vitesse finale %.0f cm/s, %s, Z %.0f -> %.0f%s"),
				Label, Dist, Dt, MaxDist, Speed, bBlocked ? TEXT("BLOQUÉ par le décor") : TEXT("libre"), AutoMoveStart.Z, End.Z,
				bFell ? TEXT("  ÉCHEC : chute sous le sol") : TEXT("")));
			if (bFell)
			{
				++GFailures;
			}
			AutoMove = FVector2D::ZeroVector;
		};
	};

	static TArray<FStep> Steps;
	if (AutoStep == 0)
	{
		Steps.Reset();
		NextStepAt = Now + 2.5;
		auto Add = [](double Delay, TFunction<void()> Fn) { Steps.Add({Delay, MoveTemp(Fn)}); };
		// Mode « sprite » (-VSAutoPilotMode=sprite) : essai d'une planche de héros (-VSHeroSheet=...),
		// captures pendant la marche (droite, gauche = miroir, bas, haut) et à l'arrêt, puis fin, sans réglages ni combat.
		FString PilotMode;
		FParse::Value(FCommandLine::Get(), TEXT("VSAutoPilotMode="), PilotMode);
		const bool bSpriteMode = PilotMode.Equals(TEXT("sprite"), ESearchCase::IgnoreCase);
		// Mode « look » (-VSAutoPilotMode=look -VSLookSet="a;b;c") : chaque étalonnage d'essai (VSLook.h) est
		// appliqué tour à tour au même endroit et capturé ; deux endroits (départ, puis après une marche vers le fond).
		const bool bLookMode = PilotMode.Equals(TEXT("look"), ESearchCase::IgnoreCase);
		if (bLookMode)
		{
			FString SetSpec;
			FParse::Value(FCommandLine::Get(), TEXT("VSLookSet="), SetSpec, false);
			if (SetSpec.StartsWith(TEXT("-")))
			{
				SetSpec.Reset(); // -VSLookSet="" : le moteur lit l'option suivante
			}
			TArray<FString> Variants;
			SetSpec.TrimQuotes().ParseIntoArray(Variants, TEXT(";"), false);
			if (Variants.IsEmpty())
			{
				Variants.Add(FString());
			}
			AVSExplorationCamera* Cam = nullptr;
			for (TActorIterator<AVSExplorationCamera> It(GetWorld()); It; ++It)
			{
				Cam = *It;
				break;
			}
			if (!Cam)
			{
				AutoLog(TEXT("ÉCHEC : aucune AVSExplorationCamera dans le niveau"));
				++GFailures;
			}
			const FVSLook BaseLook = Cam ? Cam->Look : FVSLook();
			TSharedRef<FVSLightState> BaseLights = MakeShared<FVSLightState>();
			auto AddSeries = [&, Cam, BaseLook, BaseLights, Variants](const TCHAR* Place)
			{
				for (int32 i = 0; i < Variants.Num(); ++i)
				{
					const FString Spec = Variants[i].TrimStartAndEnd();
					const FString Name = FString::Printf(TEXT("look_%s_%02d"), Place, i);
					Add(0.0, [this, Cam, BaseLook, BaseLights, Spec]()
					{
						if (!BaseLights->bValid)
						{
							*BaseLights = VSLook::CaptureLights(GetWorld());
						}
						VSLook::RestoreLights(GetWorld(), *BaseLights);
						FVSLook L = BaseLook;
						FVSLightOverrides Light;
						if (!VSLook::Parse(Spec, L, Light))
						{
							++GFailures;
						}
						VSLook::ApplyLights(GetWorld(), Light);
						if (Cam)
						{
							Cam->SetLook(L);
						}
					});
					Add(1.4, [this, Name, Spec]()
					{
						AutoLog(FString::Printf(TEXT("%s : %s"), *Name, Spec.IsEmpty() ? TEXT("(réglage de base)") : *Spec));
						AutoShot(*Name);
					});
				}
			};
			AddSeries(TEXT("a"));
			Add(0.2, Walk(FVector2D(0.f, 1.f), TEXT("haut (vers le fond)")));
			Add(1.0, StopAndMeasure(TEXT("haut")));
			AddSeries(TEXT("b"));
			Add(0.5, [this]() { AutoLog(TEXT("mode look : fin")); AutoFinish(true); });
		}
		else if (bSpriteMode)
		{
			Add(0.0, [this, Hero]()
			{
				FString Sheet = TEXT("planche par défaut");
				FParse::Value(FCommandLine::Get(), TEXT("VSHeroSheet="), Sheet);
				AutoLog(FString::Printf(TEXT("essai de sprite : %s, anim=%s, taille du quad %s cm"), *Sheet,
					Hero->Sprite ? *Hero->Sprite->GetCurrentAnimation().ToString() : TEXT("-"),
					Hero->Sprite ? *Hero->Sprite->GetWorldSize().ToString() : TEXT("-")));
				AutoShot(TEXT("sprite_00_idle"));
			});
			Add(0.5, Walk(FVector2D(1.f, 0.f), TEXT("droite")));
			Add(1.2, [this]() { AutoShot(TEXT("sprite_01_walk_right_a")); });
			Add(0.13, [this]() { AutoShot(TEXT("sprite_02_walk_right_b")); });
			Add(0.13, [this]() { AutoShot(TEXT("sprite_03_walk_right_c")); });
			Add(0.13, [this]() { AutoShot(TEXT("sprite_04_walk_right_d")); });
			Add(0.6, StopAndMeasure(TEXT("droite")));
			Add(0.8, [this]() { AutoShot(TEXT("sprite_05_idle_right")); });
			// Attente animée : l'image de planche doit changer au fil du temps.
			for (int32 i = 0; i < 4; ++i)
			{
				Add(i == 0 ? 0.1 : 0.27, [this, Hero, i]()
				{
					AutoLog(FString::Printf(TEXT("attente %d : anim=%s, image de planche %d"), i,
						Hero->Sprite ? *Hero->Sprite->GetCurrentAnimation().ToString() : TEXT("-"),
						Hero->Sprite ? Hero->Sprite->GetCurrentSheetFrame() : -1));
				});
			}
			Add(0.3, Walk(FVector2D(-1.f, 0.f), TEXT("gauche")));
			Add(1.2, [this]() { AutoShot(TEXT("sprite_06_walk_left")); });
			Add(0.6, StopAndMeasure(TEXT("gauche")));
			// Vues de face et de dos : l'animation jouée et l'image de planche sont notées à chaque capture.
			auto ShotAnim = [this, Hero](const TCHAR* Name)
			{
				return [this, Hero, Name]()
				{
					AutoLog(FString::Printf(TEXT("%s : anim=%s, image de planche %d"), Name,
						Hero->Sprite ? *Hero->Sprite->GetCurrentAnimation().ToString() : TEXT("-"),
						Hero->Sprite ? Hero->Sprite->GetCurrentSheetFrame() : -1));
					AutoShot(Name);
				};
			};
			Add(0.3, Walk(FVector2D(0.f, -1.f), TEXT("bas (vers la caméra)")));
			Add(1.0, ShotAnim(TEXT("sprite_07_walk_down_a")));
			Add(0.13, ShotAnim(TEXT("sprite_08_walk_down_b")));
			Add(0.6, StopAndMeasure(TEXT("bas")));
			Add(0.8, ShotAnim(TEXT("sprite_09_idle_down")));
			Add(0.3, Walk(FVector2D(0.f, 1.f), TEXT("haut (vers le fond)")));
			Add(1.0, ShotAnim(TEXT("sprite_10_walk_up_a")));
			Add(0.13, ShotAnim(TEXT("sprite_11_walk_up_b")));
			Add(0.6, StopAndMeasure(TEXT("haut")));
			Add(0.8, ShotAnim(TEXT("sprite_12_idle_up")));
			Add(0.5, [this]() { AutoLog(TEXT("mode sprite : fin")); AutoFinish(true); });
		}
		if (!bSpriteMode && !bLookMode)
		{
		Add(0.0, [this, Hero]()
		{
			UMaterialInterface* M = Hero->Sprite ? Hero->Sprite->GetMaterial(0) : nullptr;
			AutoLog(FString::Printf(TEXT("héros en %s, sprite : matériau=%s anim=%s"), *Hero->GetActorLocation().ToCompactString(),
				M ? *M->GetName() : TEXT("AUCUN"), Hero->Sprite ? *Hero->Sprite->GetCurrentAnimation().ToString() : TEXT("-")));
			if (!M)
			{
				++GFailures;
			}
			AutoShot(TEXT("expl_00_default_TSR"));
		});
		// Touche 1 : TSR -> aucun -> FXAA -> TAA -> TSR
		Add(1.0, [this]() { OnToggleAA(); AutoLog(GetDebugStatus()); });
		Add(1.0, [this]() { AutoShot(TEXT("expl_01_aa_none")); });
		Add(0.5, [this]() { OnToggleAA(); });
		Add(1.0, [this]() { AutoShot(TEXT("expl_02_aa_fxaa")); });
		Add(0.5, [this]() { OnToggleAA(); });
		Add(1.5, [this]() { AutoShot(TEXT("expl_03_aa_taa")); });
		Add(0.5, [this]() { OnToggleAA(); });
		// Touche 2 : profondeur de champ
		Add(0.5, [this]() { OnToggleDOF(); });
		Add(1.0, [this]() { AutoShot(TEXT("expl_04_dof_off")); });
		Add(0.5, [this]() { OnToggleDOF(); });
		// Touche 3 : compensation de plongée
		Add(0.5, [this]() { OnTogglePitchComp(); });
		Add(1.0, [this]() { AutoShot(TEXT("expl_05_pitchcomp_off")); });
		Add(0.5, [this]() { OnTogglePitchComp(); });
		// Touche 4 : silhouette d'ombre tournée vers le soleil
		Add(0.5, [this]() { OnToggleShadowProxy(); });
		Add(1.0, [this]() { AutoShot(TEXT("expl_06_shadowproxy_on")); });
		Add(0.5, [this]() { OnToggleShadowProxy(); });
		// Touche 5 : Lumen GI
		Add(0.5, [this]() { OnToggleLumen(); });
		Add(2.0, [this]() { AutoShot(TEXT("expl_07_lumen_off")); });
		Add(0.5, [this]() { OnToggleLumen(); AutoLog(GetDebugStatus()); });
		// Collisions : quatre directions, 3 s chacune.
		Add(2.0, Walk(FVector2D(0.f, 1.f), TEXT("haut (vers le fond)")));
		Add(3.0, StopAndMeasure(TEXT("haut")));
		Add(0.1, [this]() { AutoShot(TEXT("expl_10_after_walk_up")); });
		Add(0.5, Walk(FVector2D(1.f, 0.f), TEXT("droite")));
		Add(3.0, StopAndMeasure(TEXT("droite")));
		Add(0.1, [this]() { AutoShot(TEXT("expl_11_after_walk_right")); });
		Add(0.5, Walk(FVector2D(-1.f, 0.f), TEXT("gauche")));
		Add(5.0, StopAndMeasure(TEXT("gauche")));
		Add(0.1, [this]() { AutoShot(TEXT("expl_12_after_walk_left")); });
		Add(0.5, Walk(FVector2D(0.f, -1.f), TEXT("bas (vers la caméra)")));
		Add(3.0, StopAndMeasure(TEXT("bas")));
		Add(0.1, [this]() { AutoShot(TEXT("expl_13_after_walk_down")); });
		// Combat (touche B), sauf en mode « exploration seule » (-VSAutoPilotMode=explore : niveaux de test sans combat).
		FString Mode;
		FParse::Value(FCommandLine::Get(), TEXT("VSAutoPilotMode="), Mode);
		if (Mode.Equals(TEXT("explore"), ESearchCase::IgnoreCase))
		{
			Add(1.0, [this]() { AutoLog(TEXT("mode exploration seule : fin")); AutoFinish(true); });
		}
		else
		{
			Add(1.0, [this]() { AutoLog(TEXT("touche B : lancement du combat")); OnStartBattle(); });
		}
		}
		AutoStep = 1;
	}
	if (AutoStep >= 1 && AutoStep <= Steps.Num() && Now >= NextStepAt)
	{
		const int32 Index = AutoStep - 1;
		++AutoStep;
		Steps[Index].Fn();
		// Le délai de l'étape suivante part de maintenant (après l'éventuel gel de cette image).
		NextStepAt = FPlatformTime::Seconds() + (AutoStep <= Steps.Num() ? Steps[AutoStep - 1].Delay : 0.0);
	}
	if (AutoStep > Steps.Num() && Now > NextStepAt + 15.0)
	{
		AutoLog(TEXT("ÉCHEC : le combat ne s'est pas ouvert"));
		AutoFinish(false);
	}
}
