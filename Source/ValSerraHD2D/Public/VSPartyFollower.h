// Val'Serra HD-2D — compagnons d'exploration : le groupe marche en file derrière le héros.
//
// Comme dans les JRPG en 2D, chaque compagnon pose ses pieds dans les pas du meneur : il suit la piste
// mémorisée (VSLogic::FFollowTrail, testée hors moteur) à distance fixe, prend les mêmes virages et s'arrête
// quand le meneur s'arrête. Il n'a pas de collision : il ne passe que là où le héros est passé.
//
// Créés par le héros au lancement si la planche du compagnon est importée (ressource locale) :
// Ilya derrière Aren. -VSParty=1 : héros seul.
#pragma once

#include "CoreMinimal.h"
#include "VSCoreLogic.h"
#include "VSSpriteActor.h"
#include "VSPartyFollower.generated.h"

class ACharacter;

UCLASS()
class VALSERRAHD2D_API AVSPartyFollower : public AVSSpriteActor
{
	GENERATED_BODY()

public:
	AVSPartyFollower();

	/** Crée les compagnons derrière le héros ; renvoie leur nombre. */
	static int32 SpawnParty(ACharacter* Leader);

	/** Planches des compagnons du groupe, dans l'ordre de la file (vide si -VSParty=1 ou planche absente). */
	static TArray<FString> CompanionSheets();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Party")
	TObjectPtr<UVSSpriteComponent> OcclusionGhost;

	/** Planche du compagnon (même disposition que celle d'Aren : 8 x 6 cases de 64 px). */
	UPROPERTY(EditAnywhere, Category = "Party")
	FString SheetPath;

	/** Distance au meneur, le long de sa piste (cm). */
	UPROPERTY(EditAnywhere, Category = "Party")
	float FollowDistance = 95.f;

	UPROPERTY(EditAnywhere, Category = "Party")
	float WalkAnimThreshold = 25.f;

	/** À l'arrêt, pas de côté (cm) quand le compagnon se trouve dans l'axe de la caméra, caché par le meneur. */
	UPROPERTY(EditAnywhere, Category = "Party")
	float GatherSideStep = 65.f;

	UPROPERTY(Transient)
	TObjectPtr<ACharacter> Leader;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	VSLogic::FFacingState GetFacing() const { return Facing; }

private:
	FVector LeaderFeet() const;
	void ResetTrail();
	FVector ComputeGatherOffset(const FVector& TrailPos, const FVector& Feet) const;

	VSLogic::FFollowTrail Trail{8.f};
	VSLogic::FFacingState Facing;
	FVector LastLocation = FVector::ZeroVector;
	FVector GatherOffset = FVector::ZeroVector;
	float LeaderIdleTime = 0.f;
};
