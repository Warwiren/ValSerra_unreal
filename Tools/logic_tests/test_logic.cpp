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

	// --- Groupe : Aren (vitesse 10), Ilya (12) contre le Ronceux (9) ---
	{
		const FBattlerStats Party[2] = {{100, 34, 10}, {90, 20, 12}};
		FBattleLogic P(FBattleTuning(), Party, 2, FBattlerStats{100, 18, 9});
		CHECK(P.GetNumHeroes() == 2);
		int Order[8];
		CHECK(P.GetTurnOrder(Order, 4) == 4);
		CHECK(Order[0] == 1 && Order[1] == 0 && Order[2] == FBattleLogic::EnemyActor && Order[3] == 1);
		int St = 0; uint32_t Sn = 0;
		RunUntilCommandOrEnd(P, St, Sn);
		CHECK(P.GetPhase() == EBattlePhase::Command && P.GetActiveHero() == 1); // Ilya, la plus rapide
		CHECK(P.GetEnemyTarget() == 0);                                          // cible annoncée : Aren
		CHECK(P.GetTurnOrder(Order, 3) == 3 && Order[0] == 1 && Order[1] == 0);
		P.IssueCommand(ECommand::Attack);
		RunUntilCommandOrEnd(P, St, Sn);
		CHECK(P.GetEnemyHP() == 80 && P.GetLastStriker() == 1);
		CHECK(P.GetActiveHero() == 0); // puis Aren
		P.IssueCommand(ECommand::Defend);
		Sn = 0;
		RunUntilCommandOrEnd(P, St, Sn); // l'ennemi frappe Aren qui se défend
		CHECK((Sn & BE_HeroHit) && P.GetHeroHP(0) == 91 && P.GetHeroHP(1) == 90);
		CHECK(P.GetTurn() == 2 && P.GetActiveHero() == 1);
		CHECK(P.GetEnemyTarget() == 1); // rotation : Ilya au round 2
		CHECK(!P.IsHeroDefending(1));
		P.IssueCommand(ECommand::Attack);
		RunUntilCommandOrEnd(P, St, Sn);
		CHECK(P.GetActiveHero() == 0 && !P.IsHeroDefending(0)); // la défense a pris fin au tour d'Aren
		P.IssueCommand(ECommand::Attack);
		RunUntilCommandOrEnd(P, St, Sn);
		CHECK(P.GetHeroHP(1) == 72 && P.GetEnemyHP() == 26);
		while (P.GetPhase() == EBattlePhase::Command)
		{
			P.IssueCommand(ECommand::Attack);
			RunUntilCommandOrEnd(P, St, Sn);
		}
		CHECK(P.GetPhase() == EBattlePhase::Victory && P.GetLastStriker() == 0); // Ilya 20 puis Aren 34 : coup final d'Aren
	}
	// Un héros K.O. passe ses tours ; défaite quand tous le sont.
	{
		const FBattlerStats Party[2] = {{10, 34, 10}, {10, 20, 12}};
		FBattleLogic P(FBattleTuning(), Party, 2, FBattlerStats{500, 18, 9});
		int St = 0; uint32_t Sn = 0;
		RunUntilCommandOrEnd(P, St, Sn);
		P.IssueCommand(ECommand::Defend); // Ilya
		RunUntilCommandOrEnd(P, St, Sn);
		P.IssueCommand(ECommand::Attack); // Aren
		Sn = 0;
		RunUntilCommandOrEnd(P, St, Sn);
		CHECK((Sn & BE_HeroKO) && P.IsHeroKO(0) && P.GetPhase() == EBattlePhase::Command);
		int Order[8];
		const int N = P.GetTurnOrder(Order, 6);
		bool bArenListed = false;
		for (int I = 0; I < N; ++I) bArenListed |= Order[I] == 0;
		CHECK(!bArenListed);
		CHECK(P.GetActiveHero() == 1 && P.GetEnemyTarget() == 1);
		P.IssueCommand(ECommand::Attack);
		RunUntilCommandOrEnd(P, St, Sn);
		CHECK(P.GetPhase() == EBattlePhase::Defeat);
	}

	// --- Piste de suivi ---
	{
		FFollowTrail T(10.f);
		float X, Y, Z;
		CHECK(!T.Sample(0, 0, 0, 50, X, Y, Z));
		T.Reset(0, 0, 0);
		for (int I = 1; I <= 30; ++I) T.Push(I * 10.f, 0, 0);   // 300 cm vers +X
		for (int I = 1; I <= 30; ++I) T.Push(300.f, I * 10.f, 0); // puis 300 cm vers +Y
		CHECK(T.Sample(300, 300, 0, 100, X, Y, Z) && std::fabs(X - 300.f) < 0.01f && std::fabs(Y - 200.f) < 0.01f);
		CHECK(T.Sample(300, 300, 0, 350, X, Y, Z) && std::fabs(X - 250.f) < 0.01f && std::fabs(Y) < 0.01f); // suit le virage
		CHECK(T.Sample(300, 300, 0, 5000, X, Y, Z) && X == 0.f && Y == 0.f);                                  // piste trop courte
		T.Push(301.f, 300.f, 0);            // moins que l'espacement : ignoré
		CHECK(T.Num() == 61);
		CHECK(T.Sample(305, 300, 0, 5, X, Y, Z) && std::fabs(X - 300.f) < 0.01f); // meneur entre deux points
		FFollowTrail Big(1.f);
		Big.Reset(0, 0, 0);
		for (int I = 1; I < 2000; ++I) Big.Push(static_cast<float>(I), 0, 0); // dépasse la capacité
		CHECK(Big.Num() == FFollowTrail::Capacity);
		CHECK(Big.Sample(1999, 0, 0, 100, X, Y, Z) && std::fabs(X - 1899.f) < 0.01f);
	}

	CHECK(EaseInOutCubic(0.f) == 0.f && EaseInOutCubic(1.f) == 1.f);
	CHECK(EaseInOutCubic(0.5f) > 0.49f && EaseInOutCubic(0.5f) < 0.51f);

	std::printf(Failures == 0 ? "OK : toutes les assertions de logique passent\n" : "%d echec(s)\n", Failures);
	return Failures == 0 ? 0 : 1;
}
