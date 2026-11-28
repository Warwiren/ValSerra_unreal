// Val'Serra HD-2D — logique pure (sans dépendance Unreal).
//
// Ce fichier est volontairement écrit en C++ standard : il est compilé à la fois
// par Unreal (module ValSerraHD2D) et par le banc de test hors moteur
// Tools/logic_tests (clang/gcc), ce qui permet de vérifier la logique d'animation
// et de combat même sans Unreal Engine.
#pragma once

#include <cmath>
#include <cstdint>

namespace VSLogic
{
	// ------------------------------------------------------------------
	// Animation de sprite (planche régulière : Columns x Rows cellules)
	// ------------------------------------------------------------------
	struct FSpriteAnim
	{
		int Row = 0;
		int FirstColumn = 0;
		int NumFrames = 1;
		float FramesPerSecond = 8.f;
		bool bLoop = true;
	};

	/** Indice local (0..NumFrames-1) de l'image à afficher après Time secondes. */
	inline int LocalFrame(const FSpriteAnim& Anim, float Time)
	{
		const int N = Anim.NumFrames > 0 ? Anim.NumFrames : 1;
		if (Time < 0.f || Anim.FramesPerSecond <= 0.f)
		{
			return 0;
		}
		const int Raw = static_cast<int>(std::floor(Time * Anim.FramesPerSecond));
		if (Anim.bLoop)
		{
			return Raw % N;
		}
		return Raw < N ? Raw : N - 1;
	}

	/** Indice global de cellule dans la planche (ligne * colonnes + colonne). */
	inline int SheetFrame(const FSpriteAnim& Anim, float Time, int Columns)
	{
		return Anim.Row * Columns + Anim.FirstColumn + LocalFrame(Anim, Time);
	}

	inline bool IsFinished(const FSpriteAnim& Anim, float Time)
	{
		if (Anim.bLoop || Anim.FramesPerSecond <= 0.f)
		{
			return false;
		}
		return Time * Anim.FramesPerSecond >= static_cast<float>(Anim.NumFrames);
	}

	// ------------------------------------------------------------------
	// Orientation du personnage (3 vues dessinées + miroir horizontal)
	// ------------------------------------------------------------------
	enum class EFacing : uint8_t
	{
		Down = 0, // vers la caméra
		Up = 1,   // dos à la caméra
		Side = 2  // profil (dessiné vers la droite, miroir pour la gauche)
	};

	struct FFacingState
	{
		EFacing Facing = EFacing::Down;
		bool bFlipX = false;
	};

	/**
	 * Choisit la vue à partir de l'entrée en espace écran (X = droite, Y = haut/profondeur).
	 * Les profils sont privilégiés en diagonale (lisibilité HD-2D), avec une hystérésis
	 * pour éviter le clignotement entre deux vues.
	 */
	inline FFacingState ComputeFacing(float InputX, float InputY, const FFacingState& Previous,
	                                  float DeadZone = 0.15f, float SideBias = 0.85f)
	{
		const float Ax = std::fabs(InputX);
		const float Ay = std::fabs(InputY);
		if (Ax < DeadZone && Ay < DeadZone)
		{
			return Previous;
		}

		FFacingState Out = Previous;
		// Hystérésis : on garde la vue précédente si l'axe dominant n'est pas net.
		const float Bias = (Previous.Facing == EFacing::Side) ? SideBias * 0.8f : SideBias;
		if (Ax >= Ay * Bias)
		{
			Out.Facing = EFacing::Side;
			Out.bFlipX = InputX < 0.f;
		}
		else
		{
			Out.Facing = InputY > 0.f ? EFacing::Up : EFacing::Down;
			Out.bFlipX = false;
		}
		return Out;
	}

	// ------------------------------------------------------------------
	// Rencontre de combat démonstrative (1 héros contre 1 adversaire)
	// ------------------------------------------------------------------
	enum class EBattlePhase : uint8_t
	{
		Intro,
		Command,      // attente d'un ordre du joueur
		HeroAdvance,  // le héros s'élance
		HeroStrike,   // animation d'attaque, impact à HitMoment
		HeroReturn,
		EnemyAdvance,
		EnemyStrike,
		EnemyReturn,
		Victory,
		Defeat
	};

	enum class ECommand : uint8_t
	{
		Attack,
		Defend
	};

	enum EBattleEvent : uint32_t
	{
		BE_None = 0,
		BE_PhaseChanged = 1u << 0,
		BE_EnemyHit = 1u << 1,
		BE_HeroHit = 1u << 2,
		BE_EnemyKO = 1u << 3,
		BE_HeroKO = 1u << 4
	};

	struct FBattleTuning
	{
		float IntroTime = 1.2f;
		float AdvanceTime = 0.35f;
		float StrikeTime = 0.65f;
		float HitMoment = 0.30f; // secondes après le début de la frappe
		float ReturnTime = 0.45f;
		float EnemyDelay = 0.35f; // pause avant la riposte
		int HeroAttack = 34;
		int EnemyAttack = 18;
	};

	class FBattleLogic
	{
	public:
		explicit FBattleLogic(const FBattleTuning& InTuning = FBattleTuning(), int InHeroHP = 100, int InEnemyHP = 100)
			: Tuning(InTuning), HeroMaxHP(InHeroHP), EnemyMaxHP(InEnemyHP), HeroHP(InHeroHP), EnemyHP(InEnemyHP)
		{
		}

