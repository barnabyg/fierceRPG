#if WITH_DEV_AUTOMATION_TESTS
#include "VaultCombatGuide.h"
#include "VaultSheetWalk.h"
#include "VaultSkills.h"
#include "VaultHound.h"
#include "VaultKeeper.h"
#include "VaultSiltCrab.h"
#include "VaultTake.h"

namespace
{
using VaultSaved::FSheetWalk;

const FName LongGuard(TEXT("LongGuard")), Riposte(TEXT("Riposte")), SecondWind(TEXT("SecondWind")),
    HeavyHand(TEXT("HeavyHand")), Breaker(TEXT("Breaker")), SteadyBreath(TEXT("SteadyBreath"));

// Learns skills on the sheet, and keeps them through a retry and a load.
class FSheetLearn final : public FSheetWalk
{
	using FSheetWalk::FSheetWalk;

	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			Wait(1);
			return false;
		case 1: {
			// As from an early save, with neither a name nor a class.
			auto Record = Armed(TEXT("IronSword"));
			Record.Experience.XP = 350;
			Hero->RestoreRecord(Record);
			GoTo(BeyondArch);
			Wait(.5);
			return false;
		}
		case 2:
			SavedAt(TEXT("Save with two skill points"), VaultSaved::TitleArch);
			Test.TestEqual(TEXT("Only skill points wait"), Hero->PointsWaiting(), FString(TEXT("2 skill")));
			Press({EKeys::C, EKeys::Down, EKeys::Down, EKeys::Down});
			Look(TEXT("10-Skill"));
			return false;
		case 3:
			Test.TestTrue(TEXT("The skills follow the attributes"),
			              Details().Groups.Num() == 2 && Details().Groups[1].Heading == TEXT("Skills") &&
			                  Details().Groups[1].FirstRow == 3 &&
			                  Details().Groups[1].Waiting == TEXT("2 to learn") &&
			                  Details().Groups[0].Waiting.IsEmpty());
			Test.TestEqual(TEXT("Down reaches the first skill"), Selected(), FString(TEXT("Long Guard")));
			Test.TestEqual(TEXT("What it does"), Details().Description,
			               FString(TEXT("Your guard lasts 100 ms longer, with a weapon or a shield.")));
			Test.TestTrue(TEXT("What it costs"), Page().Body.Contains(TEXT("2 skill points")));
			States(LongGuard, false);
			Reads(TEXT("Guard time"), TEXT("300 ms"), TEXT("400 ms"));
			Reads(TEXT("Riposte damage"), TEXT("None"));
			Press({EKeys::Enter});
			Look(TEXT("11-AskSkill"));
			return false;
		case 4:
			Asks(TEXT("Learn Long Guard?"));
			Test.TestTrue(TEXT("It says that this is for good"),
			              Page().Body.Contains(TEXT("1 of your 2 skill points")) &&
			                  Page().Body.Contains(TEXT("cannot be undone")));
			Reads(TEXT("Guard time"), TEXT("300 ms"), TEXT("400 ms"));
			Press({EKeys::Enter});
			return false;
		case 5:
			States(LongGuard, false);
			Press({EKeys::Enter, EKeys::Down, EKeys::Escape});
			return false;
		case 6:
			OnSheet();
			States(LongGuard, false);
			Press({EKeys::E, EKeys::Down, EKeys::E});
			return false;
		case 7:
			OnSheet();
			States(LongGuard, true);
			Reads(TEXT("Guard time"), TEXT("400 ms"));
			Test.TestEqual(TEXT("One point is left"), Details().Groups[1].Waiting,
			               FString(TEXT("1 to learn")));
			Spend();
			return false;
		case 8:
			Test.TestEqual(TEXT("A learned skill is not offered again"), Hero->SkillPointsLeft(), 1);
			// That was one press down, and a question about the next skill.
			Asks(TEXT("Learn Riposte?"));
			Reads(TEXT("Riposte damage"), TEXT("None"), TEXT("30"));
			Test.TestTrue(TEXT("The last point"), Page().Body.Contains(TEXT("your last skill point")));
			// Defeat with the question open spends nothing, and the retry undoes what was learned since.
			Hero->Hurt(1000);
			Press({EKeys::Enter});
			return false;
		case 9:
			Wait(.5);
			return false;
		case 10:
			Test.TestTrue(TEXT("Retry gives both points back"),
			              Hero->SkillPointsLeft() == 2 && Hero->Build().Skills.IsEmpty());
			Press({EKeys::C});
			Spend(4);
			Press({EKeys::Down});
			return false;
		case 11:
			States(Riposte, true);
			Test.TestEqual(TEXT("Second Wind follows Riposte"), Selected(), FString(TEXT("Second Wind")));
			Reads(TEXT("Block refund"), TEXT("None"), TEXT("7 stamina"));
			Spend();
			Look(TEXT("12-Learned"));
			return false;
		case 12:
			States(SecondWind, true);
			Test.TestTrue(TEXT("No points are left"), Hero->SkillPointsLeft() == 0 &&
			                                              Hero->PointsWaiting().IsEmpty() &&
			                                              Details().Groups[1].Waiting.IsEmpty());
			Press({EKeys::Up, EKeys::Up});
			return false;
		case 13:
			Test.TestEqual(TEXT("When the next point comes"), Page().Body,
			               FString(TEXT("You have no skill points to spend. Level 6 brings one.")));
			Reads(TEXT("Guard time"), TEXT("300 ms"));
			Press({EKeys::Enter, EKeys::C});
			return false;
		case 14:
			Test.TestFalse(TEXT("Without a point nothing is asked"), Hero->HasMenu());
			GoTo(Square);
			Wait(.5);
			return false;
		case 15:
			GoTo(BeyondArch);
			Wait(.5);
			return false;
		case 16:
			SavedAt(TEXT("Save with two skills"), VaultSaved::TitleArch);
			Reload();
			return false;
		case 17:
			Wait(1);
			return false;
		case 18:
			Test.TestTrue(TEXT("They are still learned after loading"), Hero->HasLearned(Riposte) &&
			                                                                Hero->HasLearned(SecondWind) &&
			                                                                !Hero->HasLearned(LongGuard));
			Hero->AwardExperience(TEXT("Test.Top"), 450);
			Test.TestEqual(TEXT("The top level brings the last skill point"), Hero->PointsWaiting(),
			               FString(TEXT("2 attribute, 1 skill")));
			Look(TEXT("13-Notice"));
			return false;
		case 19:
			Hero->LearnSkill(LongGuard);
			Test.TestEqual(TEXT("Only attribute points wait once every skill point is used"),
			               Hero->PointsWaiting(), FString(TEXT("2 attribute")));
			return true;
		default:
			return true;
		}
	}
	void States(FName Skill, bool bLearned) const
	{
		const FString Label = UVaultSkills::Find(Skill)->Label;
		const int32 Row = Page().Rows.IndexOfByKey(Label);
		Test.TestTrue(FString::Printf(TEXT("%s, learned %d"), *Label, bLearned),
		              Hero->HasLearned(Skill) == bLearned && Details().Values.IsValidIndex(Row) &&
		                  Details().Values[Row] == (bLearned ? TEXT("Learned") : TEXT("Not learned")));
	}
};

