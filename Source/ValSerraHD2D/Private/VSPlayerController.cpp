#include "VSPlayerController.h"

#include "ValSerraHD2D.h"
#include "VSBattleDirector.h"
#include "VSExplorationCamera.h"
#include "VSHeroCharacter.h"
#include "VSSpriteActor.h"
#include "VSSpriteComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedPlayerInput.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/PackageName.h"
#include "TimerManager.h"
#include "UObject/UObjectIterator.h"

AVSPlayerController::AVSPlayerController()
{
	bShowMouseCursor = false;
}

bool AVSPlayerController::IsBattleMode() const
{
	return BattleDirector != nullptr;
}

AVSBattleDirector* AVSPlayerController::GetBattleDirector() const
{
	return BattleDirector.Get();
}

UInputAction* AVSPlayerController::MakeAction(const TCHAR* Name, bool bAxis)
{
	UInputAction* Action = NewObject<UInputAction>(this, FName(Name));
	Action->ValueType = bAxis ? EInputActionValueType::Axis1D : EInputActionValueType::Boolean;
	// Une même touche sert au déplacement et à la navigation de menu : on ne consomme pas.
	Action->bConsumeInput = false;
	return Action;
}

void AVSPlayerController::MapKey(UInputAction* Action, const FKey& Key, bool bNegate)
{
	FEnhancedActionKeyMapping& M = Mapping->MapKey(Action, Key);
	if (bNegate)
	{
		M.Modifiers.Add(NewObject<UInputModifierNegate>(Mapping));
	}
}

void AVSPlayerController::BuildInputObjects()
{
	if (Mapping)
	{
		return;
	}
	Mapping = NewObject<UInputMappingContext>(this, TEXT("IMC_ValSerra"));

	IA_MoveX = MakeAction(TEXT("IA_MoveX"), true);
	IA_MoveY = MakeAction(TEXT("IA_MoveY"), true);
	IA_Confirm = MakeAction(TEXT("IA_Confirm"), false);
	IA_Cancel = MakeAction(TEXT("IA_Cancel"), false);
	IA_NavUp = MakeAction(TEXT("IA_NavUp"), false);
	IA_NavDown = MakeAction(TEXT("IA_NavDown"), false);
	IA_Battle = MakeAction(TEXT("IA_Battle"), false);
	IA_Debug1 = MakeAction(TEXT("IA_Debug1"), false);
	IA_Debug2 = MakeAction(TEXT("IA_Debug2"), false);
	IA_Debug3 = MakeAction(TEXT("IA_Debug3"), false);
	IA_Debug4 = MakeAction(TEXT("IA_Debug4"), false);
	IA_Debug5 = MakeAction(TEXT("IA_Debug5"), false);

	// Déplacements : QWERTY (WASD), AZERTY (ZQSD), flèches et stick gauche.
	MapKey(IA_MoveX, EKeys::D);
	MapKey(IA_MoveX, EKeys::Right);
	MapKey(IA_MoveX, EKeys::A, true);
	MapKey(IA_MoveX, EKeys::Q, true);
	MapKey(IA_MoveX, EKeys::Left, true);
	MapKey(IA_MoveX, EKeys::Gamepad_LeftX);

	MapKey(IA_MoveY, EKeys::W);
	MapKey(IA_MoveY, EKeys::Z);
	MapKey(IA_MoveY, EKeys::Up);
	MapKey(IA_MoveY, EKeys::S, true);
	MapKey(IA_MoveY, EKeys::Down, true);
	MapKey(IA_MoveY, EKeys::Gamepad_LeftY);

	MapKey(IA_Confirm, EKeys::SpaceBar);
	MapKey(IA_Confirm, EKeys::Enter);
	MapKey(IA_Confirm, EKeys::E);
	MapKey(IA_Confirm, EKeys::Gamepad_FaceButton_Bottom);

	MapKey(IA_Cancel, EKeys::BackSpace);
	MapKey(IA_Cancel, EKeys::Gamepad_FaceButton_Right);

	MapKey(IA_NavUp, EKeys::Up);
	MapKey(IA_NavUp, EKeys::W);
	MapKey(IA_NavUp, EKeys::Z);
	MapKey(IA_NavUp, EKeys::Gamepad_DPad_Up);
	MapKey(IA_NavDown, EKeys::Down);
	MapKey(IA_NavDown, EKeys::S);
	MapKey(IA_NavDown, EKeys::Gamepad_DPad_Down);

	MapKey(IA_Battle, EKeys::B);
	MapKey(IA_Battle, EKeys::Gamepad_Special_Right);

	MapKey(IA_Debug1, EKeys::One);
	MapKey(IA_Debug2, EKeys::Two);
	MapKey(IA_Debug3, EKeys::Three);
	MapKey(IA_Debug4, EKeys::Four);
	MapKey(IA_Debug5, EKeys::Five);
	MapKey(IA_Debug1, EKeys::NumPadOne);
	MapKey(IA_Debug2, EKeys::NumPadTwo);
	MapKey(IA_Debug3, EKeys::NumPadThree);
	MapKey(IA_Debug4, EKeys::NumPadFour);
	MapKey(IA_Debug5, EKeys::NumPadFive);
}

void AVSPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	BuildInputObjects();

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EIC)
	{
		UE_LOG(LogValSerra, Error, TEXT("InputComponent n'est pas un UEnhancedInputComponent : vérifier Config/DefaultInput.ini."));
		return;
	}
	EIC->BindAction(IA_Confirm, ETriggerEvent::Started, this, &AVSPlayerController::OnConfirm);
	EIC->BindAction(IA_Cancel, ETriggerEvent::Started, this, &AVSPlayerController::OnCancel);
	EIC->BindAction(IA_NavUp, ETriggerEvent::Started, this, &AVSPlayerController::OnNavUp);
	EIC->BindAction(IA_NavDown, ETriggerEvent::Started, this, &AVSPlayerController::OnNavDown);
	EIC->BindAction(IA_Battle, ETriggerEvent::Started, this, &AVSPlayerController::OnStartBattle);
	EIC->BindAction(IA_Debug1, ETriggerEvent::Started, this, &AVSPlayerController::OnToggleAA);
	EIC->BindAction(IA_Debug2, ETriggerEvent::Started, this, &AVSPlayerController::OnToggleDOF);
	EIC->BindAction(IA_Debug3, ETriggerEvent::Started, this, &AVSPlayerController::OnTogglePitchComp);
	EIC->BindAction(IA_Debug4, ETriggerEvent::Started, this, &AVSPlayerController::OnToggleShadowProxy);
	EIC->BindAction(IA_Debug5, ETriggerEvent::Started, this, &AVSPlayerController::OnToggleLumen);
}

void AVSPlayerController::BeginPlay()
{
	Super::BeginPlay();
	BuildInputObjects();
	bAutoPilot = IsLocalController() && FParse::Param(FCommandLine::Get(), TEXT("VSAutoPilot"));

	if (ULocalPlayer* LP = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Sub = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Sub->AddMappingContext(Mapping, 0);
		}
	}
	SetInputMode(FInputModeGameOnly());

	for (TActorIterator<AVSBattleDirector> It(GetWorld()); It; ++It)
	{
		BattleDirector = *It;
		break;
	}
	SetupViewTarget();

	if (PlayerCameraManager)
	{
		PlayerCameraManager->StartCameraFade(1.f, 0.f, 0.6f, FLinearColor::Black, false, false);
	}
}

void AVSPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	SetupViewTarget();
}

void AVSPlayerController::SetupViewTarget()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	if (BattleDirector)
	{
		SetViewTarget(BattleDirector);
		return;
	}
	if (!ExplorationCamera)
	{
		for (TActorIterator<AVSExplorationCamera> It(World); It; ++It)
		{
			ExplorationCamera = *It;
			break;
		}
	}
	if (!ExplorationCamera && GetPawn())
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		ExplorationCamera = World->SpawnActor<AVSExplorationCamera>(GetPawn()->GetActorLocation(), FRotator::ZeroRotator, Params);
		if (ExplorationCamera)
		{
			ExplorationCamera->bClampToBounds = false;
		}
		UE_LOG(LogValSerra, Warning, TEXT("Aucune AVSExplorationCamera dans le niveau : caméra par défaut créée."));
	}
	if (ExplorationCamera)
	{
		if (GetPawn())
		{
			ExplorationCamera->SetFollowTarget(GetPawn());
		}
		SetViewTarget(ExplorationCamera);
	}
}

void AVSPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	if (bAutoPilot)
	{
		TickAutoPilot();
	}

	AVSHeroCharacter* Hero = Cast<AVSHeroCharacter>(GetPawn());
	if (!Hero)
	{
		return;
	}
	FVector2D Move = FVector2D::ZeroVector;
	if (!bTravelling && !IsBattleMode())
	{
		if (const UEnhancedPlayerInput* EPI = Cast<UEnhancedPlayerInput>(PlayerInput))
		{
			Move.X = EPI->GetActionValue(IA_MoveX).Get<float>();
			Move.Y = EPI->GetActionValue(IA_MoveY).Get<float>();
		}
		if (bAutoPilot)
		{
			// Le pilote automatique ignore les entrées physiques (clavier, manette) : mesures reproductibles.
			Move = AutoMove;
		}
	}
	Hero->SetMoveInput(Move);
}

static FString CurrentMapPackage(const UWorld* World)
{
	return World ? UWorld::RemovePIEPrefix(World->GetOutermost()->GetName()) : FString();
}

