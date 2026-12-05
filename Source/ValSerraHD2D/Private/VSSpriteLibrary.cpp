#include "VSSpriteLibrary.h"

#include "ValSerraHD2D.h"
#include "VSSpriteComponent.h"
#include "Components/DecalComponent.h"
#include "Materials/MaterialInterface.h"
#include "Engine/Texture2D.h"
#include "Misc/CommandLine.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "Engine/World.h"

namespace VSSpriteLibrary
{
	void ConfigureHero(UVSSpriteComponent* Sprite)
	{
		if (!Sprite)
		{
			return;
		}
		// Aren, planche T_Aren_Hero_64 (compose_sheet.py) : 8 x 6 cellules de 64 px, 3 cm par pixel.
		// Rangées : 0 marche de profil, 1 attente de profil, 2 marche de face, 3 attente de face,
		// 4 marche de dos, 5 attente de dos. Le profil regarde à droite ; la gauche est son miroir.
		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(VSAssetPaths::HeroSheet));
		Sprite->Columns = 8;
		Sprite->Rows = 6;
		Sprite->FramePixels = FIntPoint(64, 64);
		Sprite->PivotPixels = FVector2D(32.f, 61.f);
		Sprite->PixelSizeCm = 3.f;
		Sprite->DefaultAnimation = TEXT("idle_down");