// The sheet with every row it can have: the six skills of a fighter, and the longest names among the gear.
class FSheetSix final : public FSheetWalk
{
	using FSheetWalk::FSheetWalk;

	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			Wait(1);
			return false;
		case 1: {
			auto Record = Armed(TEXT("Dagger"));
			Record.Name = TEXT("Wilhelmina Frances");
			Record.Class = TEXT("Fighter");
			Record.Experience.XP = 800;
			Record.Experience.Pending = 5;
			Record.Skills = {Riposte, SecondWind};
			Hero->RestoreRecord(Record);
			Press({EKeys::C});
			return false;
		}
		case 2:
			Test.TestEqual(TEXT("Three attributes and six skills"), Page().Rows.Num(), 9);
			Press({EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down});
			Look(TEXT("14-HeavyHand"));
			return false;
		case 3:
			Test.TestEqual(TEXT("The striking skills follow"), Selected(), FString(TEXT("Heavy Hand")));
			Reads(TEXT("Power charge"), TEXT("380 ms"), TEXT("228 ms"));
			Reads(TEXT("Power stagger"), TEXT("1"));
			Press({EKeys::Down});
			Look(TEXT("15-Breaker"));
			return false;
		case 4:
			Test.TestEqual(TEXT("Then"), Selected(), FString(TEXT("Breaker")));
			Reads(TEXT("Power stagger"), TEXT("1"), TEXT("2"));
			Reads(TEXT("Stamina a second"), TEXT("25"));
			Press({EKeys::Down, EKeys::Down});
			Look(TEXT("16-SteadyBreath"));
			return false;
		case 5:
			Test.TestEqual(TEXT("Down stops at the last"), Selected(), FString(TEXT("Steady Breath")));
			Reads(TEXT("Stamina a second"), TEXT("25"), TEXT("35"));
			Press({EKeys::Enter, EKeys::Down});
			Look(TEXT("17-SixAsk"));
			return false;
		case 6:
			Asks(TEXT("Learn Steady Breath?"), 1);
			Press({EKeys::Enter});
			return false;
		default:
			Test.TestTrue(TEXT("The sixth can be learned"), Hero->HasLearned(SteadyBreath));
			Reads(TEXT("Stamina a second"), TEXT("35"));
			return true;
		}
	}
};

// The three guard skills against the echo stone, with each and without it, by the player's own keys.
// FSkillStrikes does the same for the other three.
class FSkillFight final : public FSheetWalk
{
	using FSheetWalk::FSheetWalk;

