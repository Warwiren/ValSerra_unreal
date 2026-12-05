// Val'Serra HD-2D — descriptions des planches de sprites.
//
// Aren : planche locale de Tools/pixelise (compose_sheet.py). Ronceux et effets : Tools/gen/gen_enemy_fx.py.
// Ces tables DOIVENT rester alignées avec leurs générateurs ; le test ValSerra.Assets.SheetLayout vérifie les tailles.
#pragma once

#include "CoreMinimal.h"

class UVSSpriteComponent;
class UDecalComponent;

namespace VSSpriteLibrary
{
	// Aren : cellules 64x64, 8 colonnes x 6 rangées (texture 512x384) ; profil, face et dos, marche et attente.
	VALSERRAHD2D_API void ConfigureHero(UVSSpriteComponent* Sprite);

	/**
	 * Aren en combat : planche haute définition à la grande épée T_Aren_Battle_192 (cases de 192 px à 1,5 cm,
	 * Tools/pixelise/build_battle_hd.py), sinon l'ancienne T_Aren_Battle_96 (épée longue, 96 px à 3 cm).
	 * Animations : idle_side, attack_side, hurt_side, guard_side, victory, ko, dash_side.
	 * Renvoie false (planche d'exploration conservée) si aucune n'est importée. À appeler avant le BeginPlay du sprite.
	 */
	VALSERRAHD2D_API bool ApplyHeroBattleSheet(UVSSpriteComponent* Sprite);

	/** Ilya en combat : planche T_Ilya_Battle_192 (même disposition). Renvoie false si elle est absente. */
	VALSERRAHD2D_API bool ApplyCompanionBattleSheet(UVSSpriteComponent* Sprite);

	// « Ronceux » (adversaire) : cellules 64x64, 6 colonnes x 4 lignes (texture 384x256).
	VALSERRAHD2D_API void ConfigureRonceux(UVSSpriteComponent* Sprite);

	/** Essai d'un autre ennemi (-VSEnemySheet=/Game/ArtLocal/..., -VSEnemyCell=448, -VSEnemyFrames=4, -VSEnemyPixelCm=1.5) :
	 *  une rangée d'attente jouée pour toutes les animations. Renvoie false sans l'option. */
	VALSERRAHD2D_API bool ApplyEnemySheetOverride(UVSSpriteComponent* Sprite);

	// Effets : cellules 64x64, 8 colonnes x 3 lignes (texture 512x192).
	VALSERRAHD2D_API void ConfigureFX(UVSSpriteComponent* Sprite);

	/** Ombre de contact douce sous les pieds (décalque). */
	VALSERRAHD2D_API void ConfigureBlobShadow(UDecalComponent* Decal, float Radius);

	/** Charge le matériau de l'ombre de contact (à appeler hors constructeur : BeginPlay/OnConstruction). */
	VALSERRAHD2D_API void ApplyBlobShadowMaterial(UDecalComponent* Decal);

	/** Silhouette d'ombre : quad invisible tourné vers le soleil, qui suit le sprite meneur. */
	VALSERRAHD2D_API void ConfigureShadowProxy(UVSSpriteComponent* Proxy, UVSSpriteComponent* LeaderSprite);

	/** Active la silhouette d'ombre (true) ou l'ombre portée par le sprite lui-même (false). */
	VALSERRAHD2D_API void SetShadowProxyEnabled(UVSSpriteComponent* Sprite, UVSSpriteComponent* Proxy, bool bEnabled);

	VALSERRAHD2D_API FName FacingAnim(const TCHAR* Prefix, uint8 Facing);

	/**
	 * Double « fantôme » du sprite meneur (M_VSSpriteXRay) : translucide, dessiné sans test de
	 * profondeur, mais n'apparaît que là où le décor est plus proche de la caméra que le héros.
	 * Masqué si le matériau n'existe pas encore (Setup.bat le génère).
	 */
	VALSERRAHD2D_API void ConfigureOcclusionGhost(UVSSpriteComponent* Ghost, UVSSpriteComponent* LeaderSprite);

	/**
	 * Essai d'une planche de héros locale (non publiée), choisie en ligne de commande :
	 *   -VSHeroSheet=/Game/ArtLocal/Aren/T_Aren_Walk_48 -VSHeroCell=48 -VSHeroFrames=8
	 *   [-VSHeroPixelCm=4] [-VSHeroFps=12] [-VSHeroIdleFrame=2]
	 *   [-VSHeroIdleRow=1] [-VSHeroIdleFrames=4] [-VSHeroIdleFps=4]
	 * Planche de Tools/pixelise : rangée 0 = marche de profil ; rangée 1 = attente animée si la
	 * planche en a une (compose_sheet.py), sinon image fixe de la marche. Avec six rangées :
	 * 2 = marche de face, 3 = attente de face, 4 = marche de dos, 5 = attente de dos ; sinon toutes
	 * les directions utilisent le profil. Colonnes et rangées sont déduites de la taille de la texture.
	 * Renvoie false sans option.
	 */
	VALSERRAHD2D_API bool ApplyHeroSheetOverride(UVSSpriteComponent* Sprite);
}
