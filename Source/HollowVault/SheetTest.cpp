#if WITH_DEV_AUTOMATION_TESTS
#include "VaultInventory.h"
#include "VaultTitleWalk.h"

namespace
{
class FSheetWalk : public VaultSaved::FTitleWalk
{
public:
	using FTitleWalk::FTitleWalk;

protected:
	FVaultSheetDetails Details() const
	{
		return Page().Sheet.Get(FVaultSheetDetails());
	}
	FString Now(const TCHAR* Label) const
	{
		for (const auto& It : Details().Figures)
			if (It.Label == Label)
				return It.Now;
		return TEXT("(missing)");
	}
	FString Next(const TCHAR* Label) const
	{
		for (const auto& It : Details().Figures)
			if (It.Label == Label)
				return It.Next;
		return TEXT("(missing)");
	}
	void Reads(const TCHAR* Label, const TCHAR* Is, const TCHAR* Becomes = TEXT("")) const
	{
		Test.TestEqual(FString::Printf(TEXT("%s at stage %d"), Label, Stage), Now(Label), FString(Is));
		Test.TestEqual(FString::Printf(TEXT("%s to come at stage %d"), Label, Stage), Next(Label),
		               FString(Becomes));
	}
	void OnSheet() const
	{
		Test.TestTrue(FString::Printf(TEXT("The sheet is open at stage %d"), Stage),
		              Page().Kind == EVaultPage::Sheet && Page().Sheet.IsSet());
	}
	// Where the points are, waiting or spent.
	void Points(int32 Waiting, const FVaultAttributes& Spent) const
	{
		Test.TestEqual(FString::Printf(TEXT("Points waiting at stage %d"), Stage), Hero->Experience().Pending,
		               Waiting);
		Test.TestTrue(FString::Printf(TEXT("Points spent at stage %d"), Stage), Hero->Attributes() == Spent);
	}
	static FVaultCharacterRecord Armed(const TCHAR* Weapon)
	{
		FVaultCharacterRecord Record;
		Record.Pack.Owned = {{TEXT("Test.Weapon"), Weapon}};
		Record.Pack.Equipped = TEXT("Test.Weapon");
		Record.Pack.bDraw = true;
		return Record;
	}
	UVaultVitality* PlaceStone()
	{
		FActorSpawnParameters Options;
		Options.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		const FVector Floor = Hero->GetActorLocation() - FVector(0, 0, 90);
		const FVector Ahead = Floor + Hero->GetActorForwardVector().GetSafeNormal2D() * 100;
		auto* Stone = World->SpawnActor<AVaultEffigy>(Ahead, Hero->GetActorRotation(), Options);
		LookAt(Ahead + FVector(0, 0, 120));
		return Stone ? Stone->FindComponentByClass<UVaultVitality>() : nullptr;
	}
};

// What the sheet shows, and how points are spent on it.
class FSheet final : public FSheetWalk
{
	using FSheetWalk::FSheetWalk;

	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			Wait(1);
			return false;
		case 1:
			Press({EKeys::C});
			Look(TEXT("1-Fresh"));
			return false;
		case 2:
			OnSheet();
			Test.TestEqual(TEXT("A character without a name"), Page().Title,
			               FString(TEXT("Unnamed character")));
			Test.TestEqual(TEXT("Level and class"), Details().Identity, FString(TEXT("Level 1 Fighter")));
			Test.TestEqual(TEXT("XP"), Details().Progress,
			               FString(TEXT("0 XP in total. 100 more to level 2.")));
			Test.TestTrue(TEXT("It says there is nothing to spend"),
			              Page().Body.Contains(TEXT("no attribute points")));
			Test.TestTrue(TEXT("And offers only to close"),
			              Page().Selected == INDEX_NONE &&
			                  Page().Help ==
			                      TArray<FVaultBinding>{FVaultBinding{TEXT("C / Esc"), TEXT("Close")}});
			Test.TestTrue(TEXT("The attributes"),
			              Page().Rows ==
			                      TArray<FString>{TEXT("Strength"), TEXT("Vigour"), TEXT("Endurance")} &&
			                  Details().Values == TArray<FString>{TEXT("0"), TEXT("0"), TEXT("0")});
			Test.TestEqual(TEXT("Without a weapon it speaks of a sword"), Detail(0),
			               FString(TEXT("Next point: +3 quick, +1 power damage with a sword")));
			Test.TestTrue(TEXT("No skills yet"),
			              Details().Skills == TArray<FString>{TEXT("You have not learned any skills.")});
			Reads(TEXT("Maximum health"), TEXT("100"));
			Reads(TEXT("Maximum stamina"), TEXT("100"));
			Reads(TEXT("Weapon"), TEXT("None"));
			Reads(TEXT("Quick damage"), TEXT("(missing)"), TEXT("(missing)"));
			Reads(TEXT("Blocks with"), TEXT("Nothing"));
			Reads(TEXT("Block cost"), TEXT("(missing)"), TEXT("(missing)"));
			Reads(TEXT("Protection"), TEXT("None"));
			Press({EKeys::Enter, EKeys::Down, EKeys::Enter, EKeys::E});
			return false;
		case 3:
			OnSheet();
			Points(0, {});
			Press({EKeys::C});
			return false;
		case 4: {
			Test.TestFalse(TEXT("C closes the sheet"), Hero->HasMenu());
			// As from an early save, with neither a name nor a class.
			auto Record = Armed(TEXT("IronSword"));
			Record.Experience.XP = 200;
			Record.Experience.Pending = 2;
			Record.Health = 60;
			Hero->RestoreRecord(Record);
			GoTo(BeyondArch);
			Wait(.5);
			return false;
		}
		case 5:
			SavedAt(TEXT("Save with two points waiting"), VaultSaved::TitleArch);
			Press({EKeys::C});
			Look(TEXT("2-Choose"));
			return false;
		case 6:
			Test.TestEqual(TEXT("A level without a class"), Details().Identity, FString(TEXT("Level 3")));
			Test.TestEqual(TEXT("XP within the levels"), Details().Progress,
			               FString(TEXT("200 XP in total. 150 more to level 4.")));
			Test.TestTrue(TEXT("It says how many points and that they stay spent"),
			              Page().Body.Contains(TEXT("2 attribute points")) &&
			                  Page().Body.Contains(TEXT("cannot be taken back")));
			Test.TestEqual(TEXT("Strength comes first"), Selected(), FString(TEXT("Strength")));
			Test.TestEqual(TEXT("What Strength adds"), Detail(0),
			               FString(TEXT("Next point: +3 quick, +1 power damage")));
			Test.TestEqual(TEXT("What Vigour adds"), Detail(1),
			               FString(TEXT("Next point: +10 maximum health")));
			Test.TestEqual(TEXT("What Endurance adds"), Detail(2),
			               FString(TEXT("Next point: +10 maximum stamina")));
			Reads(TEXT("Weapon"), TEXT("Iron sword"));
			Reads(TEXT("Quick damage"), TEXT("20"), TEXT("23"));
			Reads(TEXT("Power damage"), TEXT("45"), TEXT("46"));
			Reads(TEXT("Maximum health"), TEXT("100"));
			Reads(TEXT("Blocks with"), TEXT("Iron sword"));
			Reads(TEXT("Block cost"), TEXT("15 stamina"));
			Reads(TEXT("Guard time"), TEXT("300 ms"));
			Press({EKeys::Down});
			return false;
		case 7:
			Reads(TEXT("Quick damage"), TEXT("20"));
			Reads(TEXT("Maximum health"), TEXT("100"), TEXT("110"));
			Points(2, {});
			Press({EKeys::Enter});
			Look(TEXT("3-Ask"));
			return false;
		case 8:
			OnSheet();
			Asks(TEXT("Raise Vigour to 1?"));
			Test.TestTrue(TEXT("It says what it costs"), Page().Body.Contains(TEXT("1 of your 2 points")) &&
			                                                 Page().Body.Contains(TEXT("cannot be undone")) &&
			                                                 Page().Body.Contains(TEXT("fills your health")));
			Reads(TEXT("Maximum health"), TEXT("100"), TEXT("110"));
			Points(2, {});
			Press({EKeys::Enter});
			return false;
		case 9:
			Refused(TEXT("Enter alone means no"));
			Press({EKeys::Enter, EKeys::Down, EKeys::Escape});
			return false;
		case 10:
			Refused(TEXT("So does Esc"));
			Press({EKeys::E, EKeys::Down, EKeys::C});
			return false;
		case 11:
			Refused(TEXT("And C"));
			Press({EKeys::Enter, EKeys::Down, EKeys::Enter});
			return false;
		case 12:
			OnSheet();
			Points(1, {0, 1, 0});
			Test.TestEqual(TEXT("Vigour fills health"), Hero->Health(), 110);
			Test.TestEqual(TEXT("The sheet stays on Vigour"), Selected(), FString(TEXT("Vigour")));
			Reads(TEXT("Maximum health"), TEXT("110"), TEXT("120"));
			Test.TestTrue(TEXT("One point is left"), Page().Body.Contains(TEXT("1 attribute point to")));
			Press({EKeys::Enter, EKeys::Down});
			return false;
		case 13:
			Test.TestEqual(TEXT("Yes is chosen"), Selected(), FString(TEXT("Yes, raise Vigour")));
			Test.TestTrue(TEXT("It is the last point"), Page().Body.Contains(TEXT("your last point")));
			// Defeat with the answer ready.
			Hero->Hurt(1000);
			Test.TestFalse(TEXT("Defeat closes the sheet"), Hero->HasMenu());
			Press({EKeys::C});
			return false;
		case 14:
			Test.TestFalse(TEXT("The defeated cannot open it"), Hero->HasMenu());
			Points(1, {0, 1, 0});
			Press({EKeys::Enter});
			return false;
		case 15:
			Wait(.5);
			return false;
		case 16:
			Points(2, {});
			Test.TestEqual(TEXT("Retry brings back the wound"), Hero->Health(), 60);
			Press({EKeys::C});
			return false;
		case 17:
			Test.TestEqual(TEXT("The sheet opens afresh"), Selected(), FString(TEXT("Strength")));
			Press({EKeys::Enter, EKeys::Down, EKeys::Enter, EKeys::Enter, EKeys::Down});
			return false;
		case 18:
			Points(1, {1, 0, 0});
			Test.TestEqual(TEXT("Strength heals nothing"), Hero->Health(), 60);
			Reads(TEXT("Quick damage"), TEXT("23"), TEXT("26"));
			// Quit with the second answer ready and the first point spent since the save.
			Reload();
			return false;
		case 19:
			Wait(1);
			return false;
		case 20:
			Test.TestFalse(TEXT("No sheet is open"), Hero->HasMenu());
			Points(2, {});
			Press(
			    {EKeys::C, EKeys::Enter, EKeys::Down, EKeys::Enter, EKeys::Enter, EKeys::Down, EKeys::Enter});
			return false;
		case 21:
			OnSheet();
			Points(0, {2, 0, 0});
			Test.TestEqual(TEXT("With nothing left there is nothing to choose"), Page().Selected,
			               static_cast<int32>(INDEX_NONE));
			Reads(TEXT("Quick damage"), TEXT("26"));
			Press({EKeys::Enter, EKeys::Down, EKeys::Enter, EKeys::C});
			return false;
		case 22:
			Points(0, {2, 0, 0});
			GoTo(Square);
			Wait(.5);
			return false;
		case 23:
			GoTo(BeyondArch);
			Wait(.5);
			return false;
		case 24:
			SavedAt(TEXT("Save with both points spent"), VaultSaved::TitleArch);
			Reload();
			return false;
		case 25:
			Wait(1);
			return false;
		case 26: {
			Points(0, {2, 0, 0});
			auto Record = Armed(TEXT("Axe"));
			Record.Name = FString::ChrN(18, TEXT('Ѹ'));
			Record.Class = TEXT("Fighter");
			Record.Experience.XP = 123456;
			Record.Experience.Pending = 5;
			Record.Attributes = {995, 996, 997};
			Record.Health = Record.Attributes.MaxHealth();
			Record.Stamina = Record.Attributes.MaxStamina();
			Record.Pack.Owned.Append(
			    {{TEXT("Test.Shield"), TEXT("Shield")}, {TEXT("Test.Armour"), TEXT("LeatherArmour")}});
			Record.Pack.OffHand = TEXT("Test.Shield");
			Record.Pack.Body = TEXT("Test.Armour");
			Hero->RestoreRecord(Record);
			Press({EKeys::C});
			Look(TEXT("4-Widest"));
			return false;
		}
		case 27:
			Test.TestEqual(TEXT("The top level"), Details().Identity, FString(TEXT("Level 6 Fighter")));
			Test.TestEqual(TEXT("No level follows"), Details().Progress,
			               FString(TEXT("123456 XP in total. This is the top level.")));
			// 26 and 48, with 3.5 and 2.5 for each point.
			Reads(TEXT("Quick damage"), TEXT("3508"), TEXT("3512"));
			Reads(TEXT("Power damage"), TEXT("2535"), TEXT("2538"));
			Reads(TEXT("Protection"), TEXT("2 off each hit"));
			Press({EKeys::Down, EKeys::Down, EKeys::Enter, EKeys::Down});
			Look(TEXT("5-WidestAsk"));
			return false;
		case 28: {
			Asks(TEXT("Raise Endurance to 998?"), 1);
			Press({EKeys::Escape, EKeys::C});
			auto Record = Hero->CaptureRecord();
			Record.Name = TEXT("Wilhelmina Frances");
			Record.Experience.XP = 440;
			Record.Experience.Pending = 3;
			Record.Attributes = {1, 0, 1};
			Record.Health = 63;
			Record.Stamina = 80;
			Hero->RestoreRecord(Record);
			return false;
		}
		case 29:
			Test.TestFalse(TEXT("The sheet has closed"), Hero->HasMenu());
			Press({EKeys::C});
			Look(TEXT("6-Named"));
			return false;
		case 30:
			Test.TestEqual(TEXT("The name"), Page().Title, FString(TEXT("Wilhelmina Frances")));
			Press({EKeys::C, EKeys::Tab, EKeys::Down});
			Look(TEXT("7-Pack"));
			return false;
		case 31:
			Test.TestTrue(TEXT("The pack says how to spend them"),
			              Page().Pack &&
			                  Page().Pack->Waiting == TEXT("3 points to spend. Close, then press C."));
			Press({EKeys::Tab});
			return false;
		case 32:
			Hero->AwardExperience(TEXT("Test.Award"), 200);
			Look(TEXT("8-Notice"));
			return false;
		case 33:
			Press({EKeys::Escape});
			Look(TEXT("9-Pause"));
			return false;
		default:
			Press({EKeys::Escape});
			return true;
		}
	}
	void Look(const TCHAR* Name)
	{
		if (FParse::Param(FCommandLine::Get(), TEXT("CaptureSheet")))
			FTitleWalk::Look(TEXT("Sheet"), Name);
	}
	void Asks(const TCHAR* Question, int32 Answer = 0) const
	{
		Test.TestEqual(TEXT("The question"), Details().Heading, FString(Question));
		Test.TestTrue(TEXT("The answers start on no"),
		              Page().Rows.Num() == 2 && Page().Rows[0] == TEXT("No") && Page().Selected == Answer);
	}
	void Refused(const TCHAR* What) const
	{
		OnSheet();
		Test.TestEqual(What, Selected(), FString(TEXT("Vigour")));
		Points(2, {});
	}
};

