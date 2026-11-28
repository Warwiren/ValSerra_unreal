// Val'Serra HD-2D — composant de sprite pixel art pour un monde 3D.
//
// Choix technique : plutôt que Paper2D (UPaperFlipbookComponent), le sprite est un
// quad construit en C++ (UProceduralMeshComponent) avec un matériau maison
// (M_VSSprite) qui découpe une planche de sprites par paramètre « Frame ».
// Avantages évalués :
//   - matériau éclairé (Lumen, ombres reçues), filtrage Nearest, pas d'atlas Paper2D ;
//   - une seule texture par personnage, animations décrites en données ;
//   - aucune dépendance à des assets .uasset générés pour Paper2D (flipbooks).
#pragma once

#include "CoreMinimal.h"
#include "ProceduralMeshComponent.h"
#include "VSSpriteComponent.generated.h"

class UMaterialInstanceDynamic;
class UMaterialInterface;
class UTexture2D;

USTRUCT(BlueprintType)
struct FVSSpriteAnimDef
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite")
	int32 Row = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite")
	int32 FirstColumn = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite", meta = (ClampMin = "1"))
	int32 NumFrames = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite", meta = (ClampMin = "0"))
	float FramesPerSecond = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite")
	bool bLoop = true;

	FVSSpriteAnimDef() = default;
	FVSSpriteAnimDef(int32 InRow, int32 InFirst, int32 InNum, float InFps, bool bInLoop)
		: Row(InRow), FirstColumn(InFirst), NumFrames(InNum), FramesPerSecond(InFps), bLoop(bInLoop)
	{
	}
};

UENUM(BlueprintType)
enum class EVSSpriteFacingMode : uint8
{
	/** Reste vertical et se tourne vers la caméra (lacet seulement). */
	FaceCamera,
	/** Reste vertical et se tourne perpendiculairement au soleil : sert de « silhouette d'ombre ». */
	FaceLight,
	/** Orientation libre (celle de l'acteur). */
	Fixed
};

UCLASS(ClassGroup = (ValSerra), meta = (BlueprintSpawnableComponent))
class VALSERRAHD2D_API UVSSpriteComponent : public UProceduralMeshComponent
{
	GENERATED_BODY()

public:
	UVSSpriteComponent(const FObjectInitializer& ObjectInitializer);

	// --- Planche ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sprite|Sheet")
	TSoftObjectPtr<UTexture2D> SpriteSheet;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sprite|Sheet")
	TSoftObjectPtr<UMaterialInterface> SpriteMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sprite|Sheet", meta = (ClampMin = "1"))
	int32 Columns = 8;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sprite|Sheet", meta = (ClampMin = "1"))
	int32 Rows = 8;

	/** Taille d'une cellule en pixels. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sprite|Sheet")
	FIntPoint FramePixels = FIntPoint(48, 48);

	/** Pixel de la cellule posé sur le point d'ancrage (les pieds). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sprite|Sheet")
	FVector2D PivotPixels = FVector2D(24.f, 46.f);

	/** Taille d'un pixel de sprite dans le monde, en cm. 4 cm => héros d'environ 1,60 m pour 40 px. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sprite|Sheet", meta = (ClampMin = "0.1"))
	float PixelSizeCm = 4.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite|Animation")
	TMap<FName, FVSSpriteAnimDef> Animations;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite|Animation")
	FName DefaultAnimation = TEXT("idle_down");

	// --- Orientation ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite|Orientation")
	EVSSpriteFacingMode FacingMode = EVSSpriteFacingMode::FaceCamera;

	/**
	 * Compense la plongée de la caméra en étirant verticalement le quad (1/cos(tangage)),
	 * pour que les pixels restent carrés à l'écran malgré le sprite vertical.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite|Orientation")
	bool bCompensateCameraPitch = true;

	/** Lacet du soleil (degrés), utilisé en mode FaceLight. Rempli automatiquement si une DirectionalLight existe. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite|Orientation")
	float LightYaw = 0.f;

	/** Si défini, ce composant recopie l'image et le miroir du sprite « meneur » (silhouette d'ombre). */
	UPROPERTY(Transient, BlueprintReadWrite, Category = "Sprite|Orientation")
	TObjectPtr<UVSSpriteComponent> Leader;

	// --- Rendu ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite|Render", meta = (ClampMin = "0", ClampMax = "1"))
	float AmbientFloor = 0.12f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite|Render")
	FLinearColor Tint = FLinearColor::White;

	/** Multiplicateur d'émissif (utile pour les effets additifs). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite|Render")
	float EmissiveBoost = 0.f;

	// --- API ---
	UFUNCTION(BlueprintCallable, Category = "Sprite")
	void PlayAnimation(FName Name, bool bRestart = false);

	UFUNCTION(BlueprintCallable, Category = "Sprite")
	void SetFlipX(bool bInFlip);

	UFUNCTION(BlueprintPure, Category = "Sprite")
	bool GetFlipX() const { return bFlipX; }

	UFUNCTION(BlueprintPure, Category = "Sprite")
	FName GetCurrentAnimation() const { return CurrentAnim; }

	UFUNCTION(BlueprintPure, Category = "Sprite")
	bool IsAnimationFinished() const;

	UFUNCTION(BlueprintPure, Category = "Sprite")
	int32 GetCurrentSheetFrame() const { return CurrentFrame; }

	/** Flash (impact) : 0 = aucun, 1 = couleur pleine. */
	UFUNCTION(BlueprintCallable, Category = "Sprite")
	void SetFlash(float Amount, FLinearColor Color = FLinearColor::White);

	UFUNCTION(BlueprintCallable, Category = "Sprite")
	void SetOpacity(float InOpacity);

	UFUNCTION(BlueprintCallable, Category = "Sprite")
	void SetTint(FLinearColor InTint);

	UFUNCTION(BlueprintCallable, Category = "Sprite")
	void RebuildQuad();

	/** Largeur/hauteur du quad dans le monde (cm), après compensation. */
	FVector2D GetWorldSize() const;

	virtual void OnRegister() override;
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:
	void EnsureMaterial();
	void UpdateFrame();
	void UpdateOrientation();
	float ComputePitchScale() const;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> MID;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> LoadedBaseMaterial;

	FName CurrentAnim;
	float AnimTime = 0.f;
	int32 CurrentFrame = 0;
	bool bFlipX = false;
	float BuiltPitchScale = -1.f;
};