void AVSPlayerController::TravelToBattle(FName DefaultBattleMap, float FadeSeconds)
{
	const FString Current = CurrentMapPackage(GetWorld());
	const FString Local = Current + TEXT("_Battle");
	const bool bLocal = !Current.IsEmpty() && FPackageName::DoesPackageExist(Local);
	const FName Target = bLocal ? FName(*Local) : DefaultBattleMap;
	UE_LOG(LogValSerra, Log, TEXT("Combat : %s (retour %s)"), *Target.ToString(), *Current);
	TravelToMap(Target, FadeSeconds, Current.IsEmpty() ? FString() : TEXT("VSReturn=") + Current);
}

FString AVSPlayerController::GetReturnMap(const UObject* WorldContext)
{
	const UWorld* World = WorldContext ? WorldContext->GetWorld() : nullptr;
	if (!World)
	{
		return FString();
	}
	const FString Option = World->URL.GetOption(TEXT("VSReturn="), TEXT(""));
	if (!Option.IsEmpty() && FPackageName::DoesPackageExist(Option))
	{
		return Option;
	}
	const FString Current = CurrentMapPackage(World);
	if (Current.EndsWith(TEXT("_Battle")))
	{
		const FString Origin = Current.LeftChop(7);
		if (FPackageName::DoesPackageExist(Origin))
		{
			return Origin;
		}
	}
	return FString();
}

void AVSPlayerController::TravelToMap(FName MapName, float FadeSeconds, const FString& Options)
{
	if (bTravelling)
	{
		return;
	}
	bTravelling = true;
	UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
	if (PlayerCameraManager)
	{
		PlayerCameraManager->StartCameraFade(0.f, 1.f, FadeSeconds, FLinearColor::Black, false, true);
	}
	FTimerHandle Handle;
	FTimerDelegate Delegate = FTimerDelegate::CreateWeakLambda(this, [this, MapName, Options]()
	{
		UGameplayStatics::OpenLevel(this, MapName, true, Options);
	});
	GetWorldTimerManager().SetTimer(Handle, Delegate, FMath::Max(FadeSeconds, 0.01f), false);
}

void AVSPlayerController::OnConfirm()
{
	if (BattleDirector)
	{
		BattleDirector->Confirm();
	}
}

void AVSPlayerController::OnCancel()
{
	if (BattleDirector)
	{
		BattleDirector->Cancel();
	}
}

void AVSPlayerController::OnNavUp()
{
	if (BattleDirector)
	{
		BattleDirector->MoveCursor(-1);
	}
}

void AVSPlayerController::OnNavDown()
{
	if (BattleDirector)
	{
		BattleDirector->MoveCursor(1);
	}
}

void AVSPlayerController::OnStartBattle()
{
	if (!BattleDirector)
	{
		TravelToBattle(BattleMapName);
	}
}

void AVSPlayerController::OnToggleAA()
{
	static const int32 Methods[] = {0, 1, 2, 4};
	AAIndex = (AAIndex + 1) % 4;
	ConsoleCommand(FString::Printf(TEXT("r.AntiAliasingMethod %d"), Methods[AAIndex]));
}

void AVSPlayerController::OnToggleDOF()
{
	bDOF = !bDOF;
	if (ExplorationCamera)
	{
		ExplorationCamera->SetDOFEnabled(bDOF);
	}
	if (BattleDirector)
	{
		BattleDirector->SetDOFEnabled(bDOF);
	}
}

void AVSPlayerController::OnTogglePitchComp()
{
	bPitchComp = !bPitchComp;
	UWorld* World = GetWorld();
	for (TObjectIterator<UVSSpriteComponent> It; It; ++It)
	{
		if (It->GetWorld() == World && It->FacingMode == EVSSpriteFacingMode::FaceCamera)
		{
			It->bCompensateCameraPitch = bPitchComp;
			It->RebuildQuad();
		}
	}
}

void AVSPlayerController::OnToggleShadowProxy()
{
	bShadowProxy = !bShadowProxy;
	for (TActorIterator<AVSHeroCharacter> It(GetWorld()); It; ++It)
	{
		It->SetShadowProxyEnabled(bShadowProxy);
	}
	for (TActorIterator<AVSSpriteActor> It(GetWorld()); It; ++It)
	{
		It->SetShadowProxyEnabled(bShadowProxy);
	}
}

void AVSPlayerController::OnToggleLumen()
{
	bLumen = !bLumen;
	ConsoleCommand(FString::Printf(TEXT("r.DynamicGlobalIlluminationMethod %d"), bLumen ? 1 : 0));
}

FString AVSPlayerController::GetDebugStatus() const
{
	static const TCHAR* AANames[] = {TEXT("aucun"), TEXT("FXAA"), TEXT("TAA"), TEXT("TSR")};
	return FString::Printf(TEXT("[1] AA : %s   [2] Profondeur de champ : %s   [3] Compensation plongée : %s   [4] Ombre silhouette : %s   [5] Lumen GI : %s"),
		AANames[AAIndex],
		bDOF ? TEXT("oui") : TEXT("non"),
		bPitchComp ? TEXT("oui") : TEXT("non"),
		bShadowProxy ? TEXT("oui") : TEXT("non"),
		bLumen ? TEXT("oui") : TEXT("non"));
}
