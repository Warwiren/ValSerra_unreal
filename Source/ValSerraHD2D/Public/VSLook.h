// Val'Serra HD-2D — étalonnage de l'image (« look »), commun à toutes les cartes.
//
// L'étalonnage est porté par la caméra du jeu (exploration et combat), pas par les niveaux :
// il est versionné et identique partout, y compris sur un décor de pack. L'éclairage (soleil,
// ciel, brume) reste dans les niveaux ; les options d'essai ci-dessous permettent de le modifier
// à l'exécution pour comparer, sans toucher aux cartes.
//
// Essai en ligne de commande :  -VSLook="exp=-0.5,sat=1.05,sun=255:240:220,fog=200:215:235"
//   Étalonnage : exp (compensation, IL), auto=1 (exposition automatique), temp (K), sat, con,
//                sh=r:g:b et hi=r:g:b (gains des ombres / hautes lumières), bloom, vig, grain,
//                lhc et lsc (contraste local des hautes lumières / des ombres)
//   Objectif   : dof (ouverture), sensor (largeur du capteur, mm) : profondeur de champ « maquette »
//   Éclairage  : sun=r:g:b (sRGB 0-255), suni, sky, fog=r:g:b, fogd, fogs (cm), fogv=0/1,
//                fogsd (diffusion vers l'avant), vsi (soleil dans le brouillard), shaft=0/1, shb, sht (rayons)
// Plusieurs essais dans un même lancement : -VSAutoPilotMode=look -VSLookSet="a;b;c" (une capture par essai).
//
// Valeurs par défaut : choisies le 3 décembre 2026 sur captures réelles du village d'essai, avec l'éclairage
// de RawAssets/Layouts (Docs/RENDU_HD2D.md). Exposition fixe à +1 IL pour cet éclairage.
#pragma once

#include "CoreMinimal.h"
#include "VSLook.generated.h"

struct FPostProcessSettings;
class UWorld;

USTRUCT(BlueprintType)
struct VALSERRAHD2D_API FVSLook
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look")
	bool bEnabled = true;

	/** Exposition fixe : l'image ne « pompe » pas quand le héros passe d'une zone claire à une zone sombre. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Exposure")
	bool bManualExposure = true;

	/** Compensation d'exposition (IL) : -1 = deux fois plus sombre. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Exposure")
	float ExposureBias = 1.f;

	/** Contraste local des hautes lumières (< 1 : les zones très claires sont ramenées sans assombrir le reste). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Exposure", meta = (ClampMin = "0", ClampMax = "1"))
	float LocalHighlightContrast = 0.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Exposure", meta = (ClampMin = "0", ClampMax = "1"))
	float LocalShadowContrast = 1.f;

	/** Balance des blancs (K) : 6500 = neutre ; plus bas = image plus froide (mesuré : 7000 réchauffe). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Color")
	float WhiteTemp = 6000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Color")
	float Saturation = 0.95f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Color")
	float Contrast = 1.12f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Color")
	FLinearColor ShadowGain = FLinearColor(0.9f, 0.96f, 1.12f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Color")
	FLinearColor HighlightGain = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Lens")
	float BloomIntensity = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Lens")
	float VignetteIntensity = 0.55f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Lens")
	float FilmGrain = 0.f;

	/** Profondeur de champ « maquette » : ouverture et largeur du capteur. 0 = valeur de la caméra (essai : dof, sensor).
	 *  2 et 100 mm (5 décembre 2026, demande du créateur : moins de flou) : décor net autour du héros et au premier plan,
	 *  fond lointain à peine adouci. Avant : 0,7 et 250 mm (haut et bas nettement flous). Comparaison au village :
	 *  Saved/ValSerra/SpriteTest/FlouExploration/comparaison_flou.png. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Lens")
	float DofFstop = 2.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Look|Lens")
	float DofSensorWidth = 100.f;
};

/** Éclairage d'essai : seules les valeurs renseignées sont appliquées au niveau. */
struct VALSERRAHD2D_API FVSLightOverrides
{
	TOptional<FColor> SunColor;
	TOptional<float> SunIntensity;
	TOptional<float> SkyIntensity;
	TOptional<FColor> FogColor;
	TOptional<float> FogDensity;
	TOptional<float> FogStart;
	TOptional<bool> bVolumetricFog;
	TOptional<float> FogScattering;      // fogsd : diffusion vers l'avant du brouillard volumétrique (0 à 0,9)
	TOptional<float> SunVolumetric;      // vsi : intensité du soleil dans le brouillard volumétrique (rayons)
	TOptional<bool> bShaftBloom;         // shaft=1 : rayons de soleil en post-traitement (light shafts)
	TOptional<float> ShaftScale;         // shb
	TOptional<float> ShaftThreshold;     // sht
};

/** État d'origine de l'éclairage du niveau, pour revenir en arrière entre deux essais. */
struct VALSERRAHD2D_API FVSLightState
{
	bool bValid = false;
	FLinearColor SunColor = FLinearColor::White;
	float SunIntensity = 0.f;
	float SkyIntensity = 0.f;
	FLinearColor FogColor = FLinearColor::White;
	float FogDensity = 0.f;
	float FogStart = 0.f;
	bool bVolumetricFog = false;
	float FogScattering = 0.2f;
	float SunVolumetric = 1.f;
	bool bShaftBloom = false;
	float ShaftScale = 0.2f;
	float ShaftThreshold = 0.f;
};

namespace VSLook
{
	/** Écrit l'étalonnage dans des réglages de post-traitement (champs surchargés uniquement). */
	VALSERRAHD2D_API void ApplyPostProcess(const FVSLook& Look, FPostProcessSettings& PP);

	/** Lit « clé=valeur,... » ; renvoie false et journalise si une clé est inconnue. */
	VALSERRAHD2D_API bool Parse(const FString& Spec, FVSLook& Look, FVSLightOverrides& Light);

	VALSERRAHD2D_API FVSLightState CaptureLights(UWorld* World);
	VALSERRAHD2D_API void RestoreLights(UWorld* World, const FVSLightState& State);
	VALSERRAHD2D_API void ApplyLights(UWorld* World, const FVSLightOverrides& Light);

	/** Réglage -VSLook de la ligne de commande (vide s'il n'y en a pas). */
	VALSERRAHD2D_API FString CommandLineSpec();
}