// Where C works, and what opening the sheet interrupts, beside Tab and the pack.
class FSheetKeys final : public FSheetWalk
{
	using FSheetWalk::FSheetWalk;

	bool Walk() override
	{
		if (Stage >= FirstDrill)
			return Drill();
		switch (Stage++)
		{
		case 0:
			Wait(1);
			return false;
		case 1:
			Press({EKeys::Tab, EKeys::C});
			return false;
		case 2:
			Test.TestTrue(TEXT("C leaves the pack open"), Page().Kind == EVaultPage::Pack);
			Press({EKeys::Tab, EKeys::C, EKeys::Tab});
			return false;
		case 3:
			OnSheet();
			Press({EKeys::Escape});
			return false;
		case 4:
			Test.TestFalse(TEXT("Esc closes the sheet without pausing"), Hero->HasMenu());
			Press({EKeys::Escape, EKeys::C, EKeys::Tab});
			return false;
		case 5:
			Test.TestTrue(TEXT("Neither key works while paused"), Page().Kind == EVaultPage::Pause);
			Press({EKeys::Escape});
			return false;
		case 6:
			Test.TestFalse(TEXT("Nothing opens afterwards"), Hero->HasMenu());
			for (TActorIterator<AVaultSpeaker> Speaker(World); Speaker; ++Speaker)
			{
				Speaker->Use(*Hero);
				break;
			}
			Talk = Page().Title;
			Press({EKeys::C, EKeys::Tab});
			return false;
		case 7:
			Test.TestTrue(TEXT("Neither key interrupts a conversation"),
			              Page().Kind == EVaultPage::Dialogue && !Talk.IsEmpty() && Page().Title == Talk);
			Press({EKeys::Escape});
			return false;
		case 8:
			Test.TestFalse(TEXT("The conversation has closed"), Hero->HasMenu());
			Hero->RestoreRecord(Armed(TEXT("IronSword")));
			GoTo(BeyondArch);
			Wait(.5);
			return false;
		default:
			Stone = PlaceStone();
			Wait(.2);
			Stage = FirstDrill;
			return !Test.TestTrue(TEXT("Something to strike"), Stone.IsValid());
		}
	}
	bool Drill()
	{
		const FKey Menu = Attempt == 0 ? EKeys::Tab : EKeys::C;
		const auto* Life = Stone.Get();
		if (!Life)
			return true;
		switch (Stage++ - FirstDrill)
		{
		case 0:
			SendVaultKey(Player, EKeys::LeftMouseButton, true);
			Wait(.6);
			return false;
		case 1:
			Test.TestTrue(TEXT("A power strike is ready"), HUD().CombatPrompt().Contains(TEXT("Release")));
			Tap(Menu);
			Wait(.1);
			return false;
		case 2:
			Test.TestTrue(TEXT("A menu is open"), Hero->HasMenu());
			Tap(Menu);
			Wait(.1);
			return false;
		case 3:
			SendVaultKey(Player, EKeys::LeftMouseButton, false);
			Wait(.6);
			return false;
		case 4:
			Test.TestTrue(TEXT("The charge is lost"), Life->Health == 100 && Hero->Stamina() == 100);
			Tap(EKeys::RightMouseButton);
			Wait(.05);
			return false;
		case 5:
			Test.TestEqual(TEXT("A guard is up"), HUD().CombatPrompt(), FString(TEXT("Blocking")));
			Tap(Menu);
			Wait(.05);
			return false;
		case 6:
			Before = Hero->Health();
			Hero->ReceiveImpact(10);
			Test.TestEqual(TEXT("The guard is lost, and the menu protects nobody"), Before - Hero->Health(),
			               10);
			Tap(Menu);
			Wait(.05);
			return false;
		case 7:
			Tap(EKeys::RightMouseButton);
			Wait(.05);
			return false;
		case 8:
			Test.TestNotEqual(TEXT("The recovery is not skipped"), HUD().CombatPrompt(),
			                  FString(TEXT("Blocking")));
			Wait(1);
			return false;
		case 9:
			Tap(EKeys::LeftMouseButton);
			Wait(.05);
			return false;
		case 10:
			Test.TestEqual(TEXT("A strike is on its way"), Hero->Stamina(), 80.f);
			Tap(Menu);
			Wait(.6);
			return false;
		case 11:
			Test.TestEqual(TEXT("It never lands"), Life->Health, 100);
			Tap(Menu);
			Wait(2);
			return false;
		default:
			Test.TestFalse(TEXT("The menu has closed"), Hero->HasMenu());
			Stage = FirstDrill;
			return ++Attempt == 2;
		}
	}
	static constexpr int32 FirstDrill = 100;
	TWeakObjectPtr<UVaultVitality> Stone;
	FString Talk;
	int32 Attempt = 0, Before = 0;
};

