// Val'Serra HD-2D — tests d'automatisation Unreal (Session Frontend > Automation, filtre « ValSerra »).
// Lancement en ligne de commande : Scripts/Windows/RunTests.bat
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "ValSerraHD2D.h"
#include "VSBattleActors.h"
#include "VSBattleDirector.h"
#include "VSCoreLogic.h"
#include "VSExplorationCamera.h"
#include "Engine/DirectionalLight.h"
#include "Engine/Level.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "Materials/MaterialInterface.h"
#include "Misc/PackageName.h"
#include "PhysicsEngine/BodySetup.h"

#if WITH_EDITOR
#include "Editor.h"
#include "Tests/AutomationEditorCommon.h"
#endif

// Macro plutôt que constante typée : compatible avec EAutomationTestFlags enum et enum class.
#define VSTestFlags (EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

namespace
{
	template <typename T>
	int32 CountActors(ULevel* Level)
	{
		int32 N = 0;
		for (AActor* A : Level->Actors)
		{
			if (Cast<T>(A))
			{
				++N;
			}
		}
		return N;
	}

	bool MeshHasCollision(const UStaticMesh* Mesh)
	{
		if (!Mesh)
		{
			return false;
		}
		const UBodySetup* Body = Mesh->GetBodySetup();
		if (!Body)
		{
			return false;
		}
		return Body->CollisionTraceFlag == CTF_UseComplexAsSimple || Body->AggGeom.GetElementCount() > 0;
	}
}

// ---------------------------------------------------------------------------
// Logique pure (identique au banc hors moteur Tools/logic_tests)
// ---------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVSSpriteFramesTest, "ValSerra.Logic.SpriteFrames", VSTestFlags)
bool FVSSpriteFramesTest::RunTest(const FString& Parameters)
{
	const VSLogic::FSpriteAnim Walk{3, 0, 6, 10.f, true};
	TestEqual(TEXT("première image"), VSLogic::SheetFrame(Walk, 0.f, 8), 24);
	TestEqual(TEXT("bouclage"), VSLogic::SheetFrame(Walk, 0.65f, 8), 24);
	const VSLogic::FSpriteAnim Attack{6, 0, 6, 14.f, false};
	TestEqual(TEXT("non bouclée : reste sur la dernière image"), VSLogic::SheetFrame(Attack, 10.f, 8), 53);
	TestTrue(TEXT("fin d'animation"), VSLogic::IsFinished(Attack, 0.5f));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVSFacingTest, "ValSerra.Logic.Facing", VSTestFlags)
bool FVSFacingTest::RunTest(const FString& Parameters)
{
	VSLogic::FFacingState S;
	S = VSLogic::ComputeFacing(1.f, 0.f, S);
	TestTrue(TEXT("droite = profil"), S.Facing == VSLogic::EFacing::Side && !S.bFlipX);
	S = VSLogic::ComputeFacing(-1.f, 0.f, S);
	TestTrue(TEXT("gauche = profil miroir"), S.Facing == VSLogic::EFacing::Side && S.bFlipX);
	S = VSLogic::ComputeFacing(0.f, 1.f, S);
	TestTrue(TEXT("haut = dos"), S.Facing == VSLogic::EFacing::Up);
	S = VSLogic::ComputeFacing(0.f, 0.f, S);
	TestTrue(TEXT("relâché = vue conservée"), S.Facing == VSLogic::EFacing::Up);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVSBattleFlowTest, "ValSerra.Logic.BattleFlow", VSTestFlags)
bool FVSBattleFlowTest::RunTest(const FString& Parameters)
{
	VSLogic::FBattleLogic L;
	int Guard = 0;
	auto RunUntilCommandOrEnd = [&]()
	{
		while (L.GetPhase() != VSLogic::EBattlePhase::Command && L.GetPhase() != VSLogic::EBattlePhase::Victory
			&& L.GetPhase() != VSLogic::EBattlePhase::Defeat && Guard++ < 100000)
		{
			L.Tick(1.f / 60.f);
		}
	};
	RunUntilCommandOrEnd();
	TestTrue(TEXT("attente d'ordre"), L.GetPhase() == VSLogic::EBattlePhase::Command);
	L.IssueCommand(VSLogic::ECommand::Attack);
	RunUntilCommandOrEnd();
	TestEqual(TEXT("PV ennemi après 1 attaque"), L.GetEnemyHP(), 66);
	TestEqual(TEXT("PV héros après riposte"), L.GetHeroHP(), 82);
	L.IssueCommand(VSLogic::ECommand::Defend);
	RunUntilCommandOrEnd();
	TestEqual(TEXT("défense : dégâts réduits"), L.GetHeroHP(), 73);
	while (L.GetPhase() == VSLogic::EBattlePhase::Command)
	{
		L.IssueCommand(VSLogic::ECommand::Attack);
		RunUntilCommandOrEnd();
	}
	TestTrue(TEXT("victoire"), L.GetPhase() == VSLogic::EBattlePhase::Victory);
	TestEqual(TEXT("ennemi à 0"), L.GetEnemyHP(), 0);
	return true;
}

