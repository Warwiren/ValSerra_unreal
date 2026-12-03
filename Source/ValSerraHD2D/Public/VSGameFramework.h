// Val'Serra HD-2D — modes de jeu et HUD provisoire (Canvas, sans asset UMG).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "VSGameFramework.generated.h"

class UFont;

UCLASS()
class VALSERRAHD2D_API AVSExplorationGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	AVSExplorationGameMode();
};

UCLASS()
class VALSERRAHD2D_API AVSBattleGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	AVSBattleGameMode();
};

/** Interface volontairement sobre et provisoire : elle sert à juger la lisibilité, pas le style final. */
UCLASS()
class VALSERRAHD2D_API AVSHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

private:
	void DrawExploration();
	void DrawBattle();
	void DrawVictoryPortrait(const class AVSBattleDirector* Dir, float Alpha, UFont* Large, UFont* Medium, UFont* Small);
	void DrawShadowedText(const FString& Text, float X, float Y, UFont* Font, float Scale, const FLinearColor& Color);
	void DrawPanel(float X, float Y, float W, float H);
	void DrawBar(float X, float Y, float W, float H, float Ratio, const FLinearColor& Color);

	float UIScale = 1.f;
};
