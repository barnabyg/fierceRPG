#if WITH_DEV_AUTOMATION_TESTS
#include "VaultAttributes.h"
#include "VaultInventory.h"
#include "VaultKeeper.h"
#include "VaultSavedGame.h"

namespace
{
constexpr int32 MostStrength = 7;

// Foes that fall to the same damage share a row.
struct FFoes
{
	int32 Health = 0;
	TArray<FString> Labels;
};
struct FWeapons
{
	const FVaultItem* Item = nullptr;
	TArray<FString> Labels;
};
using FStrike = int32 (FVaultAttributes::*)(const FVaultItem&) const;

int32 HitsToKill(int32 Health, int32 Damage)
{
	return FMath::DivideAndRoundUp(Health, FMath::Max(1, Damage));
}
void AddFoe(TArray<FFoes>& Foes, const FString& Label, int32 Health)
{
	auto* Row = Foes.FindByPredicate([Health](const FFoes& It) { return It.Health == Health; });
	if (!Row)
		Row = &Foes.Add_GetRef({Health, {}});
	Row->Labels.AddUnique(Label);
	Row->Labels.Sort();
	Foes.Sort([](const FFoes& Left, const FFoes& Right) { return Left.Health < Right.Health; });
}
FString TableRow(const FWeapons& Weapon, const TCHAR* Attack, const FString& Against,
                 TFunctionRef<int32(const FVaultAttributes&)> Value)
{
	FString Row = FString::Printf(TEXT("| %s | %s | %s |"), *FString::Join(Weapon.Labels, TEXT(", ")), Attack,
	                              *Against);
	for (int32 Points = 0; Points <= MostStrength; ++Points)
		Row += FString::Printf(TEXT(" %d |"), Value({Points}));
	return Row;
}

// Spends points in the pack as a player does, then strikes something.
class FSpendAndStrike final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		const auto Page = HUD().MenuPage();
		const auto Bars = HUD().Resources();
		switch (Stage++)
		{
		case 0: {
			FVaultCharacterRecord Record;
			Record.Experience.XP = 200;
			Record.Experience.Pending = 2;
			Record.Health = 60;
			Record.Pack.Owned = {{TEXT("Test.Sword"), TEXT("IronSword")}};
			Record.Pack.Equipped = TEXT("Test.Sword");
			Record.Pack.bDraw = true;
			Hero->RestoreRecord(Record);
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		}
		case 1:
			if (!Test.TestTrue(TEXT("The pack offers three attributes"),
			                   Page.Pack && Page.Pack->Increases.Num() == 3))
				return true;
			Offers(Page, 0, {TEXT("1"), TEXT("Strength")}, TEXT("+3 quick, +1 power damage"));
			Offers(Page, 1, {TEXT("2"), TEXT("Vigour")}, TEXT("+10 maximum health"));
			Offers(Page, 2, {TEXT("3"), TEXT("Endurance")}, TEXT("+10 maximum stamina"));
			Test.TestTrue(TEXT("The sword starts at its own damage"),
			              Page.Body.Contains(TEXT("20 quick damage, 45 power damage")));
			Tap(EKeys::One);
			Wait(.1);
			break;
		case 2:
			Test.TestTrue(TEXT("Strength raises the damage in the pack"),
			              Page.Body.Contains(TEXT("23 quick damage, 46 power damage")));
			Test.TestTrue(TEXT("It costs a point and heals nothing"),
			              Page.Pack && Page.Pack->UnspentPoints == 1 && Bars.Health == 60 &&
			                  Bars.MaxHealth == 100 && Bars.MaxStamina == 100);
			Tap(EKeys::Two);
			Wait(.1);
			break;
		case 3:
			Test.TestTrue(TEXT("Vigour raises and fills health"),
			              Bars.Health == 110 && Bars.MaxHealth == 110);
			Test.TestTrue(TEXT("Nothing is left to choose"),
			              Page.Pack && Page.Pack->UnspentPoints == 0 && Page.Pack->Increases.IsEmpty());
			Tap(EKeys::One);
			Wait(.1);
			break;
		case 4: {
			Test.TestEqual(TEXT("A spent point cannot be spent again"), Hero->Attributes().Strength, 1);
			Tap(EKeys::Tab);
			FActorSpawnParameters Options;
			Options.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			const FVector Floor = Hero->GetActorLocation() - FVector(0, 0, 90);
			const FVector Ahead = Floor + Hero->GetActorForwardVector() * 130;
			World->SpawnActor<AVaultEffigy>(Ahead, Hero->GetActorRotation(), Options);
			LookAt(Ahead + FVector(0, 0, 120));
			Wait(.6);
			break;
		}
		case 5:
			Tap(EKeys::LeftMouseButton);
			Wait(.5);
			break;
		case 6:
			Struck(TEXT("A quick strike uses Strength"), 77);
			SendVaultKey(Player, EKeys::LeftMouseButton, true);
			Wait(.7);
			break;
		case 7:
			SendVaultKey(Player, EKeys::LeftMouseButton, false);
			Wait(.5);
			break;
		default:
			Struck(TEXT("So does a power strike"), 31);
			return true;
		}
		return false;
	}
	void Offers(const FVaultPage& Page, int32 Index, const FVaultBinding& Choice, const TCHAR* Effect) const
	{
		if (!Page.Pack || !Page.Pack->Increases.IsValidIndex(Index))
			return;
		const auto& Increase = Page.Pack->Increases[Index];
		Test.TestTrue(*Choice.Action, Increase.Choice == Choice);
		Test.TestEqual(TEXT("Its effect"), Increase.Effect, FString(Effect));
	}
	void Struck(const TCHAR* What, int32 Left) const
	{
		const auto* Foe = HUD().FocusedFoe();
		Test.TestEqual(What, Foe ? Foe->Health : INDEX_NONE, Left);
	}
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAttributesTest, "HollowVault.Attributes",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FAttributesTest::RunTest(const FString&)
{
	const FVaultAttributes None;
	TestTrue(TEXT("Without points health and stamina are 100"),
	         None.MaxHealth() == 100 && None.MaxStamina() == 100);
	const FVaultAttributes Some{0, 2, 3};
	TestTrue(TEXT("Vigour and Endurance add 10 each"), Some.MaxHealth() == 120 && Some.MaxStamina() == 130);
	TestTrue(TEXT("A point can be tried without spending it"),
	         Some.With(EVaultAttribute::Vigour).MaxHealth() == 130 && Some.MaxHealth() == 120);
	TestTrue(TEXT("Absurd points stop at the largest value"),
	         FVaultAttributes{0, MAX_int32, MAX_int32}.MaxHealth() == MAX_int32);
	auto Starts = [&](const TCHAR* Id, int32 Quick, int32 Power) {
		const auto* Item = UVaultInventory::FindItem(Id);
		TestTrue(FString(Id) + TEXT(" keeps its damage without points"),
		         Item && None.QuickDamage(*Item) == Quick && None.PowerDamage(*Item) == Power);
	};
	Starts(TEXT("IronSword"), 20, 45);
	Starts(TEXT("Sword"), 20, 45);
	Starts(TEXT("Dagger"), 14, 28);
	Starts(TEXT("Axe"), 26, 48);
	TestEqual(TEXT("A choice shows the effect on the weapon in hand"),
	          None.Effect(EVaultAttribute::Strength, UVaultInventory::FindItem(TEXT("Dagger"))),
	          FString(TEXT("+2 quick, +3 power damage")));

	const auto* Axe = UVaultInventory::FindItem(TEXT("Axe"));
	const FVaultAttributes One{1};
	TestTrue(TEXT("Half points round down in total, and each choice shows its own share"),
	         Axe && One.QuickDamage(*Axe) == 29 && One.PowerDamage(*Axe) == 50 &&
	             None.Effect(EVaultAttribute::Strength, Axe) == TEXT("+3 quick, +2 power damage") &&
	             One.Effect(EVaultAttribute::Strength, Axe) == TEXT("+4 quick, +3 power damage"));

	// Everything that can be fought in the adventure, and the keeper's alternate form.
	auto* World = GEngine->GetCurrentPlayWorld();
	if (!TestNotNull(TEXT("Playable world"), World))
		return false;
	TArray<FFoes> Foes;
	for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
		if (const auto* Life = Actor->FindComponentByClass<UVaultVitality>())
			AddFoe(Foes, Life->Label, Life->MaxHealth());
	const TArray<FFoes> Adventure = Foes;
	const auto* Frost = LoadClass<AVaultKeeper>(nullptr, TEXT("/Game/Keeper/BP_Frost.BP_Frost_C"));
	if (!TestNotNull(TEXT("Alternate keeper"), Frost))
		return false;
	const auto& Form = Frost->GetDefaultObject<AVaultKeeper>()->Form;
	AddFoe(Foes, Form.Label, Form.Health);

	TArray<FWeapons> Weapons;
	for (const FVaultItem& Item : GetDefault<UVaultInventory>()->Items)
	{
		if (Item.HeldMesh.IsEmpty() || Item.bOffHand)
			continue;
		auto* Same = Weapons.FindByPredicate([&Item](const FWeapons& It) {
			return It.Item->QuickDamage == Item.QuickDamage && It.Item->PowerDamage == Item.PowerDamage &&
			       It.Item->QuickPerStrength == Item.QuickPerStrength &&
			       It.Item->PowerPerStrength == Item.PowerPerStrength;
		});
		(Same ? *Same : Weapons.Add_GetRef({&Item, {}})).Labels.Add(Item.Label);
	}

	// docs/combat.md holds the expected table, so a change to a foe, a weapon or the rule must be made there
	// too. Copy the rows from the log.
	FString Path, Guide;
	FParse::Value(FCommandLine::Get(), TEXT("-CombatGuide="), Path, false);
	TestTrue(TEXT("Read docs/combat.md"),
	         FFileHelper::LoadFileToString(Guide, *Path, FFileHelper::EHashOptions::None, FILEREAD_Silent));
	const std::pair<const TCHAR*, FStrike> Attacks[] = {{TEXT("Quick"), &FVaultAttributes::QuickDamage},
	                                                    {TEXT("Power"), &FVaultAttributes::PowerDamage}};
	int32 Rows = 0;
	auto Expect = [&](const FString& Row) {
		++Rows;
		UE_LOG(LogTemp, Display, TEXT("StrengthTable %s"), *Row);
		TestTrue(TEXT("docs/combat.md has the row ") + Row, Guide.Contains(Row, ESearchCase::CaseSensitive));
	};
	TArray<FString> Idle, Trivial;
	for (const auto& Weapon : Weapons)
	{
		const FVaultItem& Item = *Weapon.Item;
		for (const auto& [Attack, Damage] : Attacks)
		{
			Expect(TableRow(Weapon, Attack, TEXT("Damage"),
			                [&](const FVaultAttributes& It) { return (It.*Damage)(Item); }));
			for (const auto& Foe : Foes)
				Expect(TableRow(
				    Weapon, Attack,
				    FString::Printf(TEXT("%s, %d health"), *FString::Join(Foe.Labels, TEXT(", ")),
				                    Foe.Health),
				    [&](const FVaultAttributes& It) { return HitsToKill(Foe.Health, (It.*Damage)(Item)); }));
		}
		// The barrow gives at most 4 points before the keeper. Nothing with 60 health or more may fall to one
		// strike there.
		for (const auto& [Attack, Damage] : Attacks)
			for (const auto& Foe : Adventure)
				if (Foe.Health >= 60 && HitsToKill(Foe.Health, (FVaultAttributes{4}.*Damage)(Item)) < 2)
					Trivial.Add(Weapon.Labels[0] + TEXT(" against ") + Foe.Labels[0]);
		// A point is idle if no foe in the adventure falls in fewer hits.
		for (int32 Points = 1; Points <= MostStrength; ++Points)
		{
			const FVaultAttributes Before{Points - 1}, After{Points};
			bool bHelps = false;
			for (const auto& [Attack, Damage] : Attacks)
				for (const auto& Foe : Adventure)
					bHelps |= HitsToKill(Foe.Health, (After.*Damage)(Item)) <
					          HitsToKill(Foe.Health, (Before.*Damage)(Item));
			if (!bHelps)
				Idle.Add(FString::Printf(TEXT("%s %d"), *Weapon.Labels[0], Points));
		}
	}
	int32 Written = 0;
	TArray<FString> Lines;
	Guide.ParseIntoArrayLines(Lines);
	for (const FString& Line : Lines)
		Written += Line.Contains(TEXT("| Quick |")) || Line.Contains(TEXT("| Power |"));
	TestEqual(TEXT("docs/combat.md has no other rows"), Written, Rows);
	TestEqual(TEXT("Points that save no hit against any foe"), FString::Join(Idle, TEXT(", ")),
	          FString(TEXT("Iron sword 6")));

	TestEqual(TEXT("Fights that end in one strike"), FString::Join(Trivial, TEXT(", ")), FString());

	ADD_LATENT_AUTOMATION_COMMAND(FSpendAndStrike(*this));
	return !HasAnyErrors();
}
#endif
