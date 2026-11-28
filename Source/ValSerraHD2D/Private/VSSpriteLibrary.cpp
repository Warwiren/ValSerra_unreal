#include "VSSpriteLibrary.h"

#include "ValSerraHD2D.h"
#include "VSSpriteComponent.h"
#include "Components/DecalComponent.h"
#include "Materials/MaterialInterface.h"

namespace VSSpriteLibrary
{
	void ConfigureHero(UVSSpriteComponent* Sprite)
	{
		if (!Sprite)
		{
			return;
		}
		Sprite->SpriteSheet = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(VSAssetPaths::HeroSheet));
		Sprite->Columns = 8;
		Sprite->Rows = 8;
		Sprite->FramePixels = FIntPoint(48, 48);
		Sprite->PivotPixels = FVector2D(24.f, 45.f);
		Sprite->PixelSizeCm = 4.f;
		Sprite->DefaultAnimation = TEXT("idle_down");

		TMap<FName, FVSSpriteAnimDef>& A = Sprite->Animations;
		A.Reset();
		A.Add(TEXT("idle_down"), FVSSpriteAnimDef(0, 0, 4, 4.f, true));
		A.Add(TEXT("idle_up"), FVSSpriteAnimDef(1, 0, 4, 4.f, true));
		A.Add(TEXT("idle_side"), FVSSpriteAnimDef(2, 0, 4, 4.f, true));
		A.Add(TEXT("walk_down"), FVSSpriteAnimDef(3, 0, 6, 10.f, true));
		A.Add(TEXT("walk_up"), FVSSpriteAnimDef(4, 0, 6, 10.f, true));
		A.Add(TEXT("walk_side"), FVSSpriteAnimDef(5, 0, 6, 10.f, true));
		A.Add(TEXT("dash_side"), FVSSpriteAnimDef(5, 0, 6, 16.f, true));
		A.Add(TEXT("attack_side"), FVSSpriteAnimDef(6, 0, 6, 14.f, false));
		A.Add(TEXT("hurt_side"), FVSSpriteAnimDef(7, 0, 3, 10.f, false));
		A.Add(TEXT("guard_side"), FVSSpriteAnimDef(7, 3, 2, 4.f, true));
		A.Add(TEXT("victory"), FVSSpriteAnimDef(7, 5, 3, 6.f, true));
		A.Add(TEXT("ko"), FVSSpriteAnimDef(7, 2, 1, 1.f, false));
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
}
