#if WITH_DEV_AUTOMATION_TESTS
#include "VaultChapel.h"
#include "VaultKeeper.h"
#include "VaultPickup.h"
#include "VaultPlace.h"
#include "VaultSavedGame.h"

namespace
{
// Earns everything that the barrow gives, without the mine, in the ordinary world, then more than anyone
// needs.
class FEarnEverything final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		switch (Stage++)
		{
		case 0:
			SolveMural();
			break;
		case 1:
			for (TActorIterator<AVaultRootShrine> Shrine(World); Shrine; ++Shrine)
				Shrine->Use(*Hero);
			Defeat(false);
			Test.TestEqual(TEXT("XP from everything before the keeper"), Hero->Experience().XP, 340);
			Test.TestEqual(TEXT("Awards before the keeper"), Hero->Experience().Awards.Num(), 9);
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 2:
			Shows(TEXT("Level 3    140 / 150 XP"), 2, TEXT("2 attribute, 1 skill"));
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 3:
			Defeat(true);
			Test.TestEqual(TEXT("XP with the keeper"), Hero->Experience().XP, 440);
			Test.TestEqual(TEXT("The keeper brings a level"), HUD().LevelNotice(),
			               FString(TEXT("Level 4 reached")));
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 4:
			Shows(TEXT("Level 4    90 / 200 XP"), 3, TEXT("3 attribute, 2 skill"));
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 5:
			Raise(EVaultAttribute::Strength);
			break;
		case 6:
			Raise(EVaultAttribute::Vigour);
			break;
		case 7:
			Raise(EVaultAttribute::Endurance);
			break;
		case 8:
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 9:
			Shows(TEXT("Level 4    90 / 200 XP"), 0, TEXT("2 skill"));
			Test.TestTrue(TEXT("Each point was spent once"), Hero->Attributes() == FVaultAttributes{1, 1, 1});
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 10:
			Get<AVaultPickup>(TEXT("Barrow.Treasury.Namesake")).Use(*Hero);
			TActorIterator<AVaultWell>(World)->Use(*Hero);
			Test.TestEqual(TEXT("XP with the Namesake returned"), Hero->Experience().XP, 490);
			Tap(EKeys::Escape);
			Wait(.1);
			break;
		case 11:
			Hero->AwardExperience(TEXT("Test.Leap"), 310);
			Test.TestEqual(TEXT("Two levels at once"), HUD().LevelNotice(), FString(TEXT("Level 6 reached")));
			Hero->AwardExperience(TEXT("Test.Further"), 5000);
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		default:
			Shows(TEXT("Level 6    Top level"), 2, TEXT("2 attribute, 3 skill"));
			return true;
		}
		return false;
	}
	void Defeat(bool bKeeper) const
	{
		TArray<UVaultVitality*> Foes;
		for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
			if (auto* Life = Actor->FindComponentByClass<UVaultVitality>();
			    Life && Life->RewardXP > 0 && !VaultPlace::IsInMine(Actor->GetActorLocation()) &&
			    !VaultPlace::IsInHouse(Actor->GetActorLocation()) && Actor->IsA<AVaultKeeper>() == bKeeper)
				Foes.Add(Life);
		for (auto* Life : Foes)
			Test.TestTrue(TEXT("Defeat ") + Life->Label, Life->Hit(Life->Health, 0, *Hero));
	}
	void Shows(const TCHAR* Progress, int32 Points, const TCHAR* ToSpend) const
	{
		const auto Page = HUD().MenuPage();
		Test.TestEqual(TEXT("The pack's level and XP"), Page.Pack ? Page.Pack->Progress : FString(),
		               FString(Progress));
		Test.TestEqual(TEXT("Points waiting"), Hero->Experience().Pending, Points);
		Test.TestEqual(TEXT("The pack points to the sheet while any wait"),
		               Page.Pack ? Page.Pack->Waiting : FString(),
		               FString::Printf(TEXT("To spend: %s. Press C."), ToSpend));
	}
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLevelsTest, "HollowVault.Levels",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FLevelsTest::RunTest(const FString&)
{
	const struct
	{
		int32 XP, Level, ToNext, AttributePoints, SkillPoints, NextSkill;
		const TCHAR* Text;
	} Cases[] = {{0, 1, 100, 0, 0, 2, TEXT("Level 1    0 / 100 XP")},
	             {99, 1, 1, 0, 0, 2, TEXT("Level 1    99 / 100 XP")},
	             {100, 2, 100, 1, 1, 4, TEXT("Level 2    0 / 100 XP")},
	             {199, 2, 1, 1, 1, 4, TEXT("Level 2    99 / 100 XP")},
	             {200, 3, 150, 2, 1, 4, TEXT("Level 3    0 / 150 XP")},
	             {349, 3, 1, 2, 1, 4, TEXT("Level 3    149 / 150 XP")},
	             {350, 4, 200, 3, 2, 6, TEXT("Level 4    0 / 200 XP")},
	             {549, 4, 1, 3, 2, 6, TEXT("Level 4    199 / 200 XP")},
	             {550, 5, 250, 4, 2, 6, TEXT("Level 5    0 / 250 XP")},
	             {799, 5, 1, 4, 2, 6, TEXT("Level 5    249 / 250 XP")},
	             {800, 6, 0, 5, 3, 0, TEXT("Level 6    Top level")},
	             {MAX_int32, 6, 0, 5, 3, 0, TEXT("Level 6    Top level")}};
	for (const auto& Case : Cases)
	{
		FVaultExperience It;
		It.Gain(Case.XP);
		const FString Where = FString::Printf(TEXT("%d XP: "), Case.XP);
		TestEqual(Where + TEXT("level"), It.Level(), Case.Level);
		TestEqual(Where + TEXT("XP to the next level"), It.ToNextLevel(), Case.ToNext);
		TestEqual(Where + TEXT("attribute points earned"), It.AttributePoints(), Case.AttributePoints);
		TestEqual(Where + TEXT("skill points earned"), It.SkillPoints(), Case.SkillPoints);
		TestEqual(Where + TEXT("level of the next skill point"), It.NextSkillLevel(), Case.NextSkill);
		TestEqual(Where + TEXT("every attribute point waits at once"), It.Pending, Case.AttributePoints);
		TestEqual(Where + TEXT("text"), It.Description(), FString(Case.Text));
	}
	FVaultExperience Full;
	Full.Gain(MAX_int32);
	Full.Gain(MAX_int32);
	TestTrue(TEXT("XP stops at the largest number"), Full.XP == MAX_int32 && Full.Pending == 5);

	ADD_LATENT_AUTOMATION_COMMAND(FEarnEverything(*this));
	return !HasAnyErrors();
}
#endif
