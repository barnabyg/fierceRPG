#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "VaultInventory.h"
#include "VaultKeeper.h"
#include "VaultVitality.h"
#include "EngineUtils.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"

// The tables in docs/combat.md that the game's own numbers decide. A test works out each row and expects to
// find it there, so a change to a foe, a weapon or a rule must be made on the page too. Copy the rows from
// the log, where they follow the name of the table.
class FCombatGuide
{
public:
	// Foes with the same health share a row, and so do weapons with the same numbers.
	struct FFoes
	{
		int32 Health = 0;
		TArray<FString> Labels;
	};
	struct FWeapons
	{
		const FVaultItem* Item = nullptr;
		TArray<FString> Labels;
		FString Label() const
		{
			return FString::Join(Labels, TEXT(", "));
		}
	};

	FCombatGuide(FAutomationTestBase& InTest, const TCHAR* InName) : Test(InTest), Name(InName)
	{
		FString Path;
		FParse::Value(FCommandLine::Get(), TEXT("-CombatGuide="), Path, false);
		Test.TestTrue(
		    TEXT("Read docs/combat.md"),
		    FFileHelper::LoadFileToString(Text, *Path, FFileHelper::EHashOptions::None, FILEREAD_Silent));
		Text.ReplaceInline(TEXT("\r\n"), TEXT("\n"));
	}
	void Expect(const FString& Row)
	{
		UE_LOG(LogTemp, Display, TEXT("%s %s"), Name, *Row);
		Test.TestTrue(TEXT("docs/combat.md has the row ") + Row,
		              Text.Contains(Row, ESearchCase::CaseSensitive));
	}
	// Every row of one table, in order and with nothing else in it.
	void ExpectTable(const TArray<FString>& Rows)
	{
		for (const FString& Row : Rows)
			Expect(Row);
		Test.TestTrue(FString(TEXT("docs/combat.md has no other row in the ")) + Name,
		              Text.Contains(TEXT("--- |\n") + FString::Join(Rows, TEXT("\n")) + TEXT("\n\n"),
		                            ESearchCase::CaseSensitive));
	}

	static int32 HitsToKill(int32 Health, int32 Damage)
	{
		return FMath::DivideAndRoundUp(Health, FMath::Max(1, Damage));
	}
	static void AddFoe(TArray<FFoes>& Foes, const FString& Label, int32 Health)
	{
		auto* Row = Foes.FindByPredicate([Health](const FFoes& It) { return It.Health == Health; });
		if (!Row)
			Row = &Foes.Add_GetRef({Health, {}});
		Row->Labels.AddUnique(Label);
		Row->Labels.Sort();
		Foes.Sort([](const FFoes& Left, const FFoes& Right) { return Left.Health < Right.Health; });
	}
	// Everything that can be fought in the adventure.
	static TArray<FFoes> Adventure(UWorld* World)
	{
		TArray<FFoes> Foes;
		for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
			if (const auto* Life = Actor->FindComponentByClass<UVaultVitality>())
				AddFoe(Foes, Life->Label, Life->MaxHealth());
		return Foes;
	}
	// The same with the keeper's alternate form.
	static TArray<FFoes> Everyone(UWorld* World)
	{
		auto Foes = Adventure(World);
		if (const auto* Frost = LoadClass<AVaultKeeper>(nullptr, TEXT("/Game/Keeper/BP_Frost.BP_Frost_C")))
		{
			const auto& Form = Frost->GetDefaultObject<AVaultKeeper>()->Form;
			AddFoe(Foes, Form.Label, Form.Health);
		}
		return Foes;
	}
	static TArray<FWeapons> Weapons()
	{
		auto Numbers = [](const FVaultItem& It) {
			return TArray<float>{static_cast<float>(It.QuickDamage),
			                     static_cast<float>(It.PowerDamage),
			                     It.QuickPerStrength,
			                     It.PowerPerStrength,
			                     It.QuickCost,
			                     It.PowerCost,
			                     It.ChargeTime,
			                     It.QuickImpact,
			                     It.QuickRecovery,
			                     It.PowerImpact,
			                     It.PowerRecovery};
		};
		TArray<FWeapons> Found;
		for (const FVaultItem& Item : GetDefault<UVaultInventory>()->Items)
		{
			if (Item.HeldMesh.IsEmpty() || Item.bOffHand)
				continue;
			auto* Same =
			    Found.FindByPredicate([&](const FWeapons& It) { return Numbers(*It.Item) == Numbers(Item); });
			(Same ? *Same : Found.Add_GetRef({&Item, {}})).Labels.Add(Item.Label);
		}
		return Found;
	}

private:
	FAutomationTestBase& Test;
	const TCHAR* Name;
	FString Text;
};
#endif
