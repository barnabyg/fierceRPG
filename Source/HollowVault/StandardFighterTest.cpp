#if WITH_DEV_AUTOMATION_TESTS
#include "VaultAutosave.h"
#include "VaultCharacter.h"
#include "VaultSavedGame.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"

namespace
{
void CheckFighterOption(FAutomationTestBase& Test)
{
	auto Uses = [](const TCHAR* CommandLine, bool bTesting = false) {
		return FVaultAutosave::UsesStandardFighter(CommandLine, bTesting);
	};
	const TCHAR* Asked = TEXT("-game -StandardFighter \"-ExecCmds=Scalability 3,Automation SetFilter "
	                          "Product;RunTests HollowVault.Camp\"");
	Test.TestTrue(TEXT("A launch that is about to run tests can ask"), Uses(Asked));
	Test.TestTrue(TEXT("So can one that is running them"), Uses(TEXT("-game -StandardFighter"), true));
	Test.TestFalse(TEXT("A player cannot"), Uses(TEXT("-game -StandardFighter")));
	Test.TestFalse(TEXT("Nor with a new game"), Uses(TEXT("-game -StandardFighter -NewGame")));
	Test.TestFalse(TEXT("Nor with other commands"),
	               Uses(TEXT("-game -StandardFighter -ExecCmds=\"Scalability 3\"")));
	Test.TestFalse(TEXT("A test that does not ask starts as a player does"),
	               Uses(TEXT("-game \"-ExecCmds=Automation RunTests HollowVault.Camp\""), true));
}

// Game.ps1 launches the game twice with the same save folder.
class FFighterStart final : public VaultSaved::FSavedGame
{
public:
	using FSavedGame::FSavedGame;

private:
	bool Step() override
	{
		switch (ThisLaunch() * 10 + Stage++)
		{
		case 10:
			StartsAfresh();
			Hero->FindComponentByClass<UVaultInventory>()->Collect({TEXT("Test.Flask"), TEXT("Potion"), 1});
			GoTo(BeyondArch);
			return false;
		case 11:
			SavedAt(TEXT("The fighter saves like anyone else"), TEXT("Hollowmere.SunArch"));
			return true;
		case 20:
			SavedAt(TEXT("The second launch carries on"), TEXT("Hollowmere.SunArch"));
			Test.TestEqual(TEXT("With the same pack"), Carried(TEXT("Potion")), 1);
			Test.TestEqual(TEXT("And the same class"), Hero->CaptureRecord().Class, FName(TEXT("Fighter")));
			Test.TestEqual(TEXT("There is still one character"), Files(TEXT("*.save")).Num(), 1);
			First = LastId();
			FCommandLine::Append(TEXT(" -NewGame"));
			Reload();
			return false;
		default:
			StartsAfresh();
			Test.TestNotEqual(TEXT("A new game starts another fighter"), LastId(), First);
			Test.TestEqual(TEXT("The first keeps their save"), Files(TEXT("*.save")).Num(), 2);
			return true;
		}
	}
	void StartsAfresh() const
	{
		SavedAt(TEXT("The game starts in the world"), TEXT("Hollowmere.Arrival"));
		Test.TestFalse(TEXT("Nothing is in the way"), Hero->HasMenu());
		Test.TestTrue(TEXT("The character is the standard fighter"),
		              Hero->CaptureRecord() == FVaultCharacterRecord::StandardFighter());
	}
	FGuid First;
};

class FFighterRoom final : public VaultSaved::FSavedGame
{
public:
	using FSavedGame::FSavedGame;

private:
	bool Step() override
	{
		FVaultCharacterRecord Record = Hero->CaptureRecord();
		Test.TestEqual(TEXT("The room keeps what it put in the pack"), Carried(TEXT("Potion")), 2);
		Record.Pack.Owned.Reset();
		Test.TestTrue(TEXT("The rest is the standard fighter"),
		              Record == FVaultCharacterRecord::StandardFighter());
		Test.TestTrue(TEXT("Nothing is saved"), Files(TEXT("*")).IsEmpty());
		return true;
	}
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFighterStartTest, "HollowVault.FighterStart",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FFighterStartTest::RunTest(const FString&)
{
	CheckFighterOption(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FFighterStart(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFighterRoomTest, "HollowVault.FighterRoom",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FFighterRoomTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FFighterRoom(*this));
	return true;
}
#endif
