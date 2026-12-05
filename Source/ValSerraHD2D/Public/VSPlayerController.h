// Val'Serra HD-2D — contrôleur unique (exploration + combat).
//
// Les actions Enhanced Input sont créées en C++ à l'exécution : aucun asset
// InputAction/InputMappingContext binaire n'est nécessaire pour ce laboratoire.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "VSPlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
class AVSBattleDirector;
class AVSExplorationCamera;

UCLASS()
class VALSERRAHD2D_API AVSPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AVSPlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void PlayerTick(float DeltaTime) override;
	virtual void OnPossess(APawn* InPawn) override;

	UFUNCTION(BlueprintCallable, Category = "ValSerra")
	void TravelToMap(FName MapName, float FadeSeconds = 0.45f, const FString& Options = TEXT(""));

	/**
	 * Lance le combat depuis l'exploration : carte <carte courante>_Battle si elle existe (le combat dans le décor de
	 * l'exploration, Scripts/Unreal/vs_village_battle.py), sinon DefaultBattleMap. La carte d'origine passe en option
	 * d'URL (VSReturn=) pour le retour.
	 */
	void TravelToBattle(FName DefaultBattleMap, float FadeSeconds = 0.45f);

	/** Carte où revenir après un combat (option VSReturn=, sinon la carte courante sans « _Battle ») ; vide sinon. */
	static FString GetReturnMap(const UObject* WorldContext);

	/** État des bascules de comparaison (affichées par le HUD). */
	FString GetDebugStatus() const;

	bool IsBattleMode() const;
	AVSBattleDirector* GetBattleDirector() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ValSerra")
	FName BattleMapName = TEXT("L_Battle");

private:
	void BuildInputObjects();
	UInputAction* MakeAction(const TCHAR* Name, bool bAxis);
	void MapKey(UInputAction* Action, const FKey& Key, bool bNegate = false);

	void OnConfirm();
	void OnCancel();
	void OnNavUp();
	void OnNavDown();
	void OnStartBattle();
	void OnToggleAA();
	void OnToggleDOF();
	void OnTogglePitchComp();
	void OnToggleShadowProxy();
	void OnToggleLumen();

	void SetupViewTarget();

	// --- Pilote automatique de vérification (ligne de commande -VSAutoPilot, voir VSAutoPilot.cpp) ---
	void TickAutoPilot();
	void AutoShot(const FString& Name);
	void AutoLog(const FString& Line);
	void AutoFinish(bool bSuccess);
	bool bAutoPilot = false;
	double AutoStartTime = -1.0;
	int32 AutoStep = 0;
	FVector2D AutoMove = FVector2D::ZeroVector;
	FVector AutoMoveStart = FVector::ZeroVector;
	double AutoMoveStartTime = 0.0;
	int32 AutoLastPhase = -1; // phase + héros actif + round : un nouvel ordre est détecté même sans changement de phase
	int32 AutoTurn = 0;       // ordres donnés à Aren (héros 0)
	int32 AutoCompanionCmds = 0;
	bool bAutoHurtDone = false;    // coup reçu d'Aren capturé
	bool bAutoGuardDone = false;   // parade d'Aren capturée
	bool bAutoCaptureEnemy = false; // la frappe ennemie en cours est capturée
	bool bAutoCaptureGuard = false; // ... et c'est la parade

	UPROPERTY(Transient) TObjectPtr<UInputMappingContext> Mapping;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_MoveX;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_MoveY;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_Confirm;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_Cancel;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_NavUp;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_NavDown;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_Battle;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_Debug1;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_Debug2;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_Debug3;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_Debug4;
	UPROPERTY(Transient) TObjectPtr<UInputAction> IA_Debug5;

	UPROPERTY(Transient) TObjectPtr<AVSBattleDirector> BattleDirector;
	UPROPERTY(Transient) TObjectPtr<AVSExplorationCamera> ExplorationCamera;

	int32 AAIndex = 3; // 0 aucun, 1 FXAA, 2 TAA, 3 TSR
	bool bDOF = true;
	bool bPitchComp = true;
	bool bShadowProxy = false;
	bool bLumen = true;
	bool bTravelling = false;
};
