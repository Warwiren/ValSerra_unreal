// Val'Serra HD-2D — héros d'exploration : capsule + CharacterMovement (collisions),
// rendu par un sprite pixel art orienté vers la caméra.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VSCoreLogic.h"
#include "VSHeroCharacter.generated.h"

class UVSSpriteComponent;
class UDecalComponent;

UCLASS()
class VALSERRAHD2D_API AVSHeroCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AVSHeroCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ValSerra")
	TObjectPtr<UVSSpriteComponent> Sprite;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ValSerra")
	TObjectPtr<UVSSpriteComponent> ShadowProxy;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ValSerra")
	TObjectPtr<UDecalComponent> BlobShadow;

	/** Double translucide du sprite, visible seulement là où le décor cache le héros (M_VSSpriteXRay). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ValSerra")
	TObjectPtr<UVSSpriteComponent> OcclusionGhost;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ValSerra")
	bool bUseShadowProxy = false;

	/** Affiche la silhouette du héros à travers les objets qui le masquent (-VSNoOcclusionGhost pour comparer). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ValSerra")
	bool bShowOcclusionGhost = true;

	UFUNCTION(BlueprintCallable, Category = "ValSerra")
	void SetOcclusionGhostEnabled(bool bEnabled);

	/** Vitesse en dessous de laquelle on joue l'attente. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ValSerra")
	float WalkAnimThreshold = 25.f;

	/** Entrée en espace écran : X = droite, Y = haut (s'éloigner de la caméra). */
	UFUNCTION(BlueprintCallable, Category = "ValSerra")
	void SetMoveInput(FVector2D ScreenInput);

	UFUNCTION(BlueprintCallable, Category = "ValSerra")
	void SetShadowProxyEnabled(bool bEnabled);

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Exposé pour les tests et le HUD. */
	VSLogic::FFacingState GetFacing() const { return Facing; }

private:
	float GetViewYaw() const;
	void UpdateAnimation();

	FVector2D MoveInput = FVector2D::ZeroVector;
	VSLogic::FFacingState Facing;
};
