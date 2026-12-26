#if WITH_DEV_AUTOMATION_TESTS
#include "VaultRoughWalk.h"

// Ways past a foe that nobody has to fight.
namespace RoughMineFight
{
using namespace VaultRoughMine;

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
	ADD_LATENT_AUTOMATION_COMMAND(FPassOx(*this));
	return true;
}
#endif