		EBattlePhase GetPhase() const { return Phase; }
		float GetPhaseTime() const { return PhaseTime; }
		int GetHeroHP() const { return HeroHP; }
		int GetEnemyHP() const { return EnemyHP; }
		int GetHeroMaxHP() const { return HeroMaxHP; }
		int GetEnemyMaxHP() const { return EnemyMaxHP; }
		int GetLastDamage() const { return LastDamage; }
		bool IsHeroDefending() const { return bHeroDefending; }
		int GetTurn() const { return Turn; }

		/** Progression normalisée 0..1 de la phase courante (pour les déplacements). */
		float GetPhaseAlpha() const
		{
			const float D = PhaseDuration(Phase);
			if (D <= 0.f)
			{
				return 1.f;
			}
			const float A = PhaseTime / D;
			return A < 0.f ? 0.f : (A > 1.f ? 1.f : A);
		}

		/** Renvoie false si l'ordre n'est pas accepté (hors phase Command). */
		bool IssueCommand(ECommand Command)
		{
			if (Phase != EBattlePhase::Command)
			{
				return false;
			}
			if (Command == ECommand::Defend)
			{
				bHeroDefending = true;
				PendingEvents |= Enter(EBattlePhase::EnemyAdvance);
			}
			else
			{
				bHeroDefending = false;
				PendingEvents |= Enter(EBattlePhase::HeroAdvance);
			}
			return true;
		}

		/** Fait avancer la rencontre ; renvoie un masque d'EBattleEvent. */
		uint32_t Tick(float DeltaSeconds)
		{
			uint32_t Events = PendingEvents;
			PendingEvents = BE_None;
			if (DeltaSeconds <= 0.f)
			{
				return Events;
			}

			const float Before = PhaseTime;
			PhaseTime += DeltaSeconds;

			switch (Phase)
			{
			case EBattlePhase::Intro:
				if (PhaseTime >= Tuning.IntroTime) Events |= Enter(EBattlePhase::Command);
				break;
			case EBattlePhase::Command:
				break;
			case EBattlePhase::HeroAdvance:
				if (PhaseTime >= Tuning.AdvanceTime) Events |= Enter(EBattlePhase::HeroStrike);
				break;
			case EBattlePhase::HeroStrike:
				if (Before < Tuning.HitMoment && PhaseTime >= Tuning.HitMoment)
				{
					LastDamage = Tuning.HeroAttack;
					EnemyHP = EnemyHP > LastDamage ? EnemyHP - LastDamage : 0;
					Events |= BE_EnemyHit;
					if (EnemyHP == 0) Events |= BE_EnemyKO;
				}
				if (PhaseTime >= Tuning.StrikeTime) Events |= Enter(EBattlePhase::HeroReturn);
				break;
			case EBattlePhase::HeroReturn:
				if (PhaseTime >= Tuning.ReturnTime)
				{
					Events |= Enter(EnemyHP == 0 ? EBattlePhase::Victory : EBattlePhase::EnemyAdvance);
				}
				break;
			case EBattlePhase::EnemyAdvance:
				if (PhaseTime >= Tuning.EnemyDelay + Tuning.AdvanceTime) Events |= Enter(EBattlePhase::EnemyStrike);
				break;
			case EBattlePhase::EnemyStrike:
				if (Before < Tuning.HitMoment && PhaseTime >= Tuning.HitMoment)
				{
					LastDamage = bHeroDefending ? Tuning.EnemyAttack / 2 : Tuning.EnemyAttack;
					HeroHP = HeroHP > LastDamage ? HeroHP - LastDamage : 0;
					Events |= BE_HeroHit;
					if (HeroHP == 0) Events |= BE_HeroKO;
				}
				if (PhaseTime >= Tuning.StrikeTime) Events |= Enter(EBattlePhase::EnemyReturn);
				break;
			case EBattlePhase::EnemyReturn:
				if (PhaseTime >= Tuning.ReturnTime)
				{
					bHeroDefending = false;
					++Turn;
					Events |= Enter(HeroHP == 0 ? EBattlePhase::Defeat : EBattlePhase::Command);
				}
				break;
			case EBattlePhase::Victory:
			case EBattlePhase::Defeat:
				break;
			}
			return Events;
		}

		float PhaseDuration(EBattlePhase P) const
		{
			switch (P)
			{
			case EBattlePhase::Intro: return Tuning.IntroTime;
			case EBattlePhase::HeroAdvance: return Tuning.AdvanceTime;
			case EBattlePhase::HeroStrike: return Tuning.StrikeTime;
			case EBattlePhase::HeroReturn: return Tuning.ReturnTime;
			case EBattlePhase::EnemyAdvance: return Tuning.EnemyDelay + Tuning.AdvanceTime;
			case EBattlePhase::EnemyStrike: return Tuning.StrikeTime;
			case EBattlePhase::EnemyReturn: return Tuning.ReturnTime;
			default: return 0.f;
			}
		}

		const FBattleTuning& GetTuning() const { return Tuning; }

	private:
		uint32_t Enter(EBattlePhase Next)
		{
			Phase = Next;
			PhaseTime = 0.f;
			return BE_PhaseChanged;
		}

		FBattleTuning Tuning;
		EBattlePhase Phase = EBattlePhase::Intro;
		float PhaseTime = 0.f;
		int HeroMaxHP;
		int EnemyMaxHP;
		int HeroHP;
		int EnemyHP;
		int LastDamage = 0;
		int Turn = 1;
		bool bHeroDefending = false;
		uint32_t PendingEvents = BE_None;
	};

	/** Courbe d'accélération douce utilisée pour les élans de combat. */
	inline float EaseInOutCubic(float T)
	{
		T = T < 0.f ? 0.f : (T > 1.f ? 1.f : T);
		return T < 0.5f ? 4.f * T * T * T : 1.f - std::pow(-2.f * T + 2.f, 3.f) / 2.f;
	}
}
