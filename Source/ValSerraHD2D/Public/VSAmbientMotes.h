// Val'Serra HD-2D — poussières et pollens en suspension autour du héros (ambiance d'exploration).
//
// Petits points lumineux additifs (M_VSMote) qui dérivent lentement dans une boîte centrée sur le héros, comme
// la poussière dans un rayon de soleil des décors d'Octopath Traveler. Une seule instance de maillage par point
// (UInstancedStaticMeshComponent), tournée vers la caméra : aucun asset Niagara binaire à maintenir.
//
// Créé par la caméra d'exploration au lancement. Essais : -VSMotes=0 (aucun), -VSMotesCount=200,
// -VSMotesStrength=8, -VSMotesSize=9 (cm).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VSAmbientMotes.generated.h"

class UInstancedStaticMeshComponent;
class UMaterialInstanceDynamic;

UCLASS()
class VALSERRAHD2D_API AVSAmbientMotes : public AActor
{
	GENERATED_BODY()

public:
	AVSAmbientMotes();

	/** Crée les poussières si le matériau existe et si -VSMotes=0 n'est pas demandé. */
	static AVSAmbientMotes* SpawnFor(UWorld* World);

	UPROPERTY(VisibleAnywhere, Category = "Motes")
	TObjectPtr<UInstancedStaticMeshComponent> Motes;

	UPROPERTY(EditAnywhere, Category = "Motes")
	int32 Count = 200;

	/** Demi-taille de la boîte autour du héros (cm) ; hauteur de 20 à Height cm au-dessus du sol. */
	UPROPERTY(EditAnywhere, Category = "Motes")
	FVector2D HalfExtent = FVector2D(1600.f, 1600.f);

	UPROPERTY(EditAnywhere, Category = "Motes")
	float Height = 450.f;

	/** Diamètre d'un point (cm). */
	UPROPERTY(EditAnywhere, Category = "Motes")
	float Size = 9.f;

	UPROPERTY(EditAnywhere, Category = "Motes")
	FLinearColor Color = FLinearColor(1.f, 0.7f, 0.3f, 1.f);

	UPROPERTY(EditAnywhere, Category = "Motes")
	float Strength = 8.f;

	/** Vent moyen (cm/s) et amplitude des tourbillons. */
	UPROPERTY(EditAnywhere, Category = "Motes")
	FVector Wind = FVector(4.f, 10.f, 6.f);

	UPROPERTY(EditAnywhere, Category = "Motes")
	float Wander = 14.f;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	struct FMote
	{
		FVector Offset;   // position relative au centre de la boîte (au sol)
		float Phase = 0.f;
		float Scale = 1.f;
	};
	TArray<FMote> Data;
	TArray<FTransform> Transforms;
	FVector Center = FVector::ZeroVector;
	float Time = 0.f;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> MID;
};
