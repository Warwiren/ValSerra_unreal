// Val'Serra HD-2D — caméra d'exploration placée dans le niveau (éditable).
//
// L'acteur matérialise le point de visée : en le déplaçant dans l'éditeur on règle
// le cadrage initial. Le suivi est « contrôlé » : zone morte, amortissement et
// limites (boîte Bounds) pour que le cadre reste composé et ne montre jamais le vide.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VSExplorationCamera.generated.h"

class UCameraComponent;
class UBoxComponent;

UCLASS()
class VALSERRAHD2D_API AVSExplorationCamera : public AActor
{
	GENERATED_BODY()

public:
	AVSExplorationCamera();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> Camera;

	/** Le point de visée est maintenu dans cette boîte (vue de dessus). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UBoxComponent> FocusBounds;

	/** Plongée (négatif = vers le bas). Laboratoire : 30° par défaut, à comparer de 20° à 40°. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing", meta = (ClampMin = "-80", ClampMax = "0"))
	float Pitch = -30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing")
	float Yaw = 0.f;

	/** Distance au point de visée (cm). Longue focale + grande distance = perspective écrasée « maquette ». */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing", meta = (ClampMin = "100"))
	float Distance = 3400.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing", meta = (ClampMin = "5", ClampMax = "90"))
	float FieldOfView = 24.f;

	/** Hauteur du point de visée au-dessus des pieds du héros. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing")
	float FocusHeight = 110.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Follow")
	FVector2D DeadZone = FVector2D(90.f, 60.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Follow", meta = (ClampMin = "0"))
	float FollowSpeed = 4.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Follow")
	bool bClampToBounds = true;

	// --- Profondeur de champ « tilt-shift » ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|DOF")
	bool bEnableDOF = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|DOF", meta = (ClampMin = "0.7"))
	float DOFFstop = 1.4f;

	/** Capteur large = focale virtuelle longue = flou plus marqué hors du plan net. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|DOF", meta = (ClampMin = "1"))
	float DOFSensorWidthMM = 140.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|DOF")
	float DOFFocusOffset = 0.f;

	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetFollowTarget(AActor* Target);

	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetDOFEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SnapToTarget();

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	void ApplyFraming();
	FVector ClampFocus(const FVector& InFocus) const;

	UPROPERTY(Transient)
	TObjectPtr<AActor> FollowTarget;

	FVector Focus = FVector::ZeroVector;
};
