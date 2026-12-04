// Val'Serra HD-2D — acteurs de la démonstration de combat et de l'exploration.
#pragma once

#include "CoreMinimal.h"
#include "VSSpriteActor.h"
#include "VSBattleActors.generated.h"

class UBoxComponent;
class UPointLightComponent;
class UTexture2D;

UENUM(BlueprintType)
enum class EVSCombatRole : uint8
{
	Hero,
	Enemy
};

/** Combattant placé dans L_Battle (positions éditables dans le niveau). */
UCLASS(Abstract)
class VALSERRAHD2D_API AVSBattleCombatant : public AVSSpriteActor
{
	GENERATED_BODY()

public:
	AVSBattleCombatant();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	EVSCombatRole CombatRole = EVSCombatRole::Enemy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	int32 MaxHP = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	int32 Attack = 34;

	/** Ordre des tours : le plus rapide agit d'abord (VSLogic::FBattleLogic). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	int32 Speed = 10;

	/** Attaque à distance (pistolet) : tire depuis sa place au lieu de bondir vers l'ennemi. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bRanged = false;

	/** Héros : planche de combat d'Aren (T_Aren_Battle_96) appliquée au lancement. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bUseHeroBattleSheet = false;

	/** Portrait et réplique de victoire, quand ce combattant porte le coup final (CONCEPTION_COMBAT.md § 1). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TSoftObjectPtr<UTexture2D> VictoryPortrait;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	FText VictoryLine;

	/** true : le sprite (dessiné vers la droite) est retourné pour regarder à gauche. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bFaceLeft = false;

	/** Hauteur (cm) du point d'impact au-dessus des pieds. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float HitHeight = 80.f;

	FVector GetHomeLocation() const { return HomeLocation; }
	FVector GetHitPoint() const;

	/** Position « logique » imposée par le directeur ; les décalages visuels s'y ajoutent. */
	void SetBattleLocation(const FVector& Location);
	void AddKnockback(const FVector& Impulse);
	void Flash(const FLinearColor& Color, float Strength = 1.f);
	void PlayAnim(FName Name, bool bRestart = false);
	void SetDissolve(float Opacity);

	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	FVector HomeLocation = FVector::ZeroVector;
	FVector BattleLocation = FVector::ZeroVector;
	FVector KnockOffset = FVector::ZeroVector;
	FVector KnockVelocity = FVector::ZeroVector;
	FLinearColor FlashColor = FLinearColor::White;
	float FlashValue = 0.f;
	float ShakeTime = 0.f;
};

UCLASS()
class VALSERRAHD2D_API AVSHeroCombatant : public AVSBattleCombatant
{
	GENERATED_BODY()
public:
	AVSHeroCombatant();
};

/**
 * Compagne du groupe (Ilya), ajoutée par le directeur à côté du héros si sa planche locale existe.
 * En attendant ses sprites de combat (BRIEF_GENERATION_ILYA.md, lot 5), elle utilise sa planche d'exploration :
 * attente de profil pour toutes les poses ; elle tire de loin, sans bondir.
 */
UCLASS()
class VALSERRAHD2D_API AVSCompanionCombatant : public AVSBattleCombatant
{
	GENERATED_BODY()
public:
	AVSCompanionCombatant();
	virtual void BeginPlay() override;
};

UCLASS()
class VALSERRAHD2D_API AVSRonceuxCombatant : public AVSBattleCombatant
{
	GENERATED_BODY()
public:
	AVSRonceuxCombatant();
};

/** Ennemi visible dans l'exploration : son contact déclenche la rencontre. */
UCLASS()
class VALSERRAHD2D_API AVSEncounterActor : public AVSSpriteActor
{
	GENERATED_BODY()

public:
	AVSEncounterActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Encounter")
	TObjectPtr<UBoxComponent> Trigger;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Encounter")
	FName BattleMapName = TEXT("L_Battle");

	/** Petite ronde de va-et-vient (cm) pour que l'ennemi semble vivant. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Encounter")
	float PatrolAmplitude = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Encounter")
	float PatrolPeriod = 5.f;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	UFUNCTION()
	void OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	FVector Origin = FVector::ZeroVector;
	float Clock = 0.f;
	bool bTriggered = false;
};

/** Effet d'impact : sprite additif + éclair lumineux, détruit à la fin de l'animation. */
UCLASS()
class VALSERRAHD2D_API AVSImpactEffect : public AActor
{
	GENERATED_BODY()

public:
	AVSImpactEffect();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FX")
	TObjectPtr<UVSSpriteComponent> Sprite;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FX")
	TObjectPtr<UPointLightComponent> FlashLight;

	void Init(FName Anim, const FLinearColor& Color, float Scale, float LightIntensity);

	virtual void Tick(float DeltaSeconds) override;

private:
	float Age = 0.f;
	float PeakIntensity = 0.f;
	float LightDuration = 0.25f;
};