	struct FGuardCase
	{
		TSet<FName> Skills;
		const TCHAR* Weapon;
		bool bShield;
		// From the press to the blow.
		double Lead;
		const TCHAR* Prompt;
		int32 Wound, Effort;
	};
	bool Walk() override
	{
		if (Stage < 100)
			return GuardDrill();
		if (Stage < 200)
			return StrikeDrill();
		return Endings();
	}
	void Ready(const TCHAR* Weapon, bool bShield, const TSet<FName>& Skills, float Stamina = 100)
	{
		auto Record = Armed(Weapon);
		Record.Skills = Skills;
		Record.Stamina = Stamina;
		// Hold off recovery, so that the numbers stay put.
		Record.RecoveryDelay = Stamina < 100 ? 30 : 0;
		if (bShield)
			AddShield(Record);
		Hero->RestoreRecord(Record);
		if (auto* Old = Stone.Get())
			Old->GetOwner()->Destroy();
		Stone = PlaceStone();
	}
	// Call an echo. It lands .95 s later.
	void Call()
	{
		Tap(EKeys::E);
	}
	bool GuardDrill()
	{
		static const FGuardCase Cases[] = {
		    {{}, TEXT("IronSword"), false, .35, TEXT("Too early"), 20, 0},
		    {{LongGuard}, TEXT("IronSword"), false, .35, TEXT("Blocked   Long Guard"), 0, 15},
		    {{}, TEXT("Dagger"), false, .35, TEXT("Too early"), 20, 0},
		    {{LongGuard}, TEXT("Dagger"), false, .35, TEXT("Blocked   Long Guard"), 0, 15},
		    {{}, TEXT("IronSword"), true, .50, TEXT("Too early"), 20, 0},
		    {{LongGuard}, TEXT("IronSword"), true, .50, TEXT("Blocked   Long Guard"), 0, 6},
		    // It never covers someone who raises a guard as the stone starts to glow.
		    {{LongGuard}, TEXT("IronSword"), true, .75, TEXT("Too early"), 20, 0},
		    {{LongGuard}, TEXT("IronSword"), false, .15, TEXT("Blocked"), 0, 15},
		    {{}, TEXT("IronSword"), false, .15, TEXT("Blocked"), 0, 15},
		    {{SecondWind}, TEXT("IronSword"), false, .15, TEXT("Blocked   +7 stamina"), 0, 8},
		    {{SecondWind}, TEXT("Dagger"), false, .15, TEXT("Blocked   +7 stamina"), 0, 8},
		    {{SecondWind}, TEXT("IronSword"), true, .15, TEXT("Blocked   +3 stamina"), 0, 3},
		    {{Riposte}, TEXT("IronSword"), false, .15, TEXT("Blocked   Riposte ready"), 0, 15},
		    {{LongGuard, Riposte, SecondWind},
		     TEXT("IronSword"),
		     false,
		     .35,
		     TEXT("Blocked   Long Guard   +7 stamina   Riposte ready"),
		     0,
		     8}};
		const auto& Case = Cases[At];
		switch (Stage++)
		{
		case 0:
			Ready(Case.Weapon, Case.bShield, Case.Skills);
			Wait(.3);
			return false;
		case 1:
			Call();
			Wait(.95 - Case.Lead);
			return false;
		case 2:
			Test.TestEqual(TEXT("The stone answers"), HUD().InteractionPrompt(),
			               FString(TEXT("Right click at the flash")));
			SendVaultKey(Player, EKeys::RightMouseButton, true);
			Wait(Case.Lead + .1);
			return false;
		default: {
			SendVaultKey(Player, EKeys::RightMouseButton, false);
			const FString Where = FString::Printf(TEXT(" in guard case %d"), At);
			Test.TestEqual(TEXT("What the player reads") + Where, HUD().CombatPrompt(), FString(Case.Prompt));
			Test.TestEqual(TEXT("The wound") + Where, 100 - Hero->Health(), Case.Wound);
			Test.TestEqual(TEXT("The stamina spent") + Where, 100 - Hero->Stamina(),
			               static_cast<float>(Case.Effort));
			Stage = ++At < UE_ARRAY_COUNT(Cases) ? 0 : 100;
			return false;
		}
		}
	}
	enum class EDrill
	{
		// Strike at once, then again.
		Twice,
		Late,
		// Look away for the first strike.
		Miss,
		Power,
		Stow,
		Pack
	};
	// Damage of the first strike to land and the one after it.
	struct FStrikeCase
	{
		TSet<FName> Skills;
		const TCHAR* Weapon;
		EDrill Drill;
		int32 First, Second;
	};
	bool StrikeDrill()
	{
		static const FStrikeCase Cases[] = {{{}, TEXT("IronSword"), EDrill::Twice, 20, 20},
		                                    {{Riposte}, TEXT("IronSword"), EDrill::Twice, 30, 20},
		                                    {{Riposte}, TEXT("Dagger"), EDrill::Twice, 24, 14},
		                                    {{Riposte}, TEXT("Axe"), EDrill::Twice, 36, 26},
		                                    {{Riposte}, TEXT("IronSword"), EDrill::Late, 20, 20},
		                                    {{Riposte}, TEXT("IronSword"), EDrill::Miss, 20, 20},
		                                    {{Riposte}, TEXT("IronSword"), EDrill::Power, 45, 20},
		                                    {{Riposte}, TEXT("IronSword"), EDrill::Stow, 20, 20},
		                                    {{Riposte}, TEXT("IronSword"), EDrill::Pack, 20, 20}};
		const auto& Case = Cases[Strike];
		const FString Where = FString::Printf(TEXT(" in strike case %d"), Strike);
		const bool bSkill = !Case.Skills.IsEmpty();
		auto* Life = Stone.Get();
		switch (Stage++)
		{
		case 100:
			Ready(Case.Weapon, false, Case.Skills);
			Wait(.3);
			return false;
		case 101:
			Call();
			Wait(.8);
			return false;
		case 102:
			Tap(EKeys::RightMouseButton);
			Wait(.2);
			return false;
		case 103:
			Test.TestTrue(TEXT("Blocked") + Where, HUD().CombatPrompt().StartsWith(TEXT("Blocked")));
			Hero->RestoreStamina(100);
			switch (Case.Drill)
			{
			case EDrill::Late:
				Wait(.85);
				Stage = 110;
				return false;
			case EDrill::Miss:
				Player->SetControlRotation(Player->GetControlRotation() + FRotator(0, 180, 0));
				Tap(EKeys::LeftMouseButton);
				Wait(.5);
				return false;
			case EDrill::Power:
				SendVaultKey(Player, EKeys::LeftMouseButton, true);
				Wait(.6);
				return false;
			case EDrill::Stow:
				Tap(EKeys::R);
				Wait(.05);
				return false;
			case EDrill::Pack:
				Tap(EKeys::Tab);
				Wait(.05);
				return false;
			default:
				Stage = 105;
				return false;
			}
		case 104:
			if (Case.Drill == EDrill::Miss && Life)
			{
				Test.TestEqual(TEXT("The first strike misses"), HUD().CombatPrompt(), FString(TEXT("Miss")));
				LookAt(Life->GetOwner()->GetActorLocation() + FVector(0, 0, 120));
			}
			else if (Case.Drill == EDrill::Power)
			{
				Test.TestEqual(TEXT("The power cue comes first"), HUD().CombatPrompt(),
				               FString(TEXT("Power   Release")));
				SendVaultKey(Player, EKeys::LeftMouseButton, false);
				Wait(.35);
				Stage = 106;
				return false;
			}
			else
				Tap(Case.Drill == EDrill::Stow ? EKeys::R : EKeys::Tab);
			Wait(.15);
			return false;
		case 105:
			Tap(EKeys::LeftMouseButton);
			Wait(.35);
			return false;
		case 106:
			Landed(TEXT("The first strike") + Where, Case.First);
			Test.TestEqual(TEXT("Only a riposte says so") + Where,
			               HUD().CombatPrompt().Contains(TEXT("Riposte")),
			               bSkill && Case.Drill == EDrill::Twice);
			Wait(.55);
			return false;
		case 107:
			Tap(EKeys::LeftMouseButton);
			Wait(.35);
			return false;
		case 108:
			Landed(TEXT("The second strike") + Where, Case.First + Case.Second);
			Stage = ++Strike < UE_ARRAY_COUNT(Cases) ? 100 : 200;
			return false;
		case 110:
			// The words about the block have gone by now.
			Test.TestEqual(TEXT("The cue stays while the bonus does"), HUD().CombatPrompt(),
			               FString(TEXT("Riposte ready")));
			Wait(.75);
			return false;
		default:
			Test.TestEqual(TEXT("And goes with it"), HUD().CombatPrompt(), FString());
			Stage = 105;
			return false;
		}
	}
	void Landed(const FString& What, int32 Damage) const
	{
		Test.TestEqual(What, Suffered(Stone), Damage);
	}
	bool Endings()
	{
		switch (Stage++)
		{
		case 200:
			// Spending the last of the stamina still exhausts, whatever comes back.
			Ready(TEXT("IronSword"), false, {SecondWind}, 15);
			Wait(.1);
			return false;
		case 201:
			Tap(EKeys::RightMouseButton);
			Wait(.1);
			return false;
		case 202:
			Hero->ReceiveImpact(20);
			Test.TestTrue(TEXT("A block with the last stamina works and exhausts"),
			              Hero->Health() == 100 && Hero->Stamina() == 7 && Hero->IsExhausted());
			// Nor does it pay for a block that the player cannot afford.
			Ready(TEXT("IronSword"), false, {SecondWind}, 14);
			Wait(.6);
			return false;
		case 203:
			Tap(EKeys::RightMouseButton);
			Wait(.1);
			return false;
		case 204:
			Hero->ReceiveImpact(20);
			Test.TestTrue(TEXT("The full cost is needed"),
			              Hero->Health() == 80 && Hero->Stamina() == 14 &&
			                  HUD().CombatPrompt() == TEXT("Guard exhausted"));
			{
				auto Record = Armed(TEXT("IronSword"));
				Record.Experience.XP = 100;
				Hero->RestoreRecord(Record);
			}
			Wait(.6);
			return false;
		case 205:
			Tap(EKeys::RightMouseButton);
			Wait(.1);
			return false;
		case 206:
			Test.TestEqual(TEXT("A guard is up"), HUD().CombatPrompt(), FString(TEXT("Blocking")));
			Hero->LearnSkill(LongGuard);
			Test.TestTrue(TEXT("It was learned"), Hero->HasLearned(LongGuard));
			Wait(.25);
			return false;
		case 207:
			Hero->ReceiveImpact(20);
			Test.TestEqual(TEXT("A guard already up keeps its time"), HUD().CombatPrompt(),
			               FString(TEXT("Too early")));
			// Save beyond the arch with a riposte learned.
			Ready(TEXT("IronSword"), false, {Riposte});
			GoTo(Square);
			Wait(.5);
			return false;
		case 208:
			GoTo(BeyondArch);
			Wait(.5);
			return false;
		case 209:
			SavedAt(TEXT("Save with a skill"), VaultSaved::TitleArch);
			Tap(EKeys::RightMouseButton);
			Wait(.1);
			return false;
		case 210:
			Hero->ReceiveImpact(20);
			Test.TestTrue(TEXT("A riposte is ready"), HUD().CombatPrompt().Contains(TEXT("Riposte ready")));
			Hero->Hurt(1000);
			Tap(EKeys::Enter);
			Wait(.1);
			return false;
		case 211:
			Test.TestEqual(TEXT("The retry worked"), Hero->Health(), 100);
			StrikeFresh();
			return false;
		case 212:
			Landed(TEXT("Retry clears it"), 20);
			Wait(1);
			return false;
		case 213:
			Tap(EKeys::RightMouseButton);
			Wait(.1);
			return false;
		case 214:
			Hero->ReceiveImpact(20);
			Test.TestTrue(TEXT("Another is ready"), HUD().CombatPrompt().Contains(TEXT("Riposte ready")));
			// What loading a character does.
			Hero->RestoreSnapshot(FVaultSnapshot(Hero->LastSnapshot()));
			StrikeFresh();
			return false;
		default:
			Landed(TEXT("Loading clears it"), 20);
			return true;
		}
	}
	void StrikeFresh()
	{
		if (auto* Old = Stone.Get())
			Old->GetOwner()->Destroy();
		Stone = PlaceStone();
		Tap(EKeys::LeftMouseButton);
		Wait(.4);
	}
	TWeakObjectPtr<UVaultVitality> Stone;
	int32 At = 0, Strike = 0;
};

