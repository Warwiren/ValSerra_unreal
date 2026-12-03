// Val'Serra HD-2D — caméra d'exploration placée dans le niveau (éditable).
//
// L'acteur matérialise le point de visée : en le déplaçant dans l'éditeur on règle
// le cadrage initial. Le suivi est « contrôlé » : zone morte, amortissement et
// limites (boîte Bounds) pour que le cadre reste composé et ne montre jamais le vide.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VSLook.h"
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

	/** Plongée (négatif = vers le bas). Laboratoire : 28° par défaut, à comparer de 20° à 40°. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing", meta = (ClampMin = "-80", ClampMax = "0"))
	float Pitch = -28.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing")
	float Yaw = 0.f;

	/** Distance au point de visée (cm). Longue focale + grande distance = perspective écrasée « maquette ». */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing", meta = (ClampMin = "100"))
	float Distance = 5000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing", meta = (ClampMin = "5", ClampMax = "90"))
	float FieldOfView = 26.f;

	/** Hauteur du point de visée au-dessus des pieds du héros. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Framing")
	float FocusHeight = 330.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Follow")
	FVector2D DeadZone = FVector2D(90.f, 60.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Follow", meta = (ClampMin = "0"))
	float FollowSpeed = 4.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Follow")
	bool bClampToBounds = true;

	// --- Profondeur de champ « tilt-shift » ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|DOF")
	bool bEnableDepthOfField = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|DOF", meta = (ClampMin = "0.7"))
	float DepthOfFieldFstop = 1.2f;

	/** Capteur large = focale virtuelle longue = flou plus marqué hors du plan net. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|DOF", meta = (ClampMin = "1"))
	float DepthOfFieldSensorWidth = 140.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|DOF")
	float DepthOfFieldFocusOffset = 0.f;

	/** Étalonnage de l'image (voir VSLook.h), modifiable à l'essai par -VSLook="...". */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Look")
	FVSLook Look;

	/** Applique un étalonnage à la caméra (essais du pilote automatique, réglages en jeu). */
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetLook(const FVSLook& NewLook);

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