// Reads the sheet, then checks each number against a real fight.
class FSheetFight final : public FSheetWalk
{
	using FSheetWalk::FSheetWalk;

	struct FCase
	{
		const TCHAR* Weapon;
		bool bShield, bArmour;
		FVaultAttributes Attributes;
		int32 Quick, Power, Cost, Guard, Protection, Health, Stamina;
	};
	bool Walk() override
	{
		static const FCase Cases[] = {{TEXT("IronSword"), false, false, {}, 20, 45, 15, 300, 0, 100, 100},
		                              {TEXT("Axe"), true, true, {1, 2, 3}, 29, 50, 6, 450, 2, 120, 130},
		                              {TEXT("Axe"), false, true, {2, 0, 0}, 33, 53, 15, 300, 2, 100, 100},
		                              {TEXT("Dagger"), true, false, {1, 0, 0}, 16, 31, 6, 450, 0, 100, 100}};
		const auto& Case = Cases[At];
		switch (Stage++)
		{
		case 0: {
			auto Record = Armed(Case.Weapon);
			Record.Attributes = Case.Attributes;
			Record.Health = 50;
			if (Case.bShield)
			{
				Record.Pack.Owned.Add({TEXT("Test.Shield"), TEXT("Shield")});
				Record.Pack.OffHand = TEXT("Test.Shield");
			}
			if (Case.bArmour)
			{
				Record.Pack.Owned.Add({TEXT("Test.Armour"), TEXT("LeatherArmour")});
				Record.Pack.Body = TEXT("Test.Armour");
			}
			Hero->RestoreRecord(Record);
			Press({EKeys::C});
			Wait(1);
			return false;
		}
		case 1:
			Quick = Shown(TEXT("Quick damage"), Case.Quick);
			Power = Shown(TEXT("Power damage"), Case.Power);
			Cost = Shown(TEXT("Block cost"), Case.Cost);
			Guard = Shown(TEXT("Guard time"), Case.Guard) / 1000.;
			Protection = Shown(TEXT("Protection"), Case.Protection);
			Health = Shown(TEXT("Maximum health"), Case.Health);
			Stamina = Shown(TEXT("Maximum stamina"), Case.Stamina);
			Press({EKeys::C});
			return false;
		case 2:
			Hero->Heal(100000);
			Hero->RestoreStamina(100000);
			Test.TestEqual(TEXT("Healing stops at the sheet's health"), Hero->Health(), Health);
			Test.TestEqual(TEXT("Rest stops at the sheet's stamina"), Hero->Stamina(),
			               static_cast<float>(Stamina));
			Stone = PlaceStone();
			Wait(.2);
			return false;
		case 3:
			Tap(EKeys::LeftMouseButton);
			Wait(.5);
			return false;
		case 4:
			Lost(TEXT("A quick strike"), Quick);
			Wait(1);
			return false;
		case 5:
			SendVaultKey(Player, EKeys::LeftMouseButton, true);
			Wait(.9);
			return false;
		case 6:
			SendVaultKey(Player, EKeys::LeftMouseButton, false);
			Wait(.5);
			return false;
		case 7:
			Lost(TEXT("A quick and a power strike"), Quick + Power);
			if (auto* Life = Stone.Get())
				Life->GetOwner()->Destroy();
			Wait(1);
			return false;
		case 8:
			Hero->RestoreStamina(100000);
			Tap(EKeys::RightMouseButton);
			Wait(Guard - .05);
			return false;
		case 9:
			Hero->RestoreStamina(100000);
			Suffer(TEXT("A guard until just before its time is up"), 0, Cost);
			Wait(1);
			return false;
		case 10:
			Hero->RestoreStamina(100000);
			Tap(EKeys::RightMouseButton);
			// The press is heard on the next frame.
			Wait(Guard + .05);
			return false;
		default:
			Suffer(TEXT("A blow just after it"), 30 - Protection, 0);
			Stage = 0;
			Wait(1);
			return ++At == UE_ARRAY_COUNT(Cases);
		}
	}
	int32 Shown(const TCHAR* Label, int32 Expected) const
	{
		const int32 Value = FCString::Atoi(*Now(Label));
		Test.TestEqual(FString::Printf(TEXT("%s of loadout %d"), Label, At), Value, Expected);
		return Value;
	}
	void Lost(const TCHAR* What, int32 Damage) const
	{
		const auto* Life = Stone.Get();
		Test.TestEqual(FString::Printf(TEXT("%s with loadout %d"), What, At),
		               Life ? 100 - Life->Health : INDEX_NONE, Damage);
	}
	void Suffer(const TCHAR* What, int32 Wound, int32 Effort) const
	{
		const int32 HealthBefore = Hero->Health();
		const float StaminaBefore = Hero->Stamina();
		Hero->ReceiveImpact(30);
		Test.TestEqual(FString::Printf(TEXT("%s, health with loadout %d"), What, At),
		               HealthBefore - Hero->Health(), Wound);
		Test.TestEqual(FString::Printf(TEXT("%s, stamina with loadout %d"), What, At),
		               StaminaBefore - Hero->Stamina(), static_cast<float>(Effort));
	}
	TWeakObjectPtr<UVaultVitality> Stone;
	int32 At = 0, Quick = 0, Power = 0, Cost = 0, Protection = 0, Health = 0, Stamina = 0;
	double Guard = 0;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSheetSpendTest, "HollowVault.SheetSpend",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSheetSpendTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FSheet(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSheetKeysTest, "HollowVault.SheetKeys",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSheetKeysTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FSheetKeys(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSheetFightTest, "HollowVault.SheetFight",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSheetFightTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FSheetFight(*this));
	return true;
}
#endif
