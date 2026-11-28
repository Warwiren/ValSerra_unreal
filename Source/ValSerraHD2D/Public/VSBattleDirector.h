// Val'Serra HD-2D — mise en scène d'une rencontre démonstrative.
//
// Le directeur ne contient aucune règle RPG : il lit l'automate VSLogic::FBattleLogic
// (testé hors moteur) et traduit chaque phase en mouvements, animations, caméra,
// arrêt sur image (hit-stop), tremblement et effets d'impact.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VSCoreLogic.h"
#include "VSBattleDirector.generated.h"

class UCameraComponent;
class AVSBattleCombatant;
class AVSImpactEffect;

struct FVSDamagePopup
{
	FVector WorldLocation = FVector::ZeroVector;
	int32 Amount = 0;
	float Age = 0.f;
	bool bOnHero = false;
};

UCLASS()
class VALSERRAHD2D_API AVSBattleDirector : public AActor
{
	GENERATED_BODY()

public:
	AVSBattleDirector();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Battle")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Battle")
	TObjectPtr<UCameraComponent> BattleCamera;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Battle")
	TObjectPtr<AVSBattleCombatant> Hero;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Battle")
	TObjectPtr<AVSBattleCombatant> Enemy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle")
	FName ExplorationMapName = TEXT("L_Exploration");

	// --- Cadrage ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Camera")
	float CameraPitch = -12.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Camera")
	float CameraYaw = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Camera")
	float CameraDistance = 2600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Camera")
	float CameraFieldOfView = 30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Camera")
	FVector FocusOffset = FVector(0.f, 0.f, 160.f);

	/** Rapprochement de la caméra vers la cible pendant une frappe (0..1). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Camera")
	float StrikePushIn = 0.28f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Camera")
	float DepthOfFieldFstop = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Camera")
	float DepthOfFieldSensorWidth = 120.f;

	// --- Sensations d'impact ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Feel")
	float StrikeDistance = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Feel")
	float AdvanceArcHeight = 40.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Feel")
	float HitStopSeconds = 0.075f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Feel")
	float HitStopDilation = 0.02f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Feel")
	float ShakeAmplitude = 9.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Feel")
	float ImpactLightCandelas = 120.f; // échelle de la scène : soleil 6 lux, lanternes 40 cd

	// --- API pour le contrôleur et le HUD ---
	void Confirm();
	void Cancel();
	void MoveCursor(int32 Delta);
	void SetDOFEnabled(bool bEnabled);

	const VSLogic::FBattleLogic& GetLogic() const { return Logic; }
	int32 GetMenuIndex() const { return MenuIndex; }
	const TArray<FVSDamagePopup>& GetPopups() const { return Popups; }
	FText GetBannerText() const;
	FText GetHintText() const;
	static TArray<FText> GetCommandLabels();
	AVSBattleCombatant* GetHero() const;
	AVSBattleCombatant* GetEnemy() const;

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void OnPhaseEntered(VSLogic::EBattlePhase Phase);
	void HandleEvents(uint32 Events);
	void UpdateCombatants();
	void UpdateCamera(float RealDelta);
	void SpawnImpact(FName Anim, const FVector& Location, const FLinearColor& Color, float Scale, float Intensity);
	void StartHitStop(float Seconds);
	void AddShake(float Strength);

	VSLogic::FBattleLogic Logic;
	int32 MenuIndex = 0;
	TArray<FVSDamagePopup> Popups;

	float HitStopEndRealTime = -1.f;
	float ShakeStrength = 0.f;
	float LastRealTime = 0.f;
	float VictoryClock = 0.f;
	bool bDOF = true;
	bool bLeaving = false;
};
