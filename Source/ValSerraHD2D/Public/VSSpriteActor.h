// Val'Serra HD-2D — acteur générique portant un sprite (PNJ, ennemis, combattants).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VSSpriteActor.generated.h"

class UVSSpriteComponent;
class UDecalComponent;

// Les sous-classes configurent la planche dans leur constructeur (VSSpriteLibrary).
UCLASS(Abstract)
class VALSERRAHD2D_API AVSSpriteActor : public AActor
{
	GENERATED_BODY()

public:
	AVSSpriteActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ValSerra")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ValSerra")
	TObjectPtr<UVSSpriteComponent> Sprite;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ValSerra")
	TObjectPtr<UVSSpriteComponent> ShadowProxy;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ValSerra")
	TObjectPtr<UDecalComponent> BlobShadow;

	/** true : l'ombre portée vient d'une silhouette tournée vers le soleil ; false : du sprite lui-même. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ValSerra")
	bool bUseShadowProxy = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ValSerra")
	float BlobShadowRadius = 34.f;

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "ValSerra")
	void SetShadowProxyEnabled(bool bEnabled);
};
