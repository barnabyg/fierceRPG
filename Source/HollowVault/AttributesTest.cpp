#if WITH_DEV_AUTOMATION_TESTS
#include "VaultAttributes.h"
#include "VaultCombatGuide.h"
#include "VaultSavedGame.h"

namespace
{
constexpr int32 MostStrength = 7;

using FStrike = int32 (FVaultAttributes::*)(const FVaultItem&) const;

FString TableRow(const FCombatGuide::FWeapons& Weapon, const TCHAR* Attack, const FString& Against,
                 TFunctionRef<int32(const FVaultAttributes&)> Value)
{
	FString Row = FString::Printf(TEXT("| %s | %s | %s |"), *Weapon.Label(), Attack, *Against);
	for (int32 Points = 0; Points <= MostStrength; ++Points)
		Row += FString::Printf(TEXT(" %d |"), Value({Points}));
	return Row;
}

// Spends points on the character sheet as a player does, then strikes something.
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
			Test.TestTrue(TEXT("The sword starts at its own damage"),
			              VaultMeasured(Page, TEXT("Quick damage")) == TEXT("20") &&
			                  VaultMeasured(Page, TEXT("Power damage")) == TEXT("45"));
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 2:
			Raise(EVaultAttribute::Strength);
			break;
		case 3:
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 4:
			Test.TestTrue(TEXT("Strength raises the damage in the pack"),
			              VaultMeasured(Page, TEXT("Quick damage")) == TEXT("23") &&
			                  VaultMeasured(Page, TEXT("Power damage")) == TEXT("46"));
			Test.TestTrue(TEXT("It costs a point and heals nothing"),
			              Hero->Experience().Pending == 1 && Bars.Health == 60 && Bars.MaxHealth == 100 &&
			                  Bars.MaxStamina == 100);
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 5:
			Raise(EVaultAttribute::Vigour);
			break;
		case 6:
			Test.TestTrue(TEXT("Vigour raises and fills health"),
			              Bars.Health == 110 && Bars.MaxHealth == 110);
			Test.TestEqual(TEXT("Nothing is left to spend"), Hero->Experience().Pending, 0);
			break;
		case 7:
			Raise(EVaultAttribute::Strength);
			break;
		case 8: {
			Test.TestEqual(TEXT("A spent point cannot be spent again"), Hero->Attributes().Strength, 1);
			FActorSpawnParameters Options;
			Options.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			const FVector Floor = Hero->GetActorLocation() - FVector(0, 0, 90);
			const FVector Ahead = Floor + Hero->GetActorForwardVector() * 130;
			World->SpawnActor<AVaultEffigy>(Ahead, Hero->GetActorRotation(), Options);
			LookAt(Ahead + FVector(0, 0, 120));
			Wait(.6);
			break;
		}
		case 9:
			Tap(EKeys::LeftMouseButton);
			Wait(.5);
			break;
		case 10:
			Struck(TEXT("A quick strike uses Strength"), 77);
			SendVaultKey(Player, EKeys::LeftMouseButton, true);
			Wait(.7);
			break;
		case 11:
			SendVaultKey(Player, EKeys::LeftMouseButton, false);
			Wait(.5);
			break;
		default:
			Struck(TEXT("So does a power strike"), 31);
			return true;
		}
		return false;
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
	const auto Foes = FCombatGuide::Everyone(World), Adventure = FCombatGuide::Adventure(World);
	TestTrue(TEXT("The keeper's alternate form is among them"), Foes.Num() > Adventure.Num());
	const auto Weapons = FCombatGuide::Weapons();

	const std::pair<const TCHAR*, FStrike> Attacks[] = {{TEXT("Quick"), &FVaultAttributes::QuickDamage},
	                                                    {TEXT("Power"), &FVaultAttributes::PowerDamage}};
	FCombatGuide Guide(*this, TEXT("StrengthTable"));
	TArray<FString> Rows;
	TArray<FString> Idle, Trivial;
	for (const auto& Weapon : Weapons)
	{
		const FVaultItem& Item = *Weapon.Item;
		for (const auto& [Attack, Damage] : Attacks)
		{
			Rows.Add(TableRow(Weapon, Attack, TEXT("Damage"),
			                  [&](const FVaultAttributes& It) { return (It.*Damage)(Item); }));
			for (const auto& Foe : Foes)
				Rows.Add(TableRow(Weapon, Attack,
				                  FString::Printf(TEXT("%s, %d health"),
				                                  *FString::Join(Foe.Labels, TEXT(", ")), Foe.Health),
				                  [&](const FVaultAttributes& It) {
					                  return FCombatGuide::HitsToKill(Foe.Health, (It.*Damage)(Item));
				                  }));
		}
		// The barrow gives at most 4 points before the keeper. Nothing with 60 health or more may fall to one
		// strike there.
		for (const auto& [Attack, Damage] : Attacks)
			for (const auto& Foe : Adventure)
				if (Foe.Health >= 60 &&
				    FCombatGuide::HitsToKill(Foe.Health, (FVaultAttributes{4}.*Damage)(Item)) < 2)
					Trivial.Add(Weapon.Labels[0] + TEXT(" against ") + Foe.Labels[0]);
		// A point is idle if no foe in the adventure falls in fewer hits.
		for (int32 Points = 1; Points <= MostStrength; ++Points)
		{
			const FVaultAttributes Before{Points - 1}, After{Points};
			bool bHelps = false;
			for (const auto& [Attack, Damage] : Attacks)
				for (const auto& Foe : Adventure)
					bHelps |= FCombatGuide::HitsToKill(Foe.Health, (After.*Damage)(Item)) <
					          FCombatGuide::HitsToKill(Foe.Health, (Before.*Damage)(Item));
			if (!bHelps)
				Idle.Add(FString::Printf(TEXT("%s %d"), *Weapon.Labels[0], Points));
		}
	}
	Guide.ExpectTable(Rows);
	TestEqual(TEXT("Points that save no hit against any foe"), FString::Join(Idle, TEXT(", ")), FString());

	TestEqual(TEXT("Fights that end in one strike"), FString::Join(Trivial, TEXT(", ")), FString());

	ADD_LATENT_AUTOMATION_COMMAND(FSpendAndStrike(*this));
	return !HasAnyErrors();
}
#endif
