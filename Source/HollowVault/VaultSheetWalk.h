#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "VaultInventory.h"
#include "VaultSentinel.h"
#include "VaultTitleWalk.h"

namespace VaultSaved
{
// For scenarios that read the character sheet.
class FSheetWalk : public FTitleWalk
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
	// Photograph the page for -CaptureSheet.
	void Look(const TCHAR* Name)
	{
		if (FParse::Param(FCommandLine::Get(), TEXT("CaptureSheet")))
			FTitleWalk::Look(TEXT("Sheet"), Name);
	}
	void Asks(const TCHAR* Question, int32 Answer = 0) const
	{
		Test.TestTrue(FString::Printf(TEXT("It asks: %s"), Question),
		              Details().Groups.Num() == 1 && Details().Groups[0].Heading == Question);
		Test.TestTrue(TEXT("The answers start on no"),
		              Page().Rows.Num() == 2 && Page().Rows[0] == TEXT("No") && Page().Selected == Answer);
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
	static void AddShield(FVaultCharacterRecord& Record)
	{
		Record.Pack.Owned.Add({TEXT("Test.Shield"), TEXT("Shield")});
		Record.Pack.OffHand = TEXT("Test.Shield");
	}
	// Spend a point on this many rows below the one that the open sheet is on.
	void Spend(int32 Row = 0)
	{
		for (const FKey& Key : SpendKeys(Row))
			Press({Key});
	}
	// The damage that a foe or a stone has taken.
	static int32 Suffered(const TWeakObjectPtr<UVaultVitality>& Life)
	{
		const auto* It = Life.Get();
		return It ? It->MaxHealth() - It->Health : INDEX_NONE;
	}
	// Within reach of the dagger, with its shield up.
	AVaultSentinel* PlaceSentinel()
	{
		FActorSpawnParameters Options;
		Options.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		const FVector Ahead = Hero->GetActorForwardVector().GetSafeNormal2D();
		auto* Sentinel = World->SpawnActor<AVaultSentinel>(
		    Hero->GetActorLocation() + Ahead * 105 + FVector(0, 0, 6), (-Ahead).Rotation(), Options);
		if (Sentinel)
			LookAt(Sentinel->GetActorLocation() + FVector(0, 0, 37));
		return Sentinel;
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
} // namespace VaultSaved
#endif
