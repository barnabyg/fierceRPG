#if WITH_DEV_AUTOMATION_TESTS
#include "VaultSheetWalk.h"
#include "VaultSkills.h"

// Puts other skills in the game until it goes.
class FSkillFixture
{
public:
	explicit FSkillFixture(TArray<FVaultSkill> Skills)
	{
		Kept = MoveTemp(GetMutableDefault<UVaultSkills>()->Skills);
		GetMutableDefault<UVaultSkills>()->Skills = MoveTemp(Skills);
	}
	~FSkillFixture()
	{
		GetMutableDefault<UVaultSkills>()->Skills = MoveTemp(Kept);
	}
	UE_NONCOPYABLE(FSkillFixture)

private:
	TArray<FVaultSkill> Kept;
};

namespace
{
using VaultSaved::FSheetWalk;

const FName LongGuard(TEXT("LongGuard")), Riposte(TEXT("Riposte")), SecondWind(TEXT("SecondWind"));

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
			Press({EKeys::Enter, EKeys::Down, EKeys::Enter});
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
			Press({EKeys::C, EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Enter, EKeys::Down,
			       EKeys::Enter, EKeys::Down});
			return false;
		case 11:
			States(Riposte, true);
			Test.TestEqual(TEXT("Second Wind comes last"), Selected(), FString(TEXT("Second Wind")));
			Reads(TEXT("Block refund"), TEXT("None"), TEXT("7 stamina"));
			Press({EKeys::Enter, EKeys::Down, EKeys::Enter});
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
			Test.TestEqual(TEXT("Only attribute points wait once every skill is learned"),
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

// The sheet has room for the six skills that a class will have. These stand in for them.
class FSheetSix final : public FSheetWalk
{
	using FSheetWalk::FSheetWalk;

	static TArray<FVaultSkill> SixSkills()
	{
		TArray<FVaultSkill> Six;
		for (int32 Number = 1; Number <= 6; ++Number)
		{
			auto& Skill = Six.AddDefaulted_GetRef();
			Skill.Id = *FString::Printf(TEXT("Fixture.%d"), Number);
			Skill.Class = TEXT("Fighter");
			Skill.Label = FString::Printf(TEXT("Fixture name %d"), Number);
			Skill.Description =
			    TEXT("A stand-in that lengthens a guard by {GuardMs} ms and has as many words "
			         "as the longest description of a real skill is likely to have.");
			Skill.GuardMs = 10 * Number;
		}
		return Six;
	}
	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			Wait(1);
			return false;
		case 1: {
			auto Record = Armed(TEXT("IronSword"));
			Record.Name = TEXT("Wilhelmina Frances");
			Record.Class = TEXT("Fighter");
			Record.Experience.XP = 800;
			Record.Experience.Pending = 5;
			Record.Skills = {TEXT("Fixture.2")};
			Hero->RestoreRecord(Record);
			Press({EKeys::C});
			return false;
		}
		case 2:
			Test.TestEqual(TEXT("Three attributes and six skills"), Page().Rows.Num(), 9);
			Press({EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down,
			       EKeys::Down, EKeys::Down});
			Look(TEXT("14-Six"));
			return false;
		case 3:
			Test.TestEqual(TEXT("Down reaches the last"), Selected(), FString(TEXT("Fixture name 6")));
			Reads(TEXT("Guard time"), TEXT("320 ms"), TEXT("380 ms"));
			Press({EKeys::Enter, EKeys::Down});
			Look(TEXT("15-SixAsk"));
			return false;
		case 4:
			Asks(TEXT("Learn Fixture name 6?"), 1);
			Press({EKeys::Enter, EKeys::C});
			return false;
		default:
			Test.TestTrue(TEXT("The sixth can be learned"), Hero->HasLearned(TEXT("Fixture.6")));
			return true;
		}
	}
	FSkillFixture Fixture{SixSkills()};
};

// Each skill against the echo stone, with it and without it, by the player's own keys.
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
		{
			Record.Pack.Owned.Add({TEXT("Test.Shield"), TEXT("Shield")});
			Record.Pack.OffHand = TEXT("Test.Shield");
		}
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
		const auto* Life = Stone.Get();
		Test.TestEqual(What, Life ? 100 - Life->Health : INDEX_NONE, Damage);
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
