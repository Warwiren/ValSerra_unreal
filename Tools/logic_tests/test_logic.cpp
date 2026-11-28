// Banc de test hors moteur : compile Source/ValSerraHD2D/Public/VSCoreLogic.h
// avec un compilateur C++17 standard (clang/gcc/MSVC). Voir Tools/logic_tests/run.sh
#include "../../Source/ValSerraHD2D/Public/VSCoreLogic.h"
#include <cstdio>

static int Failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::printf("ECHEC %s:%d  %s\n", __FILE__, __LINE__, #cond); ++Failures; } } while (0)

using namespace VSLogic;

static void RunUntilCommandOrEnd(FBattleLogic& L, int& Steps, uint32_t& Seen)
{
	while (L.GetPhase() != EBattlePhase::Command && L.GetPhase() != EBattlePhase::Victory
		&& L.GetPhase() != EBattlePhase::Defeat && Steps++ < 100000)
	{
		Seen |= L.Tick(1.f / 60.f);
	}
}

int main()
{
	// --- Animation ---
	const FSpriteAnim Walk{3, 0, 6, 10.f, true};
	CHECK(SheetFrame(Walk, 0.f, 8) == 24);
	CHECK(SheetFrame(Walk, 0.15f, 8) == 25);
	CHECK(SheetFrame(Walk, 0.65f, 8) == 24);
	CHECK(!IsFinished(Walk, 100.f));
	const FSpriteAnim Attack{6, 0, 6, 14.f, false};
	CHECK(SheetFrame(Attack, 10.f, 8) == 53);
	CHECK(IsFinished(Attack, 0.5f));
	CHECK(!IsFinished(Attack, 0.2f));
	const FSpriteAnim Guard{7, 3, 2, 4.f, true};
	CHECK(SheetFrame(Guard, 0.3f, 8) == 60);
	CHECK(SheetFrame(Guard, -1.f, 8) == 59);

	// --- Orientation ---
	FFacingState S;
	S = ComputeFacing(1.f, 0.f, S);   CHECK(S.Facing == EFacing::Side && !S.bFlipX);
	S = ComputeFacing(-1.f, 0.f, S);  CHECK(S.Facing == EFacing::Side && S.bFlipX);
	S = ComputeFacing(0.f, 1.f, S);   CHECK(S.Facing == EFacing::Up && !S.bFlipX);
	S = ComputeFacing(0.f, -1.f, S);  CHECK(S.Facing == EFacing::Down);
	S = ComputeFacing(0.f, 0.f, S);   CHECK(S.Facing == EFacing::Down);
	S = ComputeFacing(0.7f, 0.7f, S); CHECK(S.Facing == EFacing::Side); // diagonale -> profil
	S = ComputeFacing(0.6f, 0.8f, S); CHECK(S.Facing == EFacing::Side); // hystérésis
	S = ComputeFacing(0.3f, 0.9f, S); CHECK(S.Facing == EFacing::Up);

	// --- Combat ---
	FBattleLogic L;
	int Steps = 0;
	uint32_t Seen = 0;
	CHECK(!L.IssueCommand(ECommand::Attack)); // refusé pendant l'intro
	RunUntilCommandOrEnd(L, Steps, Seen);
	CHECK(L.GetPhase() == EBattlePhase::Command);
	CHECK(L.IssueCommand(ECommand::Attack));
	RunUntilCommandOrEnd(L, Steps, Seen);
	CHECK((Seen & BE_EnemyHit) && (Seen & BE_HeroHit));
	CHECK(L.GetEnemyHP() == 66);
	CHECK(L.GetHeroHP() == 82);
	CHECK(L.GetTurn() == 2);
	Seen = 0;
	L.IssueCommand(ECommand::Defend);
	RunUntilCommandOrEnd(L, Steps, Seen);
	CHECK(!(Seen & BE_EnemyHit));
	CHECK(L.GetHeroHP() == 73);
	int Attacks = 0;
	Seen = 0;
	while (L.GetPhase() == EBattlePhase::Command && Attacks < 10)
	{
		L.IssueCommand(ECommand::Attack);
		++Attacks;
		RunUntilCommandOrEnd(L, Steps, Seen);
	}
	CHECK(L.GetPhase() == EBattlePhase::Victory);
	CHECK(Seen & BE_EnemyKO);
	CHECK(L.GetEnemyHP() == 0);
	CHECK(Attacks == 2);
	CHECK(L.GetHeroHP() == 55);

	// Un seul impact par frappe, même avec de grands pas de temps.
	FBattleLogic L2;
	int Hits = 0;
	for (int i = 0; i < 2000 && L2.GetPhase() != EBattlePhase::Command; ++i) L2.Tick(0.05f);
	L2.IssueCommand(ECommand::Attack);
	for (int i = 0; i < 2000 && L2.GetPhase() != EBattlePhase::EnemyAdvance; ++i)
	{
		if (L2.Tick(0.2f) & BE_EnemyHit) ++Hits;
	}
	CHECK(Hits == 1);

	// Défaite possible.
	FBattleTuning Hard; Hard.EnemyAttack = 200;
	FBattleLogic L3(Hard);
	int S3 = 0; uint32_t Seen3 = 0;
	RunUntilCommandOrEnd(L3, S3, Seen3);
	L3.IssueCommand(ECommand::Attack);
	RunUntilCommandOrEnd(L3, S3, Seen3);
	CHECK(L3.GetPhase() == EBattlePhase::Defeat && (Seen3 & BE_HeroKO));

	CHECK(EaseInOutCubic(0.f) == 0.f && EaseInOutCubic(1.f) == 1.f);
	CHECK(EaseInOutCubic(0.5f) > 0.49f && EaseInOutCubic(0.5f) < 0.51f);

	std::printf(Failures == 0 ? "OK : toutes les assertions de logique passent\n" : "%d echec(s)\n", Failures);
	return Failures == 0 ? 0 : 1;
}
