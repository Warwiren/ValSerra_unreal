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
	// Piste de suivi : les compagnons d'exploration marchent dans les pas du meneur
	// ------------------------------------------------------------------
	/**
	 * Mémorise le chemin du meneur (un point tous les Spacing cm, tampon circulaire) et rend le point situé
	 * à une distance donnée derrière lui, le long de ce chemin. Un compagnon placé à ce point suit exactement
	 * les virages du meneur et s'arrête quand il s'arrête, comme dans les JRPG en 2D.
	 */
	class FFollowTrail
	{
	public:
		static constexpr int Capacity = 512;

		explicit FFollowTrail(float InSpacing = 8.f) : Spacing(InSpacing > 0.5f ? InSpacing : 0.5f) {}

		void Reset(float X, float Y, float Z)
		{
			Count = 0;
			Head = -1;
			Append(X, Y, Z);
		}

		/** Position courante du meneur ; un point n'est gardé que tous les Spacing cm. */
		void Push(float X, float Y, float Z)
		{
			if (Count == 0)
			{
				Append(X, Y, Z);
				return;
			}
			const FPoint& L = Points[Head];
			const float DX = X - L.X, DY = Y - L.Y, DZ = Z - L.Z;
			if (DX * DX + DY * DY + DZ * DZ >= Spacing * Spacing)
			{
				Append(X, Y, Z);
			}
		}

		int Num() const { return Count; }

		/**
		 * Point situé à Distance cm derrière (LeadX, LeadY, LeadZ), en remontant la piste. Si la piste est plus
		 * courte, rend son point le plus ancien. Renvoie false si la piste est vide.
		 */
		bool Sample(float LeadX, float LeadY, float LeadZ, float Distance, float& OutX, float& OutY, float& OutZ) const
		{
			if (Count == 0)
			{
				return false;
			}
			float PX = LeadX, PY = LeadY, PZ = LeadZ;
			float Left = Distance > 0.f ? Distance : 0.f;
			for (int I = 0; I < Count; ++I)
			{
				const FPoint& Q = Points[(Head - I + Capacity) % Capacity];
				const float DX = Q.X - PX, DY = Q.Y - PY, DZ = Q.Z - PZ;
				const float Seg = std::sqrt(DX * DX + DY * DY + DZ * DZ);
				if (Seg >= Left && Seg > 0.f)
				{
					const float A = Left / Seg;
					OutX = PX + DX * A;
					OutY = PY + DY * A;
					OutZ = PZ + DZ * A;
					return true;
				}
				Left -= Seg;
				PX = Q.X; PY = Q.Y; PZ = Q.Z;
			}
			OutX = PX; OutY = PY; OutZ = PZ;
			return true;
		}

	private:
		struct FPoint { float X = 0.f, Y = 0.f, Z = 0.f; };

		void Append(float X, float Y, float Z)
		{
			Head = (Head + 1) % Capacity;
			Points[Head] = FPoint{X, Y, Z};
			Count = Count < Capacity ? Count + 1 : Capacity;
		}

		FPoint Points[Capacity];
		int Head = -1;
		int Count = 0;
		float Spacing;
	};

	// ------------------------------------------------------------------
	// Rencontre de combat : 1 à 3 héros contre 1 adversaire
	// ------------------------------------------------------------------
	// Ordre des tours calculé depuis la Vitesse au début de chaque round (CONCEPTION_COMBAT.md § 4) ; égalité :
	// les héros d'abord, dans l'ordre du groupe. L'ennemi annonce sa cible du round (rotation entre les héros
	// debout), ce qui laisse au joueur le choix de se défendre. Un héros à 0 PV est K.O. et passe ses tours ;
	// la défaite vient quand tous le sont.
	enum class EBattlePhase : uint8_t
	{
		Intro,
		Command,      // attente d'un ordre du joueur pour le héros actif
		HeroAdvance,  // le héros actif s'élance (ou vise, s'il attaque à distance)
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
		BE_HeroKO = 1u << 4,   // un héros tombe (GetEnemyTarget) ; la défaite est la phase Defeat
		BE_TurnStarted = 1u << 5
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
		int HeroSpeed = 10;
		int EnemySpeed = 9;
	};

	struct FBattlerStats
	{
		int MaxHP = 100;
		int Attack = 34;
		int Speed = 10;
	};

	class FBattleLogic
	{
	public:
		static constexpr int MaxHeroes = 3;
		static constexpr int EnemyActor = MaxHeroes; // indice de l'ennemi dans l'ordre des tours

		/** Un seul héros (démonstration historique). */
		explicit FBattleLogic(const FBattleTuning& InTuning = FBattleTuning(), int InHeroHP = 100, int InEnemyHP = 100)
			: Tuning(InTuning)
		{
			FBattlerStats H{InHeroHP, InTuning.HeroAttack, InTuning.HeroSpeed};
			FBattlerStats E{InEnemyHP, InTuning.EnemyAttack, InTuning.EnemySpeed};
			Init(&H, 1, E);
		}

		/** Groupe de 1 à 3 héros ; l'attaque de l'ennemi vient de EnemyStats.Attack. */
		FBattleLogic(const FBattleTuning& InTuning, const FBattlerStats* InHeroes, int InNumHeroes, const FBattlerStats& EnemyStats)
			: Tuning(InTuning)
		{
			Init(InHeroes, InNumHeroes, EnemyStats);
		}

		EBattlePhase GetPhase() const { return Phase; }
		float GetPhaseTime() const { return PhaseTime; }
		int GetNumHeroes() const { return NumHeroes; }
		int GetHeroHP(int I = 0) const { return Valid(I) ? HeroHP[I] : 0; }
		int GetHeroMaxHP(int I = 0) const { return Valid(I) ? Heroes[I].MaxHP : 0; }
		bool IsHeroDefending(int I) const { return Valid(I) && bDefending[I]; }
		bool IsHeroKO(int I) const { return !Valid(I) || HeroHP[I] <= 0; }
		int GetEnemyHP() const { return EnemyHP; }
		int GetEnemyMaxHP() const { return Enemy.MaxHP; }
		int GetLastDamage() const { return LastDamage; }
		/** Round en cours (commence à 1). */
		int GetTurn() const { return Turn; }
		/** Héros qui reçoit l'ordre ou qui frappe (phases Command et Hero*). */
		int GetActiveHero() const { return ActiveHero; }
		/** Cible annoncée de l'ennemi pour ce round (ou visée pendant les phases Enemy*). */
		int GetEnemyTarget() const { return EnemyTarget; }
		/** La cible de la frappe ennemie en cours se défend-elle ? */
		bool IsTargetDefending() const { return IsHeroDefending(EnemyTarget); }
		/** Dernier héros à avoir frappé l'ennemi (porteur du coup final en victoire). */
		int GetLastStriker() const { return LastStriker; }

		/**
		 * Frise des prochains tours : indices d'acteurs (0..NumHeroes-1 = héros, EnemyActor = ennemi), à partir
		 * de celui qui agit maintenant ; les héros K.O. sont omis. Renvoie le nombre écrit (au plus Max).
		 */
		int GetTurnOrder(int* Out, int Max) const
		{
			int N = 0;
			int Cursor = (Phase == EBattlePhase::Intro || OrderCursor == 0) ? OrderCursor : OrderCursor - 1;
			int Round[MaxHeroes + 1];
			int RoundSize = NumActors();
			for (int I = 0; I < RoundSize; ++I) Round[I] = Order[I];
			for (int Guard = 0; N < Max && Guard < 4 * (MaxHeroes + 1); ++Guard)
			{
				if (Cursor >= RoundSize)
				{
					BuildOrder(Round);
					Cursor = 0;
				}
				const int A = Round[Cursor++];
				if (A == EnemyActor || !IsHeroKO(A))
				{
					Out[N++] = A;
				}
			}
			return N;
		}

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
				bDefending[ActiveHero] = true; // jusqu'au prochain tour de ce héros
				PendingEvents |= NextTurn();
			}
			else
			{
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
				if (PhaseTime >= Tuning.IntroTime) Events |= NextTurn();
				break;
			case EBattlePhase::Command:
				break;
			case EBattlePhase::HeroAdvance:
				if (PhaseTime >= Tuning.AdvanceTime) Events |= Enter(EBattlePhase::HeroStrike);
				break;
			case EBattlePhase::HeroStrike:
				if (Before < Tuning.HitMoment && PhaseTime >= Tuning.HitMoment)
				{
					LastDamage = Heroes[ActiveHero].Attack;
					EnemyHP = EnemyHP > LastDamage ? EnemyHP - LastDamage : 0;
					LastStriker = ActiveHero;
					Events |= BE_EnemyHit;
					if (EnemyHP == 0) Events |= BE_EnemyKO;
				}
				if (PhaseTime >= Tuning.StrikeTime) Events |= Enter(EBattlePhase::HeroReturn);
				break;
			case EBattlePhase::HeroReturn:
				if (PhaseTime >= Tuning.ReturnTime)
				{
					Events |= EnemyHP == 0 ? Enter(EBattlePhase::Victory) : NextTurn();
				}
				break;
			case EBattlePhase::EnemyAdvance:
				if (PhaseTime >= Tuning.EnemyDelay + Tuning.AdvanceTime) Events |= Enter(EBattlePhase::EnemyStrike);
				break;
			case EBattlePhase::EnemyStrike:
				if (Before < Tuning.HitMoment && PhaseTime >= Tuning.HitMoment)
				{
					LastDamage = bDefending[EnemyTarget] ? Enemy.Attack / 2 : Enemy.Attack;
					int& HP = HeroHP[EnemyTarget];
					HP = HP > LastDamage ? HP - LastDamage : 0;
					Events |= BE_HeroHit;
					if (HP == 0) Events |= BE_HeroKO;
				}
				if (PhaseTime >= Tuning.StrikeTime) Events |= Enter(EBattlePhase::EnemyReturn);
				break;
			case EBattlePhase::EnemyReturn:
				if (PhaseTime >= Tuning.ReturnTime)
				{
					Events |= AllHeroesKO() ? Enter(EBattlePhase::Defeat) : NextTurn();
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
		void Init(const FBattlerStats* InHeroes, int InNumHeroes, const FBattlerStats& EnemyStats)
		{
			NumHeroes = InNumHeroes < 1 ? 1 : (InNumHeroes > MaxHeroes ? MaxHeroes : InNumHeroes);
			for (int I = 0; I < MaxHeroes; ++I)
			{
				Heroes[I] = I < NumHeroes && InHeroes ? InHeroes[I] : FBattlerStats{};
				if (Heroes[I].MaxHP < 1) Heroes[I].MaxHP = 1;
				HeroHP[I] = I < NumHeroes ? Heroes[I].MaxHP : 0;
				bDefending[I] = false;
			}
			Enemy = EnemyStats;
			if (Enemy.MaxHP < 1) Enemy.MaxHP = 1;
			EnemyHP = Enemy.MaxHP;
			BuildOrder(Order);
			OrderCursor = 0;
			TargetCursor = 0;
			PickEnemyTarget();
		}

		bool Valid(int I) const { return I >= 0 && I < NumHeroes; }
		int NumActors() const { return NumHeroes + 1; }

		bool AllHeroesKO() const
		{
			for (int I = 0; I < NumHeroes; ++I)
			{
				if (HeroHP[I] > 0) return false;
			}
			return true;
		}

		int SpeedOf(int Actor) const { return Actor == EnemyActor ? Enemy.Speed : Heroes[Actor].Speed; }

		/** Tri par Vitesse décroissante ; égalité : les héros d'abord, dans l'ordre du groupe (tri stable). */
		void BuildOrder(int* Out) const
		{
			int N = 0;
			for (int I = 0; I < NumHeroes; ++I) Out[N++] = I;
			Out[N++] = EnemyActor;
			for (int I = 1; I < N; ++I)
			{
				const int A = Out[I];
				int J = I - 1;
				while (J >= 0 && SpeedOf(Out[J]) < SpeedOf(A))
				{
					Out[J + 1] = Out[J];
					--J;
				}
				Out[J + 1] = A;
			}
		}

		/** Prochaine cible de l'ennemi : rotation entre les héros encore debout. */
		void PickEnemyTarget()
		{
			for (int K = 0; K < NumHeroes; ++K)
			{
				const int C = (TargetCursor + K) % NumHeroes;
				if (HeroHP[C] > 0)
				{
					EnemyTarget = C;
					return;
				}
			}
		}

		/** Passe à l'acteur suivant de la frise (nouveau round si besoin). */
		uint32_t NextTurn()
		{
			for (int Guard = 0; Guard < 2 * (MaxHeroes + 1); ++Guard)
			{
				if (OrderCursor >= NumActors())
				{
					++Turn;
					BuildOrder(Order);
					OrderCursor = 0;
				}
				const int A = Order[OrderCursor++];
				if (A == EnemyActor)
				{
					PickEnemyTarget(); // la cible annoncée peut être tombée entre-temps
					TargetCursor = (EnemyTarget + 1) % NumHeroes;
					return Enter(EBattlePhase::EnemyAdvance) | BE_TurnStarted;
				}
				if (HeroHP[A] > 0)
				{
					ActiveHero = A;
					bDefending[A] = false; // la défense dure jusqu'au prochain tour du héros
					PickEnemyTarget();     // cible du prochain coup ennemi, affichée pendant les ordres
					return Enter(EBattlePhase::Command) | BE_TurnStarted;
				}
			}
			return Enter(EBattlePhase::Defeat);
		}

		uint32_t Enter(EBattlePhase Next)
		{
			Phase = Next;
			PhaseTime = 0.f;
			return BE_PhaseChanged;
		}

		FBattleTuning Tuning;
		FBattlerStats Heroes[MaxHeroes];
		FBattlerStats Enemy;
		int HeroHP[MaxHeroes] = {};
		bool bDefending[MaxHeroes] = {};
		int NumHeroes = 1;
		int EnemyHP = 0;
		int Order[MaxHeroes + 1] = {};
		int OrderCursor = 0;
		int TargetCursor = 0;
		int ActiveHero = 0;
		int EnemyTarget = 0;
		int LastStriker = 0;
		EBattlePhase Phase = EBattlePhase::Intro;
		float PhaseTime = 0.f;
		int LastDamage = 0;
		int Turn = 1;
		uint32_t PendingEvents = BE_None;
	};

	/** Courbe d'accélération douce utilisée pour les élans de combat. */
	inline float EaseInOutCubic(float T)
	{
		T = T < 0.f ? 0.f : (T > 1.f ? 1.f : T);
		return T < 0.5f ? 4.f * T * T * T : 1.f - std::pow(-2.f * T + 2.f, 3.f) / 2.f;
	}
}
