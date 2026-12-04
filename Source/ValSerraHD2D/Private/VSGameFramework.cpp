#include "VSGameFramework.h"

#include "VSBattleActors.h"
#include "VSBattleDirector.h"
#include "VSHeroCharacter.h"
#include "VSPlayerController.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/Texture2D.h"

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

void AVSHUD::DrawVictoryPortrait(const AVSBattleDirector* Dir, float A, UFont* Large, UFont* Medium, UFont* Small)
{
	const float W = Canvas->ClipX;
	const float H = Canvas->ClipY;
	const float M = 28.f * UIScale;
	const float Ease = 1.f - FMath::Square(1.f - A);

	const float BH = 150.f * UIScale;
	const float BX = M, BY = H - M - BH, BW = W - 2.f * M;

	// Portrait en pied à gauche, glissé depuis le bord, coupé au ras de la boîte de dialogue.
	if (UTexture2D* Tex = Dir->GetVictoryPortrait())
	{
		const float DH = H * 1.06f;
		const float DW = DH * Tex->GetSizeX() / FMath::Max(1, Tex->GetSizeY());
		const float X = W * 0.03f - (1.f - Ease) * 90.f * UIScale;
		const float Y = H - DH + H * 0.08f;
		const float Visible = FMath::Clamp((BY - Y) / DH, 0.f, 1.f);
		DrawTexture(Tex, X, Y, DW, DH * Visible, 0.f, 0.f, 1.f, Visible, FLinearColor(1.f, 1.f, 1.f, A), BLEND_Translucent);
	}

	// Boîte de dialogue : nom, puis réplique affichée lettre à lettre.
	DrawRect(FLinearColor(0.03f, 0.03f, 0.06f, 0.82f * A), BX, BY, BW, BH);
	const FLinearColor Edge(0.85f, 0.72f, 0.45f, 0.9f * A);
	const float B = 2.f * UIScale;
	DrawRect(Edge, BX, BY, BW, B);
	DrawRect(Edge, BX, BY + BH - B, BW, B);
	DrawShadowedText(Dir->VictorySpeaker.ToString(), BX + 30.f * UIScale, BY + 12.f * UIScale, Large, 1.6f, FLinearColor(1.f, 0.85f, 0.5f, A));
	const FString Line = Dir->VictoryLine.ToString();
	const int32 Shown = FMath::Clamp(FMath::FloorToInt((Dir->GetVictoryPortraitTime() - 0.25f) * 40.f), 0, Line.Len());
	DrawShadowedText(Line.Left(Shown), BX + 30.f * UIScale, BY + 64.f * UIScale, Large, 2.f, FLinearColor(0.97f, 0.97f, 1.f, A));
	if (Shown == Line.Len())
	{
		const FText Hint = Dir->GetHintText();
		float TW = 0.f, TH = 0.f;
		GetTextSize(Hint.ToString(), TW, TH, Small, 1.2f * UIScale);
		DrawShadowedText(Hint.ToString(), BX + BW - TW - 24.f * UIScale, BY + BH - TH - 14.f * UIScale, Small, 1.2f, FLinearColor(1.f, 1.f, 1.f, 0.85f * A));
	}
	DrawShadowedText(TEXT("Prototype C : présentation de combat NON validée (sprites et effets provisoires)"),
		W * 0.5f, M, Small, 1.1f, FLinearColor(1.f, 0.75f, 0.5f, 0.85f));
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

	// Victoire : le portrait et la réplique remplacent les panneaux du combat.
	const float PortraitA = Dir->GetVictoryPortraitAlpha();
	if (PortraitA > 0.f)
	{
		DrawVictoryPortrait(Dir, PortraitA, Large, Medium, Small);
		return;
	}

	// --- Ennemi (haut gauche) et sa cible annoncée ---
	if (const AVSBattleCombatant* Enemy = Dir->GetEnemy())
	{
		const float PW = 380.f * UIScale, PH = 78.f * UIScale;
		DrawPanel(M, M, PW, PH);
		DrawShadowedText(Enemy->DisplayName.ToString(), M + 16.f * UIScale, M + 10.f * UIScale, Medium, 1.f, FLinearColor(1.f, 0.85f, 0.75f));
		DrawBar(M + 16.f * UIScale, M + 48.f * UIScale, PW - 32.f * UIScale, 14.f * UIScale,
			static_cast<float>(L.GetEnemyHP()) / FMath::Max(1, L.GetEnemyMaxHP()), FLinearColor(0.85f, 0.25f, 0.2f));
		const AVSBattleCombatant* Target = Dir->GetTargetHero();
		const VSLogic::EBattlePhase P = L.GetPhase();
		if (Target && L.GetNumHeroes() > 1 && P != VSLogic::EBattlePhase::Victory && P != VSLogic::EBattlePhase::Defeat && P != VSLogic::EBattlePhase::Intro)
		{
			DrawShadowedText(FString::Printf(TEXT("Vise : %s"), *Target->DisplayName.ToString()), M + 16.f * UIScale, M + PH + 8.f * UIScale,
				Small, 1.3f, FLinearColor(1.f, 0.6f, 0.45f));
		}
	}

	// --- Frise des tours (haut droite), calculée depuis la Vitesse ---
	if (L.GetPhase() != VSLogic::EBattlePhase::Victory && L.GetPhase() != VSLogic::EBattlePhase::Defeat)
	{
		int32 Order[6];
		const int32 N = L.GetTurnOrder(Order, 6);
		const float CW = 112.f * UIScale, CH = 34.f * UIScale, Gap = 6.f * UIScale;
		float X = W - M - N * (CW + Gap) + Gap;
		const float Y = M;
		DrawShadowedText(TEXT("Ordre des tours"), X, Y, Small, 1.1f, FLinearColor(0.85f, 0.8f, 0.7f, 0.9f));
		for (int32 i = 0; i < N; ++i)
		{
			const bool bEnemy = Order[i] == VSLogic::FBattleLogic::EnemyActor;
			const bool bNow = i == 0 && L.GetPhase() != VSLogic::EBattlePhase::Intro;
			const float CY = Y + 22.f * UIScale;
			DrawRect(bEnemy ? FLinearColor(0.35f, 0.08f, 0.06f, 0.8f) : FLinearColor(0.06f, 0.1f, 0.2f, 0.8f), X, CY, CW, CH);
			if (bNow)
			{
				const float B = 2.f * UIScale;
				const FLinearColor Edge(1.f, 0.85f, 0.45f, 1.f);
				DrawRect(Edge, X, CY, CW, B);
				DrawRect(Edge, X, CY + CH - B, CW, B);
				DrawRect(Edge, X, CY, B, CH);
				DrawRect(Edge, X + CW - B, CY, B, CH);
			}
			DrawShadowedText(Dir->GetActorName(Order[i]).ToString(), X + 10.f * UIScale, CY + 6.f * UIScale, Small, 1.2f,
				bEnemy ? FLinearColor(1.f, 0.75f, 0.65f) : FLinearColor(0.85f, 0.92f, 1.f));
			X += CW + Gap;
		}
	}

	// --- Groupe (bas droite) : une ligne par héros ---
	const int32 NumHeroes = Dir->GetNumHeroes();
	const float RowH = 44.f * UIScale;
	const float PW = 440.f * UIScale, PH = 20.f * UIScale + RowH * FMath::Max(NumHeroes, 1);
	const float PX = W - PW - M, PY = H - PH - M;
	if (NumHeroes > 0)
	{
		DrawPanel(PX, PY, PW, PH);
	}
	const bool bCommand = L.GetPhase() == VSLogic::EBattlePhase::Command;
	for (int32 i = 0; i < NumHeroes; ++i)
	{
		const AVSBattleCombatant* C = Dir->GetHeroAt(i);
		if (!C)
		{
			continue;
		}
		const float RY = PY + 10.f * UIScale + i * RowH;
		const bool bActive = bCommand && L.GetActiveHero() == i;
		const bool bKO = L.IsHeroKO(i);
		if (bActive)
		{
			DrawRect(FLinearColor(0.85f, 0.72f, 0.45f, 0.22f), PX + 6.f * UIScale, RY, PW - 12.f * UIScale, RowH - 4.f * UIScale);
		}
		const FLinearColor NameC = bKO ? FLinearColor(0.55f, 0.55f, 0.6f) : bActive ? FLinearColor(1.f, 0.92f, 0.6f) : FLinearColor(0.95f, 0.95f, 1.f);
		FString Name = C->DisplayName.ToString();
		if (bKO) Name += TEXT("  K.O.");
		else if (L.IsHeroDefending(i) && L.GetPhase() != VSLogic::EBattlePhase::Victory) Name += TEXT("  (garde)");
		DrawShadowedText(Name, PX + 18.f * UIScale, RY + 6.f * UIScale, Small, 1.35f, NameC);
		DrawShadowedText(FString::Printf(TEXT("PV %d / %d"), L.GetHeroHP(i), L.GetHeroMaxHP(i)), PX + PW - 140.f * UIScale, RY + 6.f * UIScale, Small, 1.2f,
			FLinearColor(0.9f, 1.f, 0.9f));
		DrawBar(PX + 190.f * UIScale, RY + 14.f * UIScale, PW - 345.f * UIScale, 10.f * UIScale,
			static_cast<float>(L.GetHeroHP(i)) / FMath::Max(1, L.GetHeroMaxHP(i)), FLinearColor(0.35f, 0.85f, 0.45f));
	}

	// --- Commandes du héros actif (au-dessus du groupe) ---
	if (bCommand)
	{
		const AVSBattleCombatant* Active = Dir->GetActiveHero();
		const TArray<FText> Labels = AVSBattleDirector::GetCommandLabels();
		const float CW = 300.f * UIScale, CH = 52.f * UIScale + Labels.Num() * 44.f * UIScale;
		const float CX = W - CW - M, CY = PY - CH - 12.f * UIScale;
		DrawPanel(CX, CY, CW, CH);
		DrawShadowedText(Active ? Active->DisplayName.ToString() : FString(), CX + 18.f * UIScale, CY + 10.f * UIScale, Small, 1.5f, FLinearColor(1.f, 0.92f, 0.6f));
		for (int32 i = 0; i < Labels.Num(); ++i)
		{
			const bool bSel = i == Dir->GetMenuIndex();
			const float LY = CY + (50.f + i * 44.f) * UIScale;
			if (bSel)
			{
				DrawRect(FLinearColor(0.85f, 0.72f, 0.45f, 0.25f), CX + 12.f * UIScale, LY - 4.f * UIScale, CW - 24.f * UIScale, 40.f * UIScale);
			}
			DrawShadowedText(FString(bSel ? TEXT("> ") : TEXT("   ")) + Labels[i].ToString(), CX + 22.f * UIScale, LY, Medium, 1.f,
				bSel ? FLinearColor(1.f, 0.92f, 0.6f) : FLinearColor(0.8f, 0.8f, 0.85f));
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
