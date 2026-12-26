#if WITH_DEV_AUTOMATION_TESTS
#include "VaultMineWalk.h"
#include "UnrealClient.h"

namespace MineRewards
{
// Take both rewards where they lie, use them, and see what each is worth.
class FTakeBoth final : public MineWalk::FWalker
{
	using FWalker::FWalker;

	void Picture(FString Name)
	{
		Do([Name] {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")))
				FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("MineRewards%s.png"), *Name),
				                                      false, false);
		});
		Pause(.25);
	}
	void Wear(FName Armour)
	{
		Do([this, Armour] {
			auto Record = Hero->CaptureRecord();
			Record.Health = Record.Attributes.MaxHealth();
			Record.Pack.Owned.Add({Armour, Armour});
			Record.Pack.Body = Armour;
			Hero->RestoreRecord(Record);
		});
	}
	void Prepare() override
	{
		Ready();
		Do([this] { GoTo({-11330, 285, 782}); });
		Pause(.4);
		Do([this] { LookAt({-11400, 135, 770}); });
		Pause(1.2);
		Picture(TEXT("BarFound"));
		Use({-11400, 128, 780}, TEXT("Take Scaling bar"));
		Slay(VaultMine::NorthDelver);
		Slay(VaultMine::SouthDelver);
		Do([this] { GoTo({-10440, -715, 652}); });
		Pause(.4);
		Do([this] { LookAt({-10440, -590, 640}); });
		Pause(1.2);
		Picture(TEXT("BrigandineFound"));
		Use({-10440, -590, 645}, TEXT("Take Miner's brigandine"));
		Do([this] {
			Test.TestEqual(TEXT("Carries the bar"), Carried(TEXT("ScalingBar")), 1);
			Test.TestEqual(TEXT("Carries the brigandine"), Carried(TEXT("Brigandine")), 1);
			Tap(EKeys::Tab);
		});
		Pause(.4);
		Until(TEXT("the brigandine in the pack"), [this] {
			const auto Page = HUD().MenuPage();
			if (Page.Pack && Page.Pack->Item == TEXT("Miner's brigandine"))
				return true;
			Tap(EKeys::Down);
			return false;
		});
		Do([this] {
			Test.TestTrue(TEXT("The pack tells what the brigandine does"),
			              HUD().MenuPage().Body.Contains(TEXT("Take 4 less damage per unblocked hit")));
		});
		Picture(TEXT("Pack"));
		Do([this] {
			Tap(EKeys::Tab);
			GoTo(VaultMine::Inside + FVector(0, 0, 92));
			Player->SetControlRotation({-4, 180, 0});
		});

		for (const bool bShield : {false, true})
		{
			const FString Hands = bShield ? TEXT("Shield") : TEXT("");
			Do([this, bShield] { Arm({TEXT("ScalingBar"), bShield}); });
			Pause(1.5);
			Picture(TEXT("Ready") + Hands);
			Do([this] { SendVaultKey(Player, EKeys::LeftMouseButton, true); });
			Pause(.75);
			Picture(TEXT("Drawn") + Hands);
			Do([this] { SendVaultKey(Player, EKeys::LeftMouseButton, false); });
			Pause(.34);
			Picture(TEXT("Lunge") + Hands);
			Pause(1.2);
			Do([this] { Tap(EKeys::RightMouseButton); });
			Pause(.14);
			Picture(TEXT("Guard") + Hands);
			Pause(1);
		}

		// The same blow with nothing worn, with Bryn's leather and with the brigandine.
		for (const auto& [Armour, Loss] :
		     {std::pair<const TCHAR*, int32>{TEXT("LeatherArmour"), 20}, {TEXT("Brigandine"), 18}})
		{
			Wear(Armour);
			Do([this, Armour, Loss] {
				Hero->ReceiveImpact(22);
				Test.TestEqual(FString(TEXT("Lost to a blow of 22 in ")) + Armour, Lost(), Loss);
			});
		}
	}
};
} // namespace MineRewards

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMineRewardsTest, "HollowVault.MineRewards",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FMineRewardsTest::RunTest(const FString&)
{
	const auto Item = [](const TCHAR* Id) { return *UVaultInventory::FindItem(Id); };
	const auto Bar = Item(TEXT("ScalingBar"));
	const auto Rate = [](const FVaultItem& It) {
		return It.QuickDamage / (It.QuickImpact + It.QuickRecovery);
	};
	// It reaches further than anything else and pays for that with every other number.
	for (const TCHAR* Other : {TEXT("IronSword"), TEXT("Sword"), TEXT("Dagger"), TEXT("Axe")})
	{
		TestTrue(FString(TEXT("The bar outreaches the ")) + Other,
		         Bar.ActionReach > Item(Other).ActionReach + 60);
		TestTrue(FString(TEXT("The bar is slower to do harm than the ")) + Other,
		         Rate(Bar) < Rate(Item(Other)));
		TestTrue(FString(TEXT("The bar is no heavier than the ")) + Other,
		         Bar.Stagger <= Item(Other).Stagger);
	}
	// All the salvage buys a few tonics. It does not empty the shop.
	int32 Salvage = 0;
	for (const TCHAR* Find : {TEXT("DrillSteels"), TEXT("BrassLamp"), TEXT("OreSample")})
		Salvage += Item(Find).SalePrice();
	TestEqual(TEXT("Marks for all the salvage"), Salvage, 60);
	ADD_LATENT_AUTOMATION_COMMAND(MineRewards::FTakeBoth(*this));
	return true;
}
#endif
