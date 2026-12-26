#if WITH_DEV_AUTOMATION_TESTS
#include "VaultFareCounter.h"
#include "VaultSheetWalk.h"

using namespace VaultSaved;

namespace
{
const FName BrynsCounter(TEXT("Hollowmere.Smithy.Counter"));

// Works the menus with the mouse, and photographs each page. The places to click come from what the HUD has
// drawn, so this scenario always renders.
class FMenus final : public FSheetWalk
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
			Test.TestTrue(TEXT("Nothing can be clicked in the world"), HUD().AllTouches().IsEmpty());
			Test.TestFalse(TEXT("The cursor is hidden in the world"), Player->ShouldShowMouseCursor());
			Get<AVaultFareCounter>(BrynsCounter).Use(*Hero);
			See(TEXT("Notice"));
			return false;
		case 2:
			Test.TestTrue(TEXT("The cursor shows on a page"), Player->ShouldShowMouseCursor());
			Click(EVaultTouch::Cancel);
			Wait(.2);
			return false;
		case 3:
			Test.TestFalse(TEXT("Clicking the hint closes the page"), Hero->HasMenu());
			Test.TestFalse(TEXT("The cursor goes with the page"), Player->ShouldShowMouseCursor());
			return true;
		default:
			return true;
		}
	}
	void See(const TCHAR* Name)
	{
		FTitleWalk::Look(TEXT("Menus"), Name);
	}
	const FVaultTouch* Find(EVaultTouch Kind, int32 Index = 0, int32 Section = INDEX_NONE) const
	{
		const auto* Place = HUD().AllTouches().FindByPredicate([&](const FVaultTouch& It) {
			return It.Kind == Kind && It.Index == Index && (Section == INDEX_NONE || It.Section == Section);
		});
		Test.TestTrue(FString::Printf(TEXT("Something to click at stage %d"), Stage),
		              Place && Place->Area.GetSize().GetMin() > 10);
		return Place;
	}
	void Click(EVaultTouch Kind, int32 Index = 0, int32 Section = INDEX_NONE) const
	{
		if (const auto* Place = Find(Kind, Index, Section))
			Hero->Click(FVaultTouch(*Place));
	}
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMenusTest, "HollowVault.Menus",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FMenusTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FMenus(*this));
	return true;
}
#endif