// The skills for power strikes and stamina, with and without each, against the stone and the foes.
class FSkillStrikes final : public FSheetWalk
{
	using FSheetWalk::FSheetWalk;

	bool Update() override
	{
		if (auto* Now = GEngine->GetCurrentPlayWorld();
		    auto* Viewer = Now ? Now->GetFirstPlayerController() : nullptr)
			Take.Sample(Viewer);
		const bool bDone = FSheetWalk::Update();
		Follow();
		return bDone;
	}
	bool Walk() override
	{
		if (Stage < 100)
			return ChargeDrill();
		if (Stage < 200)
			return FoeDrill();
		return RestDrill();
	}
	// The furthest that any part of a struck foe moves in one frame. A pose that snaps shows here.
	void Follow()
	{
		const auto* Foe = Life.Get();
		if (!Foe || Foe->Health <= 0 || Foe->Health == Foe->MaxHealth())
		{
			Places.Reset();
			return;
		}
		Foe->GetOwner()->ForEachComponent<UStaticMeshComponent>(
		    false, [this](const UStaticMeshComponent* Part) {
			    const FVector Place = Part->Bounds.Origin;
			    if (const FVector* Last = Places.Find(Part))
				    Jump = FMath::Max(Jump, FVector::Dist(*Last, Place));
			    Places.Add(Part, Place);
		    });
	}
	void Ready(const TCHAR* Weapon, const TSet<FName>& Skills)
	{
		auto Record = Armed(Weapon);
		Record.Skills = Skills;
		Hero->RestoreRecord(Record);
	}
	void Clear()
	{
		if (auto* Old = Life.Get())
			Old->GetOwner()->Destroy();
	}
	void Hold(bool bDown) const
	{
		SendVaultKey(Player, EKeys::LeftMouseButton, bDown);
	}
	bool ChargeDrill()
	{
		struct FCase
		{
			const TCHAR* Weapon;
			bool bSkill;
			// Neither is a power strike at Early. At Late only the skill has made one.
			double Early, Late;
			int32 Damage;
		};
		static const FCase Cases[] = {
		    {TEXT("IronSword"), false, .20, .43, 20}, {TEXT("IronSword"), true, .20, .43, 45},
		    {TEXT("Dagger"), false, .15, .33, 14},    {TEXT("Dagger"), true, .15, .33, 28},
		    {TEXT("Axe"), false, .30, .62, 26},       {TEXT("Axe"), true, .30, .62, 48}};
		const auto& Case = Cases[At];
		const FString Where = FString::Printf(TEXT(" in charge case %d"), At);
		switch (Stage++)
		{
		case 0:
			Ready(Case.Weapon, Case.bSkill ? TSet<FName>{HeavyHand} : TSet<FName>());
			Clear();
			Life = PlaceStone();
			Wait(.4);
			return false;
		case 1:
			Hold(true);
			Wait(Case.Early);
			return false;
		case 2:
			Test.TestTrue(TEXT("It still takes a while") + Where, HUD().CombatPrompt().IsEmpty());
			Wait(Case.Late - Case.Early);
			return false;
		case 3:
			Test.TestEqual(TEXT("The cue follows the skill") + Where, HUD().CombatPrompt(),
			               FString(Case.bSkill ? TEXT("Power   Release") : TEXT("")));
			Hold(false);
			Wait(.6);
			return false;
		default:
			Test.TestEqual(TEXT("And so does the strike") + Where, Suffered(Life), Case.Damage);
			Stage = ++At < UE_ARRAY_COUNT(Cases) ? 0 : 100;
			At %= UE_ARRAY_COUNT(Cases);
			return false;
		}
	}
	enum class EFoe
	{
		Sentinel,
		Hound,
		Keeper,
		Crab
	};
	struct FFoeCase
	{
		EFoe Foe;
		const TCHAR* Weapon;
		bool bSkill, bPower;
		// What is left of the foe's health, and whether the skill says that it played a part.
		int32 Left;
		bool bCue;
		// Whether the foe's own attack still comes.
		bool bAnswers;
		// Seconds to wait before the release, so that it lands as the foe's own blow comes down.
		double Late = 0;
	};
	bool FoeDrill()
	{
		static const FFoeCase Cases[] = {
		    // The sword needs the skill and a power strike, and loses half its damage on the shield.
		    {EFoe::Sentinel, TEXT("IronSword"), false, true, 60, false, true},
		    {EFoe::Sentinel, TEXT("IronSword"), true, true, 38, true, false},
		    {EFoe::Sentinel, TEXT("IronSword"), true, false, 60, false, true},
		    // The dagger is too light.
		    {EFoe::Sentinel, TEXT("Dagger"), true, true, 60, false, true},
		    // The axe needs neither, and loses nothing.
		    {EFoe::Sentinel, TEXT("Axe"), false, false, 34, false, false},
		    {EFoe::Sentinel, TEXT("Axe"), false, true, 12, false, false},
		    {EFoe::Sentinel, TEXT("Axe"), true, true, 12, false, false},
		    // Only the axe, only with the skill, stops the others.
		    {EFoe::Hound, TEXT("Axe"), false, true, 7, false, true},
		    {EFoe::Hound, TEXT("Axe"), true, true, 7, true, false},
		    {EFoe::Hound, TEXT("Axe"), true, false, 29, false, true},
		    {EFoe::Hound, TEXT("IronSword"), true, true, 10, false, true},
		    {EFoe::Keeper, TEXT("Axe"), false, true, 42, false, true},
		    {EFoe::Keeper, TEXT("Axe"), true, true, 42, true, false},
		    {EFoe::Keeper, TEXT("IronSword"), true, true, 45, false, true},
		    {EFoe::Crab, TEXT("Axe"), false, true, 2, false, true},
		    {EFoe::Crab, TEXT("Axe"), true, true, 2, true, false},
		    {EFoe::Sentinel, TEXT("IronSword"), true, true, 38, true, false, .55},
		    {EFoe::Keeper, TEXT("Axe"), true, true, 42, true, false, .32},
		    {EFoe::Crab, TEXT("Axe"), true, true, 2, true, false, .34}};
		const auto& Case = Cases[At];
		const FString Where = FString::Printf(TEXT(" in foe case %d"), At);
		// From the start of the fight to the release, which lands within the warning, and to the foe's blow.
		const double Release = (Case.Foe == EFoe::Keeper ? 1.4 : .2) + Case.Late,
		             Blow = Case.Foe == EFoe::Keeper ? 2.6 : 1.4;
		switch (Stage++)
		{
		case 100:
			Clear();
			Ready(Case.Weapon, Case.bSkill ? TSet<FName>{Breaker} : TSet<FName>());
			GoTo(Case.Foe == EFoe::Crab ? FVector(3750, -2650, 96) : BeyondArch);
			Wait(.6);
			return false;
		case 101:
			if (Case.bPower)
				Hold(true);
			Wait(.8);
			return false;
		case 102:
			Bring(Case.Foe);
			Wait(Release);
			return false;
		case 103:
			// The shell turns a blow from the front, so go round while the claw rises.
			if (Case.Foe == EFoe::Crab && Life.IsValid())
				GoTo(Life->GetOwner()->GetActorLocation() + FVector(-115, 0, 53));
			return false;
		case 104:
			if (Case.Foe == EFoe::Crab && Life.IsValid())
				LookAt(Life->GetOwner()->GetActorLocation() + FVector(0, 0, 10));
			if (!Case.bPower)
				Hold(true);
			if (Case.bCue)
			{
				Take = FVaultTake{};
				Take.Begin(*(FString(Case.Foe == EFoe::Sentinel ? TEXT("ForcedShield")
				                     : Case.Foe == EFoe::Hound  ? TEXT("StoppedHound")
				                     : Case.Foe == EFoe::Keeper ? TEXT("StoppedKeeper")
				                                                : TEXT("StoppedCrab")) +
				             (Case.Late > 0 ? TEXT("Late") : TEXT(""))),
				           2);
			}
			Jump = 0;
			Hold(false);
			Wait(.5);
			return false;
		case 105: {
			const FString Prompt = HUD().CombatPrompt();
			Test.TestEqual(TEXT("What is left") + Where + TEXT(": ") + Prompt,
			               Life.IsValid() ? Life->Health : -1, Case.Left);
			Test.TestEqual(TEXT("The words") + Where, Prompt.Contains(TEXT("Breaker")), Case.bCue);
			Test.TestEqual(TEXT("The shield") + Where, Prompt.Contains(TEXT("Shield held")), Case.Left == 60);
			UE_LOG(LogTemp, Display, TEXT("FoeJump %d %.1f"), At, Jump);
			if (Case.bCue)
				Test.TestTrue(
				    FString::Printf(TEXT("A stopped foe moves smoothly, not %.1f cm in a frame"), Jump) +
				        Where,
				    Jump < 15);
			Wait(FMath::Max(0., Blow - Release - .5));
			return false;
		}
		case 106:
			if (const auto* Foe = Life.Get())
			{
				const auto* Crab = Cast<AVaultSiltCrab>(Foe->GetOwner());
				Test.TestEqual(TEXT("The foe's blow") + Where,
				               Crab ? Crab->PincerReach() > 0 : Hero->Health() < 100, Case.bAnswers);
			}
			// Stopping an attack only puts it off.
			if (Case.bCue && Case.Foe != EFoe::Sentinel)
			{
				Wait(3);
				return false;
			}
			[[fallthrough]];
		case 107:
			if (Case.bCue && Case.Foe != EFoe::Sentinel)
				Test.TestTrue(TEXT("The next attack comes") + Where, Hero->Health() < 100);
			if (++At < UE_ARRAY_COUNT(Cases))
				Stage = 100;
			else
			{
				At = 0;
				Clear();
				GoTo(BeyondArch);
				Stage = 200;
			}
			return false;
		default:
			return true;
		}
	}
	void Bring(EFoe Kind)
	{
		FActorSpawnParameters Options;
		Options.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		const FVector Floor = Hero->GetActorLocation() - FVector(0, 0, 90);
		const FVector Ahead = Hero->GetActorForwardVector().GetSafeNormal2D();
		const FRotator Facing = (-Ahead).Rotation();
		AActor* Foe = nullptr;
		if (Kind == EFoe::Sentinel)
			Foe = PlaceSentinel();
		else if (Kind == EFoe::Hound)
			Foe = World->SpawnActor<AVaultHound>(Floor + Ahead * 160 + FVector(0, 0, 43), Facing, Options);
		else if (Kind == EFoe::Keeper)
			// This one is modelled facing backwards.
			Foe = World->SpawnActor<AVaultKeeper>(Floor + Ahead * 130 + FVector(0, 0, 116), Ahead.Rotation(),
			                                      Options);
		else
		{
			for (TActorIterator<AVaultSiltCrab> Resident(World); Resident; ++Resident)
				Resident->Destroy();
			Foe = World->SpawnActor<AVaultSiltCrab>(FVector(3750, -2800, 43), FRotator(0, 90, 0), Options);
		}
		if (Foe && Kind != EFoe::Sentinel)
			LookAt(Foe->GetActorLocation());
		Life = Foe ? Foe->FindComponentByClass<UVaultVitality>() : nullptr;
	}
	bool RestDrill()
	{
		const bool bSkill = At == 1;
		const FString Where = bSkill ? TEXT(" with Steady Breath") : TEXT(" without it");
		// The game counts in frames of a sixtieth of a second.
		auto About = [&](const TCHAR* What, float Expected) {
			Test.TestTrue(
			    FString::Printf(TEXT("%s: %.1f, expected %.1f"), *(What + Where), Hero->Stamina(), Expected),
			    FMath::Abs(Hero->Stamina() - Expected) < 1.3f);
		};
		switch (Stage++)
		{
		case 200:
			Ready(TEXT("IronSword"), bSkill ? TSet<FName>{SteadyBreath} : TSet<FName>());
			Wait(.5);
			return false;
		case 201:
			Test.TestFalse(TEXT("A full gauge is plain") + Where, HUD().Resources().bRecoveringFast);
			Tap(EKeys::LeftMouseButton);
			Wait(.6);
			return false;
		case 202:
			Test.TestTrue(TEXT("The wait is the same") + Where,
			              Hero->Stamina() == 80 && !HUD().Resources().bRecoveringFast);
			Wait(.45);
			return false;
		case 203: {
			About(TEXT("Four tenths of a second of rest"), bSkill ? 94 : 90);
			Test.TestEqual(TEXT("The gauge pales") + Where, HUD().Resources().bRecoveringFast, bSkill);
			auto Record = Hero->CaptureRecord();
			Record.Stamina = 1;
			Record.RecoveryDelay = 0;
			Hero->RestoreRecord(Record);
			Hero->TrySpendStamina(1);
			Wait(1.45);
			return false;
		}
		case 204:
			Test.TestTrue(TEXT("Exhaustion still lasts until 30") + Where,
			              Hero->IsExhausted() && Hero->Stamina() < 30);
			Wait(.2);
			return false;
		case 205:
			Test.TestEqual(TEXT("It ends sooner") + Where, Hero->IsExhausted(), !bSkill);
			Wait(.3);
			return false;
		default:
			Test.TestFalse(TEXT("And ends") + Where, Hero->IsExhausted());
			Stage = 200;
			return ++At == 2;
		}
	}
	FVaultTake Take;
	TWeakObjectPtr<UVaultVitality> Life;
	TMap<TObjectKey<UStaticMeshComponent>, FVector> Places;
	double Jump = 0;
	int32 At = 0;
};

