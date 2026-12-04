#pragma once

#include "CoreMinimal.h"

VALSERRAHD2D_API DECLARE_LOG_CATEGORY_EXTERN(LogValSerra, Log, All);

/** Chemins des assets générés par Scripts/Unreal/vs_setup.py (voir CLAUDE.md). */
namespace VSAssetPaths
{
	// Planche d'Aren (Tools/pixelise) : ressource LOCALE, hors du dépôt public (Content/ArtLocal est ignoré par Git).
	// Importée par Scripts/Unreal/vs_import_local_sprites.py. Sans elle, le héros n'a pas de sprite.
	inline const TCHAR* const HeroSheet = TEXT("/Game/ArtLocal/Aren/T_Aren_Hero_64.T_Aren_Hero_64");
	// Planche de combat d'Aren (lot 5, Tools/pixelise, cases de 96 px) : locale aussi. Sans elle, le combat utilise HeroSheet.
	inline const TCHAR* const HeroBattleSheet = TEXT("/Game/ArtLocal/Aren/T_Aren_Battle_96.T_Aren_Battle_96");
	/** Portrait de victoire (lot 3, sourire), local comme les planches d'Aren. */
	inline const TCHAR* const HeroVictoryPortrait = TEXT("/Game/ArtLocal/Aren/T_Aren_Portrait_Sourire.T_Aren_Portrait_Sourire");
	/** Ilya, compagne du groupe (lot 4, même disposition que HeroSheet) : locale. Sans elle, Aren est seul. */
	inline const TCHAR* const CompanionSheet = TEXT("/Game/ArtLocal/Ilya/T_Ilya_Hero_64.T_Ilya_Hero_64");
	/** Portrait de victoire d'Ilya (lot 3, sourire), local ; facultatif. */
	inline const TCHAR* const CompanionVictoryPortrait = TEXT("/Game/ArtLocal/Ilya/T_Ilya_Portrait_Sourire.T_Ilya_Portrait_Sourire");
	inline const TCHAR* const RonceuxSheet = TEXT("/Game/ValSerra/Sprites/T_Ronceux_Sheet.T_Ronceux_Sheet");
	inline const TCHAR* const FXSheet = TEXT("/Game/ValSerra/Sprites/T_FX_Sheet.T_FX_Sheet");
	inline const TCHAR* const SpriteMaterial = TEXT("/Game/ValSerra/Materials/M_VSSprite.M_VSSprite");
	inline const TCHAR* const FXMaterial = TEXT("/Game/ValSerra/Materials/M_VSFX.M_VSFX");
	inline const TCHAR* const SpriteXRayMaterial = TEXT("/Game/ValSerra/Materials/M_VSSpriteXRay.M_VSSpriteXRay");
	inline const TCHAR* const BlobShadowMaterial = TEXT("/Game/ValSerra/Materials/M_VSBlobShadow.M_VSBlobShadow");
	inline const TCHAR* const ExplorationMap = TEXT("/Game/ValSerra/Maps/L_Exploration");
	inline const TCHAR* const BattleMap = TEXT("/Game/ValSerra/Maps/L_Battle");
}