// ---------------------------------------------------------------------------
// Assets générés par Scripts/Unreal/vs_setup.py
// ---------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVSRequiredAssetsTest, "ValSerra.Assets.Required", VSTestFlags)
bool FVSRequiredAssetsTest::RunTest(const FString& Parameters)
{
	const TCHAR* Packages[] = {
		TEXT("/Game/ValSerra/Sprites/T_Ronceux_Sheet"),
		TEXT("/Game/ValSerra/Sprites/T_FX_Sheet"),
		TEXT("/Game/ValSerra/Materials/M_VSSprite"),
		TEXT("/Game/ValSerra/Materials/M_VSFX"),
		TEXT("/Game/ValSerra/Materials/M_VSBlobShadow"),
		TEXT("/Game/ValSerra/Materials/M_VSEnvironment"),
		TEXT("/Game/ValSerra/Materials/M_VSFoliage"),
		VSAssetPaths::ExplorationMap,
		VSAssetPaths::BattleMap,
	};
	for (const TCHAR* P : Packages)
	{
		TestTrue(FString::Printf(TEXT("package présent : %s"), P), FPackageName::DoesPackageExist(P));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVSSheetLayoutTest, "ValSerra.Assets.SheetLayout", VSTestFlags)
bool FVSSheetLayoutTest::RunTest(const FString& Parameters)
{
	struct FExpect { const TCHAR* Path; int32 W; int32 H; bool bLocal; };
	const FExpect Sheets[] = {
		{VSAssetPaths::HeroSheet, 512, 384, true},
		{VSAssetPaths::HeroBattleSheet, 1536, 1536, true},
		{VSAssetPaths::CompanionBattleSheet, 1536, 1536, true},
		{VSAssetPaths::RonceuxSheet, 384, 256, false},
		{VSAssetPaths::FXSheet, 512, 192, false},
	};
	for (const FExpect& E : Sheets)
	{
		// Planche d'Aren : locale (hors dépôt public). Absente d'un clone : signalée, sans échec.
		if (E.bLocal && !FPackageName::DoesPackageExist(FPackageName::ObjectPathToPackageName(FString(E.Path))))
		{
			AddWarning(FString::Printf(TEXT("planche locale absente : %s (Scripts/Unreal/vs_import_local_sprites.py)"), E.Path));
			continue;
		}
		UTexture2D* Tex = LoadObject<UTexture2D>(nullptr, E.Path);
		if (!TestNotNull(FString::Printf(TEXT("texture %s"), E.Path), Tex))
		{
			continue;
		}
#if WITH_EDITORONLY_DATA
		// Taille de la source importée : fiable même sans RHI (-NullRHI), où GetSizeX() vaut 0.
		const int32 SizeX = Tex->Source.GetSizeX();
		const int32 SizeY = Tex->Source.GetSizeY();
#else
		const int32 SizeX = Tex->GetSizeX();
		const int32 SizeY = Tex->GetSizeY();
#endif
		TestEqual(TEXT("largeur de planche"), SizeX, E.W);
		TestEqual(TEXT("hauteur de planche"), SizeY, E.H);
		TestEqual(TEXT("filtrage Nearest"), static_cast<int32>(Tex->Filter.GetValue()), static_cast<int32>(TF_Nearest));
	}
	return true;
}

// ---------------------------------------------------------------------------
// Contenu des niveaux (chargés comme assets, sans PIE)
// ---------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVSExplorationMapTest, "ValSerra.Maps.ExplorationContent", VSTestFlags)
bool FVSExplorationMapTest::RunTest(const FString& Parameters)
{
	UWorld* World = LoadObject<UWorld>(nullptr, TEXT("/Game/ValSerra/Maps/L_Exploration.L_Exploration"));
	if (!TestNotNull(TEXT("L_Exploration chargeable"), World) || !World->PersistentLevel)
	{
		return false;
	}
	ULevel* Level = World->PersistentLevel;
	TestEqual(TEXT("une caméra d'exploration"), CountActors<AVSExplorationCamera>(Level), 1);
	TestTrue(TEXT("PlayerStart"), CountActors<APlayerStart>(Level) >= 1);
	TestTrue(TEXT("soleil"), CountActors<ADirectionalLight>(Level) >= 1);
	TestTrue(TEXT("rencontre"), CountActors<AVSEncounterActor>(Level) >= 1);

	int32 Buildings = 0;
	for (AActor* A : Level->Actors)
	{
		const AStaticMeshActor* SMA = Cast<AStaticMeshActor>(A);
		if (!SMA || !SMA->ActorHasTag(TEXT("VSBuilding")))
		{
			continue;
		}
		++Buildings;
		const UStaticMesh* Mesh = SMA->GetStaticMeshComponent()->GetStaticMesh();
		TestTrue(FString::Printf(TEXT("collision sur %s"), *SMA->GetActorNameOrLabel()), MeshHasCollision(Mesh));
	}
	TestTrue(TEXT("au moins 3 façades"), Buildings >= 3);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVSBattleMapTest, "ValSerra.Maps.BattleContent", VSTestFlags)
bool FVSBattleMapTest::RunTest(const FString& Parameters)
{
	UWorld* World = LoadObject<UWorld>(nullptr, TEXT("/Game/ValSerra/Maps/L_Battle.L_Battle"));
	if (!TestNotNull(TEXT("L_Battle chargeable"), World) || !World->PersistentLevel)
	{
		return false;
	}
	ULevel* Level = World->PersistentLevel;
	TestEqual(TEXT("un directeur de combat"), CountActors<AVSBattleDirector>(Level), 1);
	TestEqual(TEXT("un héros"), CountActors<AVSHeroCombatant>(Level), 1);
	TestEqual(TEXT("un adversaire"), CountActors<AVSRonceuxCombatant>(Level), 1);
	return true;
}

#if WITH_EDITOR
// ---------------------------------------------------------------------------
// Collisions réelles : on ouvre la carte dans l'éditeur et on balaie une capsule
// de la taille du héros depuis le PlayerStart vers chaque façade.
// ---------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVSCollisionSweepTest, "ValSerra.Gameplay.CollisionSweeps", VSTestFlags)
bool FVSCollisionSweepTest::RunTest(const FString& Parameters)
{
	// UE 5.6 : LoadMap ne renvoie rien ; on vérifie ensuite le monde ouvert.
	FAutomationEditorCommonUtils::LoadMap(TEXT("/Game/ValSerra/Maps/L_Exploration"));
	UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
	if (!TestNotNull(TEXT("monde éditeur"), World) || !World->GetMapName().Contains(TEXT("L_Exploration")))
	{
		AddError(TEXT("Impossible d'ouvrir L_Exploration dans l'éditeur."));
		return false;
	}

	FVector Start = FVector::ZeroVector;
	bool bHasStart = false;
	for (AActor* A : World->PersistentLevel->Actors)
	{
		if (const APlayerStart* PS = Cast<APlayerStart>(A))
		{
			Start = PS->GetActorLocation();
			bHasStart = true;
			break;
		}
	}
	if (!TestTrue(TEXT("PlayerStart trouvé"), bHasStart))
	{
		return false;
	}

	const FCollisionShape Capsule = FCollisionShape::MakeCapsule(26.f, 80.f);
	FCollisionQueryParams Params(SCENE_QUERY_STAT(VSCollisionTest), false);

	// 1. Le sol existe sous le point de départ.
	FHitResult Ground;
	const bool bGround = World->LineTraceSingleByChannel(Ground, Start, Start - FVector(0.f, 0.f, 600.f), ECC_Pawn, Params);
	TestTrue(TEXT("sol sous le PlayerStart"), bGround);

	// 2. Chaque façade bloque la capsule avant son centre.
	int32 Tested = 0;
	for (AActor* A : World->PersistentLevel->Actors)
	{
		if (!A || !A->ActorHasTag(TEXT("VSBuilding")))
		{
			continue;
		}
		FVector Target = A->GetComponentsBoundingBox().GetCenter();
		Target.Z = Start.Z;
		FHitResult Hit;
		const bool bHit = World->SweepSingleByChannel(Hit, Start, Target, FQuat::Identity, ECC_Pawn, Capsule, Params);
		TestTrue(FString::Printf(TEXT("la capsule est arrêtée en allant vers %s"), *A->GetActorNameOrLabel()), bHit && Hit.bBlockingHit);
		++Tested;
	}
	TestTrue(TEXT("au moins 3 façades testées"), Tested >= 3);
	return true;
}
#endif // WITH_EDITOR

#endif // WITH_DEV_AUTOMATION_TESTS
