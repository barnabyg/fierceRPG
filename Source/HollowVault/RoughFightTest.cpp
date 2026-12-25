#if WITH_DEV_AUTOMATION_TESTS
#include "VaultClass.h"
#include "VaultKeeper.h"
#include "VaultRoughWalk.h"

// Walker, with the starting equipment and no points spent, against the stand-ins. Every blow and block comes
// from a key press, as in BalanceTest.cpp.
namespace RoughMineFight
{
using namespace VaultRoughMine;

// How a scripted player blocks: seconds before each blow in turn, then from the start again. A negative
// number is a blow that they do not try to block.
struct FHands
{
	const TCHAR* Label;
	TArray<double> Leads;
	bool bMustWin;
};

class FHakonFight final : public RoughWalk::FWalker
{
public:
	FHakonFight(FAutomationTestBase& InTest, FHands InHands) : FWalker(InTest), Hands(MoveTemp(InHands))
	{
	}

private:
	void Prepare() override
	{
		Ready();
		Do([this] {
			Test.TestTrue(TEXT("Walker's points are unspent"), Hero->Experience().Pending > 0);
			GoTo({-9610, -2580, 92});
			// Draw the sword.
			Tap(EKeys::R);
		});
		Pause(1);
		Do([this] {
			Started = World->GetTimeSeconds();
			Weapon = UVaultInventory::FindItem(TEXT("IronSword"));
		});
		Until(TEXT("the end of the fight"), [this] { return Fight(); }, 150);
		Do([this] {
			SendVaultKey(Player, EKeys::W, false);
			const int32 Left = Get(VaultRoughMine::Hakon).FindComponentByClass<UVaultVitality>()->Health;
			UE_LOG(
			    LogTemp, Display,
			    TEXT("RoughMine fight, %s: Walker has %d of %d health, Hakon %d, after %d blows in %.0f s"),
			    Hands.Label, Hero->Health(), Hero->Attributes().MaxHealth(), Left, Blows,
			    World->GetTimeSeconds() - Started);
			if (Hands.bMustWin)
				Test.TestTrue(FString(TEXT("Walker beats Hakon with ")) + Hands.Label,
				              Left <= 0 && !Hero->IsDefeated());
		});
		if (!Hands.bMustWin)
			return;
		Do([this] { Test.TestEqual(TEXT("XP for Hakon"), Hero->Experience().XP, 350 + 160); });
		// He can be spoken to where he fell, whatever ground the fight covered.
		Pause(2.5);
		Path({{-9900, -3000}, {-9900, -3215}});
		AskHakon();
		Reads(TEXT("We were alive"));
		Dismiss();
	}
	// Block while he warns, then strike while he recovers. Say when it is over.
	bool Fight()
	{
		const double Time = World->GetTimeSeconds();
		auto& Foe = Get<AVaultKeeper>(VaultRoughMine::Hakon);
		const auto* Life = Foe.FindComponentByClass<UVaultVitality>();
		if (Life->Health <= 0 || Hero->IsDefeated())
			return true;
		LookAt(Foe.GetActorLocation());
		const double Distance = FVector::Dist2D(Foe.GetActorLocation(), Hero->GetActorLocation());
		SendVaultKey(Player, EKeys::W, Distance > FMath::Min(130., Weapon->ActionReach - 40.));
		const bool bWasThreat = bThreat;
		bThreat = Foe.RaiseFraction() > 0 || Foe.Downswing() > 0;
		if (bThreat && !bWasThreat)
		{
			CueAt = Time;
			Lead = Hands.Leads[Blows++ % Hands.Leads.Num()];
			bGuarded = false;
		}
		if (bThreat && !bGuarded && Lead >= 0 && Time >= CueAt + Foe.Form.Warning - Lead)
		{
			Tap(EKeys::RightMouseButton);
			bGuarded = true;
		}
		if (bWasThreat && !bThreat)
		{
			OpenUntil = Time + AVaultKeeper::Recovery;
			// A person needs a moment to see that the blow is over.
			BusyUntil = FMath::Max(BusyUntil, Time + .25);
		}
		// Keep enough stamina for the next block.
		if (Time >= BusyUntil && Time + Weapon->QuickImpact < OpenUntil &&
		    Distance < Weapon->ActionReach + 20 && Hero->Stamina() >= Weapon->QuickCost + Weapon->BlockCost &&
		    !Hero->IsExhausted())
		{
			Tap(EKeys::LeftMouseButton);
			BusyUntil = Time + Weapon->QuickImpact + Weapon->QuickRecovery + .02;
		}
		return false;
	}

	const FHands Hands;
	const FVaultItem* Weapon = nullptr;
	double Started = 0, CueAt = 0, Lead = 0, OpenUntil = 0, BusyUntil = 0;
	bool bThreat = false, bGuarded = false;
	int32 Blows = 0;
};

// Past the Pit Ox at a walk, by the wall, with the foe alive.
class FPassOx final : public RoughWalk::FWalker
{
	using FWalker::FWalker;
	void Prepare() override
	{
		Ready();
		Do([this] { GoTo({-11890, 400, 532}); });
		Pause(.3);
		DownOxRoad();
		Do([this] {
			UE_LOG(LogTemp, Display, TEXT("RoughMine past the Ox: Walker has %d of %d health"),
			       Hero->Health(), Hero->Attributes().MaxHealth());
			Test.TestTrue(TEXT("The Ox is alive"),
			              Get(PitOx).FindComponentByClass<UVaultVitality>()->Health > 0);
			Test.TestEqual(TEXT("Walker is unhurt"), Hero->Health(), Hero->Attributes().MaxHealth());
			StandsNear({-9640, -1540, 120});
		});
	}
	void StandsNear(FVector Floor) const
	{
		Test.TestTrue(TEXT("Reached the Fall, at ") + Where(),
		              FVector::Dist(Hero->GetActorLocation(), Floor + FVector(0, 0, 90)) < 60);
	}
};
} // namespace RoughMineFight

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRoughMineFightTest, "HollowVault.MineFight",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRoughMineFightTest::RunTest(const FString&)
{
	using namespace RoughMineFight;
	ADD_LATENT_AUTOMATION_COMMAND(FHakonFight(*this, FHands{TEXT("perfect blocks"), {.15}, true}));
	// Half the guards fail: one goes up too soon, and one not at all.
	ADD_LATENT_AUTOMATION_COMMAND(
	    FHakonFight(*this, FHands{TEXT("half the blocks"), {.15, .6, .15, -1}, true}));
	// Only to report. Nobody has to win without blocking.
	ADD_LATENT_AUTOMATION_COMMAND(FHakonFight(*this, FHands{TEXT("no blocks"), {-1}, false}));
	ADD_LATENT_AUTOMATION_COMMAND(FPassOx(*this));
	return true;
}
#endif
