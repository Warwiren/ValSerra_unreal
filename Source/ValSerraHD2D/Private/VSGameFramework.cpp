#include "VSGameFramework.h"

#include "VSBattleActors.h"
#include "VSBattleDirector.h"
#include "VSHeroCharacter.h"
#include "VSPlayerController.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"

// ---------------------------------------------------------------------------
// Modes de jeu
// ---------------------------------------------------------------------------

AVSExplorationGameMode::AVSExplorationGameMode()
{
	DefaultPawnClass = AVSHeroCharacter::StaticClass();
	PlayerControllerClass = AVSPlayerController::StaticClass();
	HUDClass = AVSHUD::StaticClass();
}

AVSBattleGameMode::AVSBattleGameMode()
{
	// Le combat n'a pas de pion contrôlé : la caméra est celle du directeur.
	DefaultPawnClass = nullptr;
	PlayerControllerClass = AVSPlayerController::StaticClass();
	HUDClass = AVSHUD::StaticClass();
}

// ---------------------------------------------------------------------------
// HUD
// ---------------------------------------------------------------------------

void AVSHUD::DrawShadowedText(const FString& Text, float X, float Y, UFont* Font, float Scale, const FLinearColor& Color)
{
	const float S = Scale * UIScale;
	DrawText(Text, FLinearColor(0.02f, 0.02f, 0.04f, Color.A * 0.85f), X + 2.f * UIScale, Y + 2.f * UIScale, Font, S);
	DrawText(Text, Color, X, Y, Font, S);
}

void AVSHUD::DrawPanel(float X, float Y, float W, float H)
{
	DrawRect(FLinearColor(0.03f, 0.03f, 0.06f, 0.72f), X, Y, W, H);
	const float B = FMath::Max(1.f, 2.f * UIScale);
	const FLinearColor Edge(0.85f, 0.72f, 0.45f, 0.9f);
	DrawRect(Edge, X, Y, W, B);
	DrawRect(Edge, X, Y + H - B, W, B);
	DrawRect(Edge, X, Y, B, H);
	DrawRect(Edge, X + W - B, Y, B, H);
}

void AVSHUD::DrawBar(float X, float Y, float W, float H, float Ratio, const FLinearColor& Color)
{
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.75f), X, Y, W, H);
	DrawRect(Color, X + 1.f, Y + 1.f, (W - 2.f) * FMath::Clamp(Ratio, 0.f, 1.f), H - 2.f);
}

void AVSHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!Canvas)
	{
		return;
	}
	UIScale = Canvas->ClipY / 1080.f;

	const AVSPlayerController* PC = Cast<AVSPlayerController>(GetOwningPlayerController());
	if (PC && PC->IsBattleMode())
	{
		DrawBattle();
	}
	else
	{
		DrawExploration();
	}
}

void AVSHUD::DrawExploration()
{
	UFont* Small = GEngine->GetSmallFont();
	UFont* Medium = GEngine->GetMediumFont();
	const float M = 24.f * UIScale;

	DrawShadowedText(TEXT("Val'Serra — laboratoire HD-2D (prototype, direction artistique non validée)"), M, M, Medium, 1.f, FLinearColor(1.f, 0.93f, 0.8f));

	const AVSPlayerController* PC = Cast<AVSPlayerController>(GetOwningPlayerController());
	if (PC)
	{
		DrawShadowedText(PC->GetDebugStatus(), M, M + 34.f * UIScale, Small, 1.2f, FLinearColor(0.85f, 0.9f, 1.f));
	}
	DrawShadowedText(TEXT("ZQSD / WASD / flèches / stick : se déplacer     B : combat de démonstration     1-5 : comparaisons de rendu"),
		M, Canvas->ClipY - M - 24.f * UIScale, Small, 1.25f, FLinearColor(1.f, 1.f, 1.f, 0.9f));
}