		TMap<FName, FVSSpriteAnimDef>& A = Sprite->Animations;
		A.Reset();
		A.Add(TEXT("walk_side"), FVSSpriteAnimDef(0, 0, 8, 12.f, true));
		A.Add(TEXT("idle_side"), FVSSpriteAnimDef(1, 0, 4, 4.f, true));
		A.Add(TEXT("walk_down"), FVSSpriteAnimDef(2, 0, 8, 12.f, true));
		A.Add(TEXT("idle_down"), FVSSpriteAnimDef(3, 0, 4, 4.f, true));
		A.Add(TEXT("walk_up"), FVSSpriteAnimDef(4, 0, 8, 12.f, true));
		A.Add(TEXT("idle_up"), FVSSpriteAnimDef(5, 0, 4, 4.f, true));
		A.Add(TEXT("dash_side"), FVSSpriteAnimDef(0, 0, 8, 19.f, true));
		// Poses de combat en attente du lot 5 : l'attente de profil les remplace.
		for (const TCHAR* Name : {TEXT("attack_side"), TEXT("hurt_side"), TEXT("guard_side"), TEXT("victory"), TEXT("ko")})
		{
			A.Add(Name, FVSSpriteAnimDef(1, 0, 4, 4.f, true));
		}
	}

	void ConfigureRonceux(UVSSpriteComponent* Sprite)
	{
		if (!Sprite)
		{
			return;
		}
		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(VSAssetPaths::RonceuxSheet));
		Sprite->Columns = 6;
		Sprite->Rows = 4;
		Sprite->FramePixels = FIntPoint(64, 64);
		Sprite->PivotPixels = FVector2D(32.f, 61.f);
		Sprite->PixelSizeCm = 4.f;
		Sprite->DefaultAnimation = TEXT("idle_side");

		TMap<FName, FVSSpriteAnimDef>& A = Sprite->Animations;
		A.Reset();
		A.Add(TEXT("idle_side"), FVSSpriteAnimDef(0, 0, 4, 5.f, true));
		A.Add(TEXT("walk_side"), FVSSpriteAnimDef(0, 0, 4, 10.f, true));
		A.Add(TEXT("dash_side"), FVSSpriteAnimDef(0, 0, 4, 12.f, true));
		A.Add(TEXT("guard_side"), FVSSpriteAnimDef(0, 0, 4, 5.f, true));
		A.Add(TEXT("victory"), FVSSpriteAnimDef(0, 0, 4, 7.f, true));
		A.Add(TEXT("attack_side"), FVSSpriteAnimDef(1, 0, 6, 12.f, false));
		A.Add(TEXT("hurt_side"), FVSSpriteAnimDef(2, 0, 3, 10.f, false));
		A.Add(TEXT("ko"), FVSSpriteAnimDef(3, 0, 6, 10.f, false));
	}

	static bool SheetExists(const FString& ObjectPath)
	{
		return !ObjectPath.IsEmpty() && FPackageName::DoesPackageExist(FPackageName::ObjectPathToPackageName(ObjectPath));
	}

	bool ApplyEnemySheetOverride(UVSSpriteComponent* Sprite)
	{
		FString SheetPath;
		if (!Sprite || !FParse::Value(FCommandLine::Get(), TEXT("VSEnemySheet="), SheetPath) || SheetPath.IsEmpty())
		{
			return false;
		}
		if (!SheetPath.Contains(TEXT(".")))
		{
			SheetPath += TEXT(".") + FPaths::GetBaseFilename(SheetPath);
		}
		if (!SheetExists(SheetPath))
		{
			UE_LOG(LogTemp, Error, TEXT("[ValSerra] VSEnemySheet introuvable : %s"), *SheetPath);
			return false;
		}
		int32 Cell = 448;
		int32 Frames = 4;
		float PixelCm = 1.5f;
		FParse::Value(FCommandLine::Get(), TEXT("VSEnemyCell="), Cell);
		FParse::Value(FCommandLine::Get(), TEXT("VSEnemyFrames="), Frames);
		FParse::Value(FCommandLine::Get(), TEXT("VSEnemyPixelCm="), PixelCm);
		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(SheetPath));
		Sprite->Columns = FMath::Max(Frames, 1);
		Sprite->Rows = 1;
		Sprite->FramePixels = FIntPoint(Cell, Cell);
		Sprite->PivotPixels = FVector2D(Cell * 0.5f, Cell - 3.f);
		Sprite->PixelSizeCm = PixelCm;
		Sprite->DefaultAnimation = TEXT("idle_side");
		// Essai de présence à l'écran : une seule rangée (respiration), jouée pour toutes les animations.
		TMap<FName, FVSSpriteAnimDef>& A = Sprite->Animations;
		A.Reset();
		for (const TCHAR* Name : {TEXT("idle_side"), TEXT("walk_side"), TEXT("dash_side"), TEXT("guard_side"), TEXT("victory"),
			TEXT("attack_side"), TEXT("hurt_side"), TEXT("ko")})
		{
			A.Add(Name, FVSSpriteAnimDef(0, 0, Frames, 4.f, true));
		}
		UE_LOG(LogTemp, Log, TEXT("[ValSerra] Ennemi d'essai : planche %s (cases de %d px, %.1f cm)"), *SheetPath, Cell, PixelCm);
		return true;
	}

	void ConfigureFX(UVSSpriteComponent* Sprite)
	{
		if (!Sprite)
		{
			return;
		}
		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(VSAssetPaths::FXSheet));
		Sprite->SpriteMaterial = TSoftObjectPtr<UMaterialInterface>(FSoftObjectPath(VSAssetPaths::FXMaterial));
		Sprite->Columns = 8;
		Sprite->Rows = 3;
		Sprite->FramePixels = FIntPoint(64, 64);
		Sprite->PivotPixels = FVector2D(32.f, 32.f);
		Sprite->PixelSizeCm = 4.f;
		Sprite->DefaultAnimation = TEXT("burst");
		Sprite->CastShadow = false;
		Sprite->EmissiveBoost = 3.f; // 6 saturait l'écran (bloom) : vérifié en capture

		TMap<FName, FVSSpriteAnimDef>& A = Sprite->Animations;
		A.Reset();
		A.Add(TEXT("burst"), FVSSpriteAnimDef(0, 0, 8, 24.f, false));
		A.Add(TEXT("slash"), FVSSpriteAnimDef(1, 0, 6, 24.f, false));
		A.Add(TEXT("claw"), FVSSpriteAnimDef(2, 0, 6, 20.f, false));
	}

	void ConfigureBlobShadow(UDecalComponent* Decal, float Radius)
	{
		if (!Decal)
		{
			return;
		}
		// X = profondeur de projection, Y/Z = rayon au sol. Projection vers le bas.
		Decal->DecalSize = FVector(40.f, Radius, Radius);
		Decal->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
		Decal->SetRelativeLocation(FVector(0.f, 0.f, 10.f));
		Decal->SetFadeScreenSize(0.f);
	}

	void ApplyBlobShadowMaterial(UDecalComponent* Decal)
	{
		if (!Decal || Decal->GetDecalMaterial())
		{
			return;
		}
		const FSoftObjectPath BlobPath(VSAssetPaths::BlobShadowMaterial);
		if (UMaterialInterface* Mat = Cast<UMaterialInterface>(BlobPath.TryLoad()))
		{
			Decal->SetDecalMaterial(Mat);
		}
	}

	void ConfigureShadowProxy(UVSSpriteComponent* Proxy, UVSSpriteComponent* LeaderSprite)
	{
		if (!Proxy || !LeaderSprite)
		{
			return;
		}
		Proxy->SpriteSheet = LeaderSprite->SpriteSheet;
		Proxy->SpriteMaterial = LeaderSprite->SpriteMaterial;
		Proxy->Columns = LeaderSprite->Columns;
		Proxy->Rows = LeaderSprite->Rows;
		Proxy->FramePixels = LeaderSprite->FramePixels;
		Proxy->PivotPixels = LeaderSprite->PivotPixels;
		Proxy->PixelSizeCm = LeaderSprite->PixelSizeCm;
		Proxy->Animations = LeaderSprite->Animations;
		Proxy->DefaultAnimation = LeaderSprite->DefaultAnimation;
		Proxy->FacingMode = EVSSpriteFacingMode::FaceLight;
		Proxy->bCompensateCameraPitch = false;
		Proxy->Leader = LeaderSprite;
		Proxy->SetRenderInMainPass(false);
		Proxy->SetRenderInDepthPass(false);
		Proxy->bCastHiddenShadow = true;
	}

	void ConfigureOcclusionGhost(UVSSpriteComponent* Ghost, UVSSpriteComponent* LeaderSprite)
	{
		if (!Ghost || !LeaderSprite)
		{
			return;
		}
		Ghost->SpriteSheet = LeaderSprite->SpriteSheet;
		Ghost->Columns = LeaderSprite->Columns;
		Ghost->Rows = LeaderSprite->Rows;
		Ghost->FramePixels = LeaderSprite->FramePixels;
		Ghost->PivotPixels = LeaderSprite->PivotPixels;
		Ghost->PixelSizeCm = LeaderSprite->PixelSizeCm;
		Ghost->Animations = LeaderSprite->Animations;
		Ghost->DefaultAnimation = LeaderSprite->DefaultAnimation;
		Ghost->FacingMode = LeaderSprite->FacingMode;
		Ghost->bCompensateCameraPitch = LeaderSprite->bCompensateCameraPitch;
		Ghost->Leader = LeaderSprite;
		// Teinte froide et atténuée : se lit comme « derrière », sans concurrencer le sprite visible.
		Ghost->Tint = FLinearColor(0.55f, 0.62f, 0.78f, 1.f);
		Ghost->SetCastShadow(false);
		Ghost->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Ghost->TranslucencySortPriority = 10;

		const FSoftObjectPath MatPath(VSAssetPaths::SpriteXRayMaterial);
		UMaterialInterface* Mat = (Ghost->GetWorld() && Ghost->GetWorld()->IsGameWorld()) ? Cast<UMaterialInterface>(MatPath.TryLoad()) : nullptr;
		Ghost->SpriteMaterial = TSoftObjectPtr<UMaterialInterface>(MatPath);
		Ghost->SetHiddenInGame(Mat == nullptr);
	}

	void SetShadowProxyEnabled(UVSSpriteComponent* Sprite, UVSSpriteComponent* Proxy, bool bEnabled)
	{
		if (Sprite)
		{
			Sprite->SetCastShadow(!bEnabled);
		}
		if (Proxy)
		{
			Proxy->SetCastShadow(bEnabled);
			Proxy->SetVisibility(bEnabled);
		}
	}

	FName FacingAnim(const TCHAR* Prefix, uint8 Facing)
	{
		static const TCHAR* Suffix[] = {TEXT("_down"), TEXT("_up"), TEXT("_side")};
		return FName(*(FString(Prefix) + Suffix[Facing < 3 ? Facing : 0]));
	}


	/**
	 * Planche de combat haute définition (Tools/pixelise/build_battle_hd.py) : 8 x 8 cases de 192 px, 1,5 cm par pixel
	 * (même taille à l'écran que les planches de 96 px à 3 cm, deux fois plus de détail). Rangées : 0 garde (respiration),
	 * 1 attaque, 2 coup reçu, 3 parade, 4 victoire, 5 K.O. Le rythme est dans la planche (images répétées).
	 */
	static void ConfigureBattleSheetHD(UVSSpriteComponent* Sprite, const FString& SheetPath, int32 AttackFrames,
		int32 VictoryFrames, float VictoryFps, int32 KOFrames)
	{
		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(SheetPath));
		Sprite->Columns = 8;
		Sprite->Rows = 8;
		Sprite->FramePixels = FIntPoint(192, 192);
		Sprite->PivotPixels = FVector2D(96.f, 189.f);
		Sprite->PixelSizeCm = 1.5f;
		Sprite->DefaultAnimation = TEXT("idle_side");

		TMap<FName, FVSSpriteAnimDef>& A = Sprite->Animations;
		A.Reset();
		A.Add(TEXT("idle_side"), FVSSpriteAnimDef(0, 0, 4, 4.f, true));
		A.Add(TEXT("walk_side"), FVSSpriteAnimDef(0, 0, 4, 4.f, true));
		// Bond vers l'ennemi et retour : pose de garde tenue, arme en main.
		A.Add(TEXT("dash_side"), FVSSpriteAnimDef(0, 0, 1, 1.f, true));
		// 10 images/s : la frappe (Aren : impact pointe au sol ; Ilya : tir et recul) tombe sur la 4e case, à 0,30 s
		// (FBattleTuning::HitMoment).
		A.Add(TEXT("attack_side"), FVSSpriteAnimDef(1, 0, AttackFrames, 10.f, false));
		A.Add(TEXT("hurt_side"), FVSSpriteAnimDef(2, 0, 8, 10.f, false));
		// Parade : mise en garde puis blocage, tenu jusqu'à l'impact.
		A.Add(TEXT("guard_side"), FVSSpriteAnimDef(3, 0, 2, 6.f, false));
		// Victoire (6F, 5E) jouée une fois, dernière pose tenue (Aren : épée sur l'épaule, regard ouvert ; Ilya :
		// pistolet levé).
		A.Add(TEXT("victory"), FVSSpriteAnimDef(4, 0, VictoryFrames, VictoryFps, false));
		A.Add(TEXT("ko"), FVSSpriteAnimDef(5, 0, KOFrames, 4.f, false));
	}

	/** Ancienne planche de combat d'Aren (lot 5, épée longue ; T_Aren_Battle_96). */
	static void ConfigureBattleSheetLegacy(UVSSpriteComponent* Sprite, const FString& SheetPath)
	{
		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(SheetPath));
		// Planche composée (ArtSource/.../lot5_combat/pixel/T_Aren_Battle_96.json) : 0 garde, 1 attaque, 2 marche,
		// 3 coup reçu, 4 parade, 5 victoire (8 cases) suivie de la rangée 6 (3 cases), 6 K.O. (cases 3 à 5),
		// 7 attaque (variante v2).
		Sprite->Columns = 8;
		Sprite->Rows = 8;
		Sprite->FramePixels = FIntPoint(96, 96);
		Sprite->PivotPixels = FVector2D(48.f, 93.f);
		Sprite->PixelSizeCm = 3.f;
		Sprite->DefaultAnimation = TEXT("idle_side");

		// Essai de la variante d'attaque : -VSHeroAttack=v2.
		FString AttackVariant;
		FParse::Value(FCommandLine::Get(), TEXT("VSHeroAttack="), AttackVariant);
		const bool bAttackV2 = AttackVariant.Equals(TEXT("v2"), ESearchCase::IgnoreCase);

		TMap<FName, FVSSpriteAnimDef>& A = Sprite->Animations;
		A.Reset();
		A.Add(TEXT("idle_side"), FVSSpriteAnimDef(0, 0, 4, 4.f, true));
		// La frappe doit s'afficher à 0,30 s, l'instant de l'impact (HitMoment) :
		// v1, image 4 (index 3) à 10 images/s ; v2, image 5 (index 4, lame horizontale) à 14 images/s.
		A.Add(TEXT("attack_side"), bAttackV2 ? FVSSpriteAnimDef(7, 0, 6, 14.f, false) : FVSSpriteAnimDef(1, 0, 6, 10.f, false));
		A.Add(TEXT("walk_side"), FVSSpriteAnimDef(2, 0, 8, 12.f, true));
		// Bond vers l'ennemi et retour : pose de garde tenue, arme en main (décidé le 5 décembre 2026). La marche
		// de la rangée 2 vient de l'exploration, arme au fourreau : l'arme disparaissait pendant le bond.
		A.Add(TEXT("dash_side"), FVSSpriteAnimDef(0, 0, 1, 1.f, true));
		// Coup reçu (8 dessins, la pose de départ n'est pas jouée) : choc, tête rejetée tenue deux images, reprise,
		// regard relevé. 10 images/s : 0,8 s, le temps que l'ennemi frappe puis revienne à sa place.
		A.Add(TEXT("hurt_side"), FVSSpriteAnimDef(3, 0, 8, 10.f, false));
		// Parade : mise en garde puis blocage, tenu jusqu'à l'impact.
		A.Add(TEXT("guard_side"), FVSSpriteAnimDef(4, 0, 2, 6.f, false));
		// Victoire (8 dessins, rythmés par répétition dans la planche), 10 images/s : pose, bouche ouverte, poing
		// à mi-hauteur, poing levé, cri alterné sur deux dessins (0,4 à 0,8 s), clin d'œil, pose calme tenue.
		// Les 11 images continuent de la rangée 5 sur le début de la rangée 6 (index de planche 40 à 50).
		A.Add(TEXT("victory"), FVSSpriteAnimDef(5, 0, 11, 10.f, false));
		// K.O. : chancelle, à genoux, au sol (tenu).
		A.Add(TEXT("ko"), FVSSpriteAnimDef(6, 3, 3, 4.f, false));
	}

	bool ApplyHeroBattleSheet(UVSSpriteComponent* Sprite)
	{
		if (!Sprite)
		{
			return false;
		}
		// Planche d'essai (-VSHeroBattleSheet=/Game/ArtLocal/...) ; sinon la planche haute définition à la grande
		// épée ; sinon l'ancienne planche de 96 px.
		FString SheetPath;
		FString Override;
		if (FParse::Value(FCommandLine::Get(), TEXT("VSHeroBattleSheet="), Override) && !Override.IsEmpty())
		{
			if (!Override.Contains(TEXT(".")))
			{
				Override += TEXT(".") + FPackageName::GetShortName(Override);
			}
			if (SheetExists(Override))
			{
				SheetPath = Override;
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("[ValSerra] VSHeroBattleSheet introuvable : %s"), *Override);
			}
		}
		for (const TCHAR* Candidate : {VSAssetPaths::HeroBattleSheet, VSAssetPaths::HeroBattleSheetLegacy})
		{
			if (SheetPath.IsEmpty() && SheetExists(Candidate))
			{
				SheetPath = Candidate;
			}
		}
		if (SheetPath.IsEmpty())
		{
			return false;
		}
		const bool bHD = SheetPath.Contains(TEXT("_192"));
		if (bHD)
		{
			ConfigureBattleSheetHD(Sprite, SheetPath, 6, 8, 8.f, 4);
		}
		else
		{
			ConfigureBattleSheetLegacy(Sprite, SheetPath);
		}
		UE_LOG(LogTemp, Log, TEXT("[ValSerra] Aren en combat : planche %s (%s)"), *SheetPath,
			bHD ? TEXT("192 px, 1,5 cm") : TEXT("96 px, 3 cm"));
		return true;
	}

	bool ApplyCompanionBattleSheet(UVSSpriteComponent* Sprite)
	{
		if (!Sprite || !SheetExists(VSAssetPaths::CompanionBattleSheet))
		{
			return false;
		}
		ConfigureBattleSheetHD(Sprite, VSAssetPaths::CompanionBattleSheet, 8, 2, 4.f, 3);
		UE_LOG(LogTemp, Log, TEXT("[ValSerra] Ilya en combat : planche %s"), VSAssetPaths::CompanionBattleSheet);
		return true;
	}

	bool ApplyHeroSheetOverride(UVSSpriteComponent* Sprite)
	{
		FString SheetPath;
		if (!Sprite || !FParse::Value(FCommandLine::Get(), TEXT("VSHeroSheet="), SheetPath) || SheetPath.IsEmpty())
		{
			return false;
		}
		int32 Cell = 48;
		int32 Frames = 8;
		int32 IdleFrame = 2;
		float PixelCm = 4.f;
		float Fps = 12.f;
		FParse::Value(FCommandLine::Get(), TEXT("VSHeroCell="), Cell);
		FParse::Value(FCommandLine::Get(), TEXT("VSHeroFrames="), Frames);
		FParse::Value(FCommandLine::Get(), TEXT("VSHeroIdleFrame="), IdleFrame);
		FParse::Value(FCommandLine::Get(), TEXT("VSHeroPixelCm="), PixelCm);
		FParse::Value(FCommandLine::Get(), TEXT("VSHeroFps="), Fps);
		if (!SheetPath.Contains(TEXT(".")))
		{
			SheetPath += TEXT(".") + FPaths::GetBaseFilename(SheetPath);
		}
		const FSoftObjectPath Path(SheetPath);
		UTexture2D* Tex = Cast<UTexture2D>(Path.TryLoad());
		if (!Tex)
		{
			UE_LOG(LogTemp, Error, TEXT("[ValSerra] VSHeroSheet introuvable : %s"), *SheetPath);
			return false;
		}
		// Planche composée (Tools/pixelise/compose_sheet.py) : rangée 0 = marche, rangée 1 = attente si présente.
		// Taille de la source (éditeur) : les données de plateforme peuvent ne pas être prêtes au BeginPlay.
		int32 TexW = Tex->GetSizeX();
		int32 TexH = Tex->GetSizeY();
#if WITH_EDITORONLY_DATA
		if (Tex->Source.IsValid())
		{
			TexW = Tex->Source.GetSizeX();
			TexH = Tex->Source.GetSizeY();
		}
#endif
		const int32 SheetCols = FMath::Max(TexW / FMath::Max(Cell, 1), 1);
		const int32 SheetRows = FMath::Max(TexH / FMath::Max(Cell, 1), 1);
		int32 IdleRow = SheetRows > 1 ? 1 : -1;
		int32 IdleFrames = 4;
		float IdleFps = 4.f;
		FParse::Value(FCommandLine::Get(), TEXT("VSHeroIdleRow="), IdleRow);
		FParse::Value(FCommandLine::Get(), TEXT("VSHeroIdleFrames="), IdleFrames);
		FParse::Value(FCommandLine::Get(), TEXT("VSHeroIdleFps="), IdleFps);
		Frames = FMath::Clamp(Frames, 1, SheetCols);
		IdleFrame = FMath::Clamp(IdleFrame, 0, Frames - 1);

		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(Path);
		Sprite->Columns = SheetCols;
		Sprite->Rows = SheetRows;
		Sprite->FramePixels = FIntPoint(Cell, Cell);
		Sprite->PivotPixels = FVector2D(Cell * 0.5f, Cell - 3.f);
		Sprite->PixelSizeCm = PixelCm;
		Sprite->DefaultAnimation = TEXT("idle_side");

		TMap<FName, FVSSpriteAnimDef>& A = Sprite->Animations;
		A.Reset();
		const bool bIdleRow = IdleRow >= 0 && IdleRow < SheetRows;
		const FVSSpriteAnimDef Idle = bIdleRow
			? FVSSpriteAnimDef(IdleRow, 0, FMath::Clamp(IdleFrames, 1, SheetCols), IdleFps, true)
			: FVSSpriteAnimDef(0, IdleFrame, 1, 1.f, true);
		const FVSSpriteAnimDef Walk(0, 0, Frames, Fps, true);
		for (const TCHAR* Dir : {TEXT("_down"), TEXT("_up"), TEXT("_side")})
		{
			A.Add(FName(*(FString(TEXT("idle")) + Dir)), Idle);
			A.Add(FName(*(FString(TEXT("walk")) + Dir)), Walk);
		}
		// Planche à six rangées : 2-3 = face (marche, attente), 4-5 = dos. Sinon toutes les vues gardent le profil.
		const bool bFourViews = bIdleRow && SheetRows >= 6;
		if (bFourViews)
		{
			const int32 NIdle = FMath::Clamp(IdleFrames, 1, SheetCols);
			A.Add(TEXT("walk_down"), FVSSpriteAnimDef(2, 0, Frames, Fps, true));
			A.Add(TEXT("idle_down"), FVSSpriteAnimDef(3, 0, NIdle, IdleFps, true));
			A.Add(TEXT("walk_up"), FVSSpriteAnimDef(4, 0, Frames, Fps, true));
			A.Add(TEXT("idle_up"), FVSSpriteAnimDef(5, 0, NIdle, IdleFps, true));
		}
		A.Add(TEXT("dash_side"), FVSSpriteAnimDef(0, 0, Frames, Fps * 1.6f, true));
		for (const TCHAR* Name : {TEXT("attack_side"), TEXT("hurt_side"), TEXT("guard_side"), TEXT("victory"), TEXT("ko")})
		{
			A.Add(Name, Idle);
		}
		UE_LOG(LogTemp, Display, TEXT("[ValSerra] planche de héros d'essai : %s, %dx%d cellules de %d px, marche %d images, attente %s, vues %s, %.1f cm/px"),
			*SheetPath, SheetCols, SheetRows, Cell, Frames, bIdleRow ? TEXT("animée") : TEXT("image fixe"),
			bFourViews ? TEXT("profil + face + dos") : TEXT("profil seul"), PixelCm);
		return true;
	}
}
