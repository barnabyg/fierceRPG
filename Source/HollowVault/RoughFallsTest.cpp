#if WITH_DEV_AUTOMATION_TESTS
#include "VaultRoughWalk.h"

// Drops the character off everything in the rough mine that has an edge, then walks them out again.
namespace RoughMineFalls
{
class FFalls final : public RoughWalk::FWalker
{
	using FWalker::FWalker;

	// Land somewhere in the head of the shaft, then climb its stair to the Winding Hall.
	void Climb()
	{
		Until(TEXT("a landing"), [this] { return Hero->GetCharacterMovement()->IsMovingOnGround(); });
		Pause(.4);
		// Off the cage and into the stair well, or straight onto the bridge.
		Do([this] {
			const FVector At = Hero->GetActorLocation();
			Test.TestTrue(TEXT("The jammed cage stops the fall at ") + Where(), At.Z > 600 + 80);
		});
		static const FVector2D Corners[] = {{-9655, -523}, {-10045, -523}, {-10045, -133}, {-9655, -133}};
		for (int32 Corner = 0; Corner < UE_ARRAY_COUNT(Corners); ++Corner)
			GoUnless(Corners[Corner], [this, Corner] {
				// Each flight rises 120 from the staging at 600: south, west, then north.
				const double Feet = Hero->GetCharacterMovement()->GetActorFeetLocation().Z;
				return Feet > 950 || Corner < FMath::CeilToInt((Feet - 605) / 120);
			});
		Path({{-9450, -133}});
		Stands(TEXT("Back in the Winding Hall"), 960);
	}
	void DropInto(double X, double Y, double Z = 1130)
	{
		Do([this, X, Y, Z] { GoTo({X, Y, Z}); });
		Pause(.3);
	}
	TOptional<FVaultSnapshot> Moving;
	float MovingHeight = 0;
	void Prepare() override
	{
		Ready();
		// Straight off the bridge, as a player would.
		Do([this] { GoTo({-9500, -328, 1052}); });
		Pause(.3);
		Path({{-9850, -328}});
		Stands(TEXT("On the roof of the jammed cage"), 600);
		Path({{-9655, -328}});
		Climb();
		for (double X : {-10060., -9950., -9850., -9760., -9650.})
			for (double Y : {-540., -440., -328., -230., -130.})
			{
				DropInto(X, Y);
				Climb();
			}

		// With the cage at the bottom, the fall ends on its roof in the Fall, and there is a way off.
		Do([this] {
			TheCage().Release();
			GoTo({-9400, -328, 1052});
		});
		Until(TEXT("the cage below"), [this] { return TheCage().IsAt(false); });
		Path({{-9850, -328}});
		Stands(TEXT("On the roof at the foot of the shaft"), 360);
		Path({{-9640, -328}});
		Stands(TEXT("Off the roof and into the Fall"), 120);
		// Called up with somebody on the roof, it carries them to the top.
		DropInto(-9850, -328, 700);
		Stands(TEXT("On the roof again"), 360);
		Do([this] { TheCage().Call(true); });
		Until(TEXT("the cage above"), [this] { return TheCage().IsAt(true); });
		Stands(TEXT("Carried up on the roof"), 1200);
		Path({{-9640, -328}});
		Stands(TEXT("Down onto the bridge"), 960);
		// The cage waits for anyone standing under it.
		Do([this] {
			GoTo({-9850, -328, 212});
			TheCage().Call(false);
		});
		Pause(9);
		Do([this] {
			Test.TestFalse(TEXT("The cage does not come down on the hero"), TheCage().IsAt(false));
			Test.TestTrue(TEXT("The hero still stands below"), Hero->GetActorLocation().Z < 220);
		});
		Path({{-9640, -328}});
		Until(TEXT("the cage below"), [this] { return TheCage().IsAt(false); });

		// Each end can call it from the other.
		Do([this] { GoTo({-9490, -470, 1052}); });
		Use({-9562, -470, 1050}, TEXT("Call the cage up"));
		Until(TEXT("the cage above"), [this] { return TheCage().IsAt(true); });
		Path({{-9490, -328}, {-9835, -328}});
		Use({-9940, -268, 1078}, TEXT("Ride down to the Fall"));
		Until(TEXT("the cage below"), [this] { return TheCage().IsAt(false); });
		Path({{-9640, -328}});
		Stands(TEXT("Out of the cage at the foot of the shaft"), 120);

		// A save made while it moves puts it back where it was, and it goes on.
		Do([this] { TheCage().Call(true); });
		Until(TEXT("the cage part way up"), [this] { return TheCage().Snapshot().Height > 300; });
		Do([this] {
			Hero->CaptureSnapshot({TEXT("Rough.Mine.Fall"), {-9610, -1600, 120}, -90, TEXT("the Fall")});
			Moving = Hero->LastSnapshot();
			MovingHeight = TheCage().Snapshot().Height;
			Test.TestTrue(TEXT("Caught in mid-travel"), MovingHeight < AVaultRoughCage::Top - 100);
		});
		Until(TEXT("the cage above"), [this] { return TheCage().IsAt(true); });
		Do([this] {
			Hero->RestoreSnapshot(*Moving);
			Test.TestEqual(TEXT("Back at the same height"), TheCage().Snapshot().Height, MovingHeight);
			Test.TestEqual(TEXT("And seen there"), TheCage().GetActorLocation().Z, 120. + MovingHeight, .1);
			Test.TestFalse(TEXT("At neither end"), TheCage().IsAt(true) || TheCage().IsAt(false));
		});
		Until(TEXT("the cage above once more"), [this] { return TheCage().IsAt(true); });
		Do([this] { TheCage().Call(false); });
		Until(TEXT("the cage below once more"), [this] { return TheCage().IsAt(false); });

		// The way back from the drop is the slope to the Ox Road.
		Slay(VaultRoughMine::SouthDelver);
		Do([this] { GoTo({-10450, -1290, 652}); });
		Path({{-10180, -1290}});
		Stands(TEXT("Out of the Old Workings"), 120);
		Path({{-10150, -1620}, {-10230, -1755}, {-11780, -1755}, {-11950, -1755}});
		Stands(TEXT("On the Ox Road"), 440);

		// Off the timber stages and the stair, onto the spoil.
		Slay(VaultRoughMine::FirstDelver);
		for (double X : {-10950., -11200., -11400.})
		{
			Do([this, X] { GoTo({X, 285, 782}); });
			Path({{X, 430}, {-11700, 480}, {-11900, 490}});
			Stands(TEXT("Out of the Stope"), 440);
		}
		for (double Y : {430., 710.})
		{
			Do([this] { GoTo({-10450, 570, 1000}); });
			Pause(.4);
			Path({{-10450, Y}, {-10780, Y}, {-11100, 520}, {-11700, 480}, {-11900, 490}});
			Stands(TEXT("Down past the stair"), 440);
		}
	}
};
} // namespace RoughMineFalls

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRoughMineFallsTest, "HollowVault.MineFalls",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRoughMineFallsTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(RoughMineFalls::FFalls(*this));
	return true;
}
#endif
