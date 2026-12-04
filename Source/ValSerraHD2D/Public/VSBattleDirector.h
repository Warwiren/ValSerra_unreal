// Val'Serra HD-2D — mise en scène d'une rencontre : le groupe (1 à 3 héros) contre un adversaire.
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
class UTexture2D;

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

	/** Meneur du groupe (Aren), placé dans le niveau. */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Battle")
	TObjectPtr<AVSBattleCombatant> Hero;

	/** Place de la compagne ajoutée au lancement, par rapport au meneur (cm ; +X s'éloigne de la caméra, +Y vers la droite). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle")
	FVector CompanionOffset = FVector(130.f, 120.f, 0.f);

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

	// --- Victoire : gros plan sur le héros, puis portrait et réplique (façon Epic Seven) ---
	/** Durée du rapprochement de la caméra (s). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Victory")
	float VictoryCloseUpTime = 0.6f;

	/** Champ de vision du gros plan, en fraction de celui du combat. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Victory")
	float VictoryCloseUpFOVScale = 0.55f;

	/** Place du héros dans la largeur de l'écran pendant le gros plan (0 = bord gauche, 1 = bord droit) :
	 *  à droite, pour laisser la gauche au portrait. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Victory")
	float VictoryHeroScreenX = 0.7f;

	/** Hauteur visée sur le héros (cm au-dessus des pieds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Victory")
	float VictoryHeroFocusHeight = 95.f;

	/** Arrivée du portrait après le début de la victoire (s). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Victory")
	float VictoryPortraitDelay = 1.1f;

	/** Petit saut du héros pendant le cri de victoire (cm) et son moment (s). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Victory")
	float VictoryHopHeight = 14.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Victory")
	float VictoryHopStart = 0.38f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle|Victory")
	float VictoryHopDuration = 0.3f;

	/** Nom et réplique affichés à la victoire : ceux du héros qui a porté le coup final (rempli à la victoire). */
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Battle|Victory")
	FText VictorySpeaker;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Battle|Victory")
	FText VictoryLine;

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
	/** Meneur du groupe (héros 0). */
	AVSBattleCombatant* GetHero() const;
	AVSBattleCombatant* GetEnemy() const;
	int32 GetNumHeroes() const { return Party.Num(); }
	AVSBattleCombatant* GetHeroAt(int32 Index) const { return Party.IsValidIndex(Index) ? Party[Index].Get() : nullptr; }
	/** Héros qui reçoit l'ordre ou qui frappe. */
	AVSBattleCombatant* GetActiveHero() const { return GetHeroAt(Logic.GetActiveHero()); }
	/** Héros visé par l'ennemi (annoncé pendant les ordres). */
	AVSBattleCombatant* GetTargetHero() const { return GetHeroAt(Logic.GetEnemyTarget()); }
	/** Nom d'un acteur de la frise des tours (VSLogic::FBattleLogic::GetTurnOrder). */
	FText GetActorName(int32 Actor) const;
	/** Portrait de victoire chargé (nul si la texture locale est absente). */
	UTexture2D* GetVictoryPortrait() const { return LoadedVictoryPortrait; }
	/** Apparition du portrait, 0 à 1 (0 hors victoire). */
	float GetVictoryPortraitAlpha() const;
	/** Temps écoulé depuis l'arrivée du portrait (s), pour l'affichage progressif de la réplique. */
	float GetVictoryPortraitTime() const;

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

	void SpawnCompanions();
	void ResetPartyPoses();
	AVSBattleCombatant* GetFinisher() const { return GetHeroAt(Logic.GetLastStriker()); }

	VSLogic::FBattleLogic Logic;
	int32 MenuIndex = 0;

	UPROPERTY(Transient)
	TArray<TObjectPtr<AVSBattleCombatant>> Party;
	TArray<FVSDamagePopup> Popups;

	float HitStopEndRealTime = -1.f;
	float ShakeStrength = 0.f;
	float LastRealTime = 0.f;
	float VictoryClock = 0.f;

	UPROPERTY(Transient)
	TObjectPtr<UTexture2D> LoadedVictoryPortrait;
	bool bDOF = true;
	bool bLeaving = false;
};