// The three tables under "Why these skill amounts".
TArray<FString> StrikeRows()
{
	TArray<FString> Rows;
	const FVaultBuild None, Heavy = None.With(HeavyHand);
	for (const auto& Weapon : FCombatGuide::Weapons())
	{
		const FVaultItem& Item = *Weapon.Item;
		auto Add = [&](const TCHAR* Strike, double Seconds, int32 Damage, float Cost) {
			Rows.Add(FString::Printf(TEXT("| %s | %s | %.2f s | %.1f | %.2f |"), *Weapon.Label(), Strike,
			                         Seconds, Damage / Seconds, Damage / Cost));
		};
		const double After = Item.PowerImpact + Item.PowerRecovery;
		Add(TEXT("Quick strike"), Item.QuickImpact + Item.QuickRecovery, Item.QuickDamage, Item.QuickCost);
		Add(TEXT("Power strike"), None.ChargeMs(Item) / 1000. + After, Item.PowerDamage, Item.PowerCost);
		Add(TEXT("Power strike with Heavy Hand"), Heavy.ChargeMs(Item) / 1000. + After, Item.PowerDamage,
		    Item.PowerCost);
	}
	return Rows;
}
// One blow opens the guard, and quick strikes finish the sentinel.
struct FFelling
{
	float Stamina = 0;
	double Seconds = 0;
};
FFelling FellSentinel(const FVaultItem& Weapon, int32 Strength, bool bPower, int32 Health)
{
	const FVaultBuild Build{{Strength, 0, 0}, {Breaker}};
	const int32 Quick = Build.Attributes.QuickDamage(Weapon);
	const int32 First = bPower ? Build.ForcedDamage(Weapon) : Quick;
	const int32 More = FCombatGuide::HitsToKill(Health - First, Quick);
	FFelling Fight{(bPower ? Weapon.PowerCost : Weapon.QuickCost) + More * Weapon.QuickCost,
	               bPower ? Build.ChargeMs(Weapon) / 1000. + Weapon.PowerImpact : Weapon.QuickImpact};
	// The next press waits for the strike before it to recover.
	if (More > 0)
		Fight.Seconds += (bPower ? Weapon.PowerRecovery : Weapon.QuickRecovery) + More * Weapon.QuickImpact +
		                 (More - 1) * Weapon.QuickRecovery;
	return Fight;
}
TArray<FString> SentinelRows(const FVaultItem& Sword, const FVaultItem& Axe, int32 Health)
{
	TArray<FString> Rows;
	FString Last;
	int32 From = 0;
	auto Close = [&](int32 To) {
		const FString Points = From == To       ? FString::FromInt(From)
		                       : From + 1 == To ? FString::Printf(TEXT("%d or %d"), From, To)
		                                        : FString::Printf(TEXT("%d to %d"), From, To);
		Rows.Add(FString::Printf(TEXT("| %s | %s |"), *Points, *Last));
	};
	// Neighbours with the same result share a row.
	for (int32 Strength = 0; Strength <= 4; ++Strength)
	{
		const FFelling Cut = FellSentinel(Sword, Strength, true, Health),
		               Chop = FellSentinel(Axe, Strength, false, Health);
		const FString Now = FString::Printf(TEXT("%.0f stamina, %.2f s | %.0f stamina, %.2f s"), Cut.Stamina,
		                                    Cut.Seconds, Chop.Stamina, Chop.Seconds);
		if (Strength > 0 && Now != Last)
		{
			Close(Strength - 1);
			From = Strength;
		}
		Last = Now;
	}
	Close(4);
	return Rows;
}
TArray<FString> RiposteRows(UWorld* World)
{
	TArray<FString> Rows;
	const FVaultBuild Build = FVaultBuild().With(Riposte);
	for (const auto& Weapon : FCombatGuide::Weapons())
		for (const auto& Foe : FCombatGuide::Everyone(World))
		{
			FString Row = FString::Printf(TEXT("| %s | %d |"), *Weapon.Label(), Foe.Health);
			for (int32 Most = 0; Most <= 2; ++Most)
			{
				int32 Hits = 0;
				for (int32 Left = Foe.Health; Left > 0; ++Hits)
					Left -= FMath::Max(1, Hits < Most ? Build.RiposteDamage(*Weapon.Item)
					                                  : Weapon.Item->QuickDamage);
				Row += FString::Printf(TEXT(" %d |"), Hits);
			}
			Rows.Add(Row);
		}
	return Rows;
}
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSkillRulesTest, "HollowVault.SkillRules",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSkillRulesTest::RunTest(const FString&)
{
	const auto* Sword = UVaultInventory::FindItem(TEXT("IronSword"));
	const auto* Dagger = UVaultInventory::FindItem(TEXT("Dagger"));
	const auto* Axe = UVaultInventory::FindItem(TEXT("Axe"));
	const auto* Shield = UVaultInventory::FindItem(TEXT("Shield"));
	if (!TestTrue(TEXT("The gear is in the game"), Sword && Dagger && Axe && Shield) || !Sword || !Dagger ||
	    !Axe || !Shield)
		return false;

	const FVaultBuild None;
	TestTrue(TEXT("Without skills a guard is what it was"),
	         None.GuardMs(*Sword) == 300 && None.GuardMs(*Dagger) == 300 && None.GuardMs(*Shield) == 450);
	TestTrue(TEXT("And a block gives nothing"),
	         None.RiposteDamage(*Sword) == 0 && None.RiposteSeconds() == 0 && None.BlockRefund(*Sword) == 0);
	const FVaultBuild Guarding = None.With(LongGuard);
	TestTrue(TEXT("Long Guard helps every guard"), Guarding.GuardMs(*Sword) == 400 &&
	                                                   Guarding.GuardMs(*Dagger) == 400 &&
	                                                   Guarding.GuardMs(*Shield) == 550);
	const FVaultBuild Riposting = None.With(Riposte);
	TestTrue(TEXT("Riposte adds to a quick strike"), Riposting.RiposteDamage(*Sword) == 30 &&
	                                                     Riposting.RiposteDamage(*Dagger) == 24 &&
	                                                     Riposting.RiposteDamage(*Axe) == 36);
	TestEqual(TEXT("On top of Strength"), Riposting.With(EVaultAttribute::Strength).RiposteDamage(*Sword),
	          33);
	const FVaultBuild Winded = None.With(SecondWind);
	TestTrue(TEXT("Second Wind gives back half, rounded down"), Winded.BlockRefund(*Sword) == 7 &&
	                                                                Winded.BlockRefund(*Dagger) == 7 &&
	                                                                Winded.BlockRefund(*Shield) == 3);

	TestTrue(TEXT("Without skills a power strike and rest are what they were"),
	         None.ChargeMs(*Sword) == 480 && None.ChargeMs(*Dagger) == 380 && None.ChargeMs(*Axe) == 680 &&
	             None.PowerStagger(*Sword) == 2 && None.PowerStagger(*Dagger) == 1 &&
	             None.PowerStagger(*Axe) == 3 && None.Recovery() == 25);
	const FVaultBuild Heavy = None.With(HeavyHand);
	TestTrue(TEXT("Heavy Hand takes the same share off every charge"),
	         Heavy.ChargeMs(*Sword) == 288 && Heavy.ChargeMs(*Dagger) == 228 && Heavy.ChargeMs(*Axe) == 408);
	// Otherwise nobody would tap again.
	for (const auto* Weapon : {Sword, Dagger, Axe})
	{
		const double Quick = Weapon->QuickDamage / (Weapon->QuickImpact + Weapon->QuickRecovery);
		const double Power = Weapon->PowerDamage /
		                     (Heavy.ChargeMs(*Weapon) / 1000. + Weapon->PowerImpact + Weapon->PowerRecovery);
		TestTrue(TEXT("Power strikes hardly do more in the same time with ") + Weapon->Label,
		         Power < 1.03 * Quick);
	}
	const FVaultBuild Breaking = None.With(Breaker);
	TestTrue(TEXT("Breaker lets a sword break a shield and an axe stop an attack"),
	         Breaking.PowerStagger(*Dagger) < FVaultItem::BreaksShield &&
	             Breaking.PowerStagger(*Sword) == FVaultItem::BreaksShield &&
	             Breaking.PowerStagger(*Axe) == FVaultItem::StopsAttack &&
	             Axe->Stagger == FVaultItem::BreaksShield);
	TestEqual(TEXT("The shield takes half of a sword's blow"), Breaking.ForcedDamage(*Sword), 22);
	const auto* Sentinel = GetDefault<AVaultSentinel>()->FindComponentByClass<UVaultVitality>();
	if (!TestTrue(TEXT("A sentinel has health"), Sentinel != nullptr) || !Sentinel)
		return false;
	for (int32 Strength = 0; Strength <= 4; ++Strength)
		TestTrue(
		    FString::Printf(TEXT("The axe fells a sentinel for less stamina with %d Strength"), Strength),
		    FellSentinel(*Axe, Strength, false, Sentinel->Health).Stamina <
		        FellSentinel(*Sword, Strength, true, Sentinel->Health).Stamina);
	auto* World = GEngine->GetCurrentPlayWorld();
	if (!TestNotNull(TEXT("Playable world"), World) || !World)
		return false;
	FCombatGuide Guide(*this, TEXT("SkillTable"));
	Guide.ExpectTable(StrikeRows());
	Guide.ExpectTable(SentinelRows(*Sword, *Axe, Sentinel->Health));
	Guide.ExpectTable(RiposteRows(World));
	TestTrue(TEXT("The axe opens a guard sooner than a sword with both skills"),
	         Axe->QuickImpact * 1000 < Breaking.With(HeavyHand).ChargeMs(*Sword) + Sword->PowerImpact * 1000);
	const FVaultBuild Steady = None.With(SteadyBreath);
	TestTrue(TEXT("Steady Breath speeds up rest and Endurance does not"),
	         Steady.Recovery() == 35 && Steady.Attributes.MaxStamina() == 100 &&
	             None.With(EVaultAttribute::Endurance).Recovery() == 25);

	FVaultBuild All = None.With(TEXT("Skill.Gone"));
	TestTrue(TEXT("An unknown skill does nothing"),
	         All.GuardMs(*Sword) == 300 && All.RiposteDamage(*Sword) == 0 && All.BlockRefund(*Sword) == 0);
	TSet<FName> Ids;
	for (const auto& Skill : UVaultSkills::All())
	{
		Ids.Add(Skill.Id);
		All = All.With(Skill.Id);
		TestTrue(Skill.Label + TEXT(" is for a class in the game and says what it does"),
		         Skill.Class == TEXT("Fighter") && !Skill.Label.IsEmpty() && !Skill.Text().IsEmpty() &&
		             !Skill.Text().Contains(TEXT("{")));
	}
	TestEqual(TEXT("Every skill has its own ID"), Ids.Num(), UVaultSkills::All().Num());
	for (const auto* Guard : {Sword, Dagger, Axe, Shield})
		TestTrue(TEXT("Blocking always costs something with ") + Guard->Label,
		         All.BlockRefund(*Guard) < Guard->BlockCost);
	TestEqual(TEXT("Riposte's own words"), UVaultSkills::Find(Riposte)->Text(),
	          FString(TEXT("After a block, your next quick strike within 1.5 seconds does 10 more damage. A "
	                       "miss uses it up.")));
	TestEqual(TEXT("Second Wind's"), UVaultSkills::Find(SecondWind)->Text(),
	          FString(TEXT("A block gives back 50% of the stamina it costs, rounded down.")));

	TestEqual(TEXT("Heavy Hand's"), UVaultSkills::Find(HeavyHand)->Text(),
	          FString(TEXT("A power strike takes 40% less time to charge, with any weapon.")));
	TestEqual(
	    TEXT("Breaker says who it is for"), UVaultSkills::Find(Breaker)->Text(),
	    FString(TEXT("Power strikes have 1 more stagger. A sword's breaks a raised shield, for 50% "
	                 "damage. An axe's stops a foe that is about to attack. A dagger's is too light for "
	                 "either.")));
	TestEqual(TEXT("Steady Breath's"), UVaultSkills::Find(SteadyBreath)->Text(),
	          FString(TEXT("Stamina returns 40% faster. It still waits as long before it starts.")));

	auto Record = FVaultCharacterRecord::StandardFighter();
	TestFalse(TEXT("Level 1 has no skill point"), Record.CanLearn(Riposte));
	Record.Experience.XP = 200;
	TestTrue(TEXT("Level 3 has one"), Record.SkillPointsLeft() == 1 && Record.CanLearn(Riposte));
	TestFalse(TEXT("Nobody learns a skill that is not in the game"), Record.CanLearn(TEXT("Skill.Gone")));
	Record.Class = TEXT("Other");
	TestTrue(TEXT("Another class cannot learn it, so no point waits"),
	         !Record.CanLearn(Riposte) && Record.PointsWaiting().IsEmpty());
	Record.Class = NAME_None;
	TestTrue(TEXT("A character from before classes can"),
	         Record.CanLearn(Riposte) && Record.PointsWaiting() == TEXT("1 skill"));
	Record.Skills = {TEXT("Skill.Gone")};
	TestTrue(TEXT("A skill from another version uses its point"),
	         Record.SkillPointsLeft() == 0 && !Record.CanLearn(Riposte));
	Record.Skills = {LongGuard, Riposte, SecondWind};
	TestEqual(TEXT("More skills than points leave none, not fewer"), Record.SkillPointsLeft(), 0);
	return !HasAnyErrors();
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSkillFightTest, "HollowVault.SkillFight",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSkillFightTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FSkillFight(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSkillStrikesTest, "HollowVault.SkillStrikes",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSkillStrikesTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FSkillStrikes(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSheetLearnTest, "HollowVault.SheetLearn",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSheetLearnTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FSheetLearn(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSheetSixTest, "HollowVault.SheetSix",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSheetSixTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FSheetSix(*this));
	return true;
}
#endif