void AVSHUD::DrawBattle()
{
	const AVSPlayerController* PC = Cast<AVSPlayerController>(GetOwningPlayerController());
	const AVSBattleDirector* Dir = PC ? PC->GetBattleDirector() : nullptr;
	if (!Dir)
	{
		return;
	}
	const VSLogic::FBattleLogic& L = Dir->GetLogic();
	UFont* Large = GEngine->GetLargeFont();
	UFont* Medium = GEngine->GetMediumFont();
	UFont* Small = GEngine->GetSmallFont();
	const float W = Canvas->ClipX;
	const float H = Canvas->ClipY;
	const float M = 28.f * UIScale;

	// --- Ennemi (haut gauche) ---
	if (const AVSBattleCombatant* Enemy = Dir->GetEnemy())
	{
		const float PW = 380.f * UIScale, PH = 78.f * UIScale;
		DrawPanel(M, M, PW, PH);
		DrawShadowedText(Enemy->DisplayName.ToString(), M + 16.f * UIScale, M + 10.f * UIScale, Medium, 1.f, FLinearColor(1.f, 0.85f, 0.75f));
		DrawBar(M + 16.f * UIScale, M + 48.f * UIScale, PW - 32.f * UIScale, 14.f * UIScale,
			static_cast<float>(L.GetEnemyHP()) / FMath::Max(1, L.GetEnemyMaxHP()), FLinearColor(0.85f, 0.25f, 0.2f));
	}

	// --- Héros et commandes (bas droite) ---
	if (const AVSBattleCombatant* Hero = Dir->GetHero())
	{
		const float PW = 420.f * UIScale, PH = 190.f * UIScale;
		const float X = W - PW - M, Y = H - PH - M;
		DrawPanel(X, Y, PW, PH);
		DrawShadowedText(Hero->DisplayName.ToString(), X + 18.f * UIScale, Y + 12.f * UIScale, Medium, 1.f, FLinearColor(0.95f, 0.95f, 1.f));
		DrawShadowedText(FString::Printf(TEXT("PV %d / %d"), L.GetHeroHP(), L.GetHeroMaxHP()), X + PW - 150.f * UIScale, Y + 14.f * UIScale, Small, 1.3f, FLinearColor(0.9f, 1.f, 0.9f));
		DrawBar(X + 18.f * UIScale, Y + 50.f * UIScale, PW - 36.f * UIScale, 12.f * UIScale,
			static_cast<float>(L.GetHeroHP()) / FMath::Max(1, L.GetHeroMaxHP()), FLinearColor(0.35f, 0.85f, 0.45f));

		if (L.GetPhase() == VSLogic::EBattlePhase::Command)
		{
			const TArray<FText> Labels = AVSBattleDirector::GetCommandLabels();
			for (int32 i = 0; i < Labels.Num(); ++i)
			{
				const bool bSel = i == Dir->GetMenuIndex();
				const float LY = Y + (80.f + i * 44.f) * UIScale;
				if (bSel)
				{
					DrawRect(FLinearColor(0.85f, 0.72f, 0.45f, 0.25f), X + 12.f * UIScale, LY - 4.f * UIScale, PW - 24.f * UIScale, 40.f * UIScale);
				}
				DrawShadowedText(FString(bSel ? TEXT("> ") : TEXT("   ")) + Labels[i].ToString(), X + 22.f * UIScale, LY, Medium, 1.f,
					bSel ? FLinearColor(1.f, 0.92f, 0.6f) : FLinearColor(0.8f, 0.8f, 0.85f));
			}
		}
	}

	// --- Bandeau ---
	const FText Banner = Dir->GetBannerText();
	if (!Banner.IsEmpty())
	{
		float TW = 0.f, TH = 0.f;
		const float S = 1.6f * UIScale;
		GetTextSize(Banner.ToString(), TW, TH, Large, S);
		DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.45f), 0.f, H * 0.16f - 12.f * UIScale, W, TH + 24.f * UIScale);
		DrawShadowedText(Banner.ToString(), (W - TW) * 0.5f, H * 0.16f, Large, 1.6f, FLinearColor(1.f, 0.9f, 0.65f));
	}

	// --- Dégâts flottants ---
	for (const FVSDamagePopup& P : Dir->GetPopups())
	{
		const FVector Screen = Project(P.WorldLocation + FVector(0.f, 0.f, P.Age * 70.f));
		if (Screen.Z <= 0.f)
		{
			continue;
		}
		const float Alpha = FMath::Clamp(1.4f - P.Age, 0.f, 1.f);
		const float Pop = 1.f + FMath::Max(0.f, 0.25f - P.Age) * 2.f;
		const FLinearColor C = P.bOnHero ? FLinearColor(1.f, 0.55f, 0.5f, Alpha) : FLinearColor(1.f, 1.f, 0.95f, Alpha);
		DrawShadowedText(FString::FromInt(P.Amount), Screen.X - 20.f * UIScale, Screen.Y, Large, 1.5f * Pop, C);
	}

	// --- Aide et avertissement ---
	const FText Hint = Dir->GetHintText();
	if (!Hint.IsEmpty())
	{
		DrawShadowedText(Hint.ToString(), M, H - M - 26.f * UIScale, Small, 1.3f, FLinearColor(1.f, 1.f, 1.f, 0.9f));
	}
	DrawShadowedText(TEXT("Prototype C : présentation de combat NON validée (sprites et effets provisoires)"),
		M, H - M - 56.f * UIScale, Small, 1.1f, FLinearColor(1.f, 0.75f, 0.5f, 0.85f));
}
