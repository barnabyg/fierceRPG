#if WITH_DEV_AUTOMATION_TESTS
#include "VaultCharacter.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCharacterRecordTest, "HollowVault.Record",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCharacterRecordTest::RunTest(const FString&)
{
	// Plain values alone, before any actor is involved.
	FVaultCharacterRecord Plain;
	Plain.Name = TEXT("Asta");
	Plain.Class = TEXT("Fighter");
	Plain.Experience.Awards = {TEXT("Mural"), TEXT("Keeper")};
	Plain.Discoveries = {TEXT("Smithy.Lesson"), TEXT("Edda.Rite")};
	Plain.Pack.Owned = {{TEXT("Camp.Flask"), TEXT("Potion"), 2, {TEXT("Halvar.1")}}};
	const FVaultCharacterRecord Copy = Plain;
	TestTrue(TEXT("A copy matches"), Copy == Plain);
	FVaultCharacterRecord Reordered = Plain;
	Reordered.Discoveries = {TEXT("Edda.Rite"), TEXT("Smithy.Lesson")};
	TestTrue(TEXT("The order of discoveries does not matter"), Reordered == Plain);
	auto Differs = [&](const TCHAR* What, TFunctionRef<void(FVaultCharacterRecord&)> Change) {
		FVaultCharacterRecord Changed = Plain;
		Change(Changed);
		TestTrue(What, Changed != Plain && Copy == Plain);
	};
	using R = FVaultCharacterRecord;
	Differs(TEXT("Name"), [](R& It) { It.Name = TEXT("asta"); });
	Differs(TEXT("Class"), [](R& It) { It.Class = NAME_None; });
	Differs(TEXT("Awards"), [](R& It) { It.Experience.Awards = {TEXT("Mural"), TEXT("Chapel.Shrine")}; });
	Differs(TEXT("XP"), [](R& It) { It.Experience.XP = 1; });
	Differs(TEXT("Points"), [](R& It) { It.Experience.Pending = 1; });
	Differs(TEXT("Strength"), [](R& It) { It.Attributes.Strength = 1; });
	Differs(TEXT("Vigour"), [](R& It) { It.Attributes.Vigour = 1; });
	Differs(TEXT("Endurance"), [](R& It) { It.Attributes.Endurance = 1; });
	Differs(TEXT("Discoveries"), [](R& It) { It.Discoveries.Add(TEXT("Tollhouse.Tally")); });
	Differs(TEXT("Adventures"),
	        [](R& It) { It.Adventures.Add(TEXT("Namesake"), EVaultAdventureStatus::Active); });
	Differs(TEXT("Quantity"), [](R& It) { It.Pack.Owned[0].Quantity = 1; });
	Differs(TEXT("Pickup identities"), [](R& It) { It.Pack.Owned[0].AdditionalInstances.Reset(); });
	Differs(TEXT("Main hand"), [](R& It) { It.Pack.Equipped = TEXT("Blade"); });
	Differs(TEXT("Marks"), [](R& It) { It.Pack.Marks = 9; });
	Differs(TEXT("Health"), [](R& It) { It.Health = 99; });
	Differs(TEXT("Stamina"), [](R& It) { It.Stamina = 99; });
	Differs(TEXT("Recovery delay"), [](R& It) { It.RecoveryDelay = .5f; });
	Differs(TEXT("Exhaustion"), [](R& It) { It.bExhausted = true; });
	Differs(TEXT("Interaction"), [](R& It) { It.bHasInteracted = true; });
	Differs(TEXT("Skills"), [](R& It) { It.Skills = {TEXT("LongGuard")}; });
	Differs(TEXT("Glove colour"), [](R& It) { It.GloveColour = TEXT("Moss"); });

	const R Fighter = R::StandardFighter();
	TestEqual(TEXT("The standard fighter's class"), Fighter.Class, FName(TEXT("Fighter")));
	TestTrue(TEXT("The standard fighter has 100 health and stamina"),
	         Fighter.Health == 100 && Fighter.Attributes.MaxHealth() == 100 && Fighter.Stamina == 100 &&
	             Fighter.Attributes.MaxStamina() == 100 && Fighter.Attributes == FVaultAttributes());
	TestTrue(TEXT("The standard fighter has 10 marks and an empty pack"),
	         Fighter.Pack.Marks == 10 && Fighter.Pack.Owned.IsEmpty());
	TestTrue(TEXT("The standard fighter has achieved nothing yet"),
	         Fighter.Experience.Level() == 1 && Fighter.Experience.XP == 0 &&
	             Fighter.Experience.Pending == 0 && Fighter.Experience.Awards.IsEmpty() &&
	             Fighter.Skills.IsEmpty() && Fighter.Discoveries.IsEmpty() && Fighter.Adventures.IsEmpty());

	auto* World = GEngine->GetCurrentPlayWorld();
	if (!TestNotNull(TEXT("Playable world"), World))
		return false;
	auto Spawn = [World] {
		FActorSpawnParameters Options;
		Options.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		return World->SpawnActor<AVaultCharacter>(FVector(0, 0, -5000), FRotator::ZeroRotator, Options);
	};
	auto* Hero = Spawn();
	TestTrue(TEXT("A new character matches the default record"),
	         Hero->CaptureRecord() == FVaultCharacterRecord());
	const FName Shared(TEXT("Test.Shared"));
	Hero->Discover(Shared);
	Hero->AwardExperience(Shared, 25);
	TestEqual(TEXT("A discovery does not use up an award"), Hero->Experience().XP, 25);
	Hero->AwardExperience(Shared, 25);
	TestEqual(TEXT("An award is given once"), Hero->Experience().XP, 25);
	Hero->AwardExperience(TEXT("Test.Award"), 100);
	TestFalse(TEXT("An award is not a discovery"), Hero->HasDiscovered(TEXT("Test.Award")));

	auto* Pack = Hero->FindComponentByClass<UVaultInventory>();
	for (const TCHAR* Item : {TEXT("IronSword"), TEXT("Shield"), TEXT("LeatherArmour")})
	{
		TestTrue(TEXT("Collect equipment"), Pack->Collect({Item, Item, 1}));
		Pack->Select(1);
		Pack->Confirm();
	}
	TestTrue(TEXT("Buy an ingot"), Pack->BuyUnit(TEXT("IronIngot"), TEXT("Test.Ingot")));
	Pack->ToggleDraw();
	Hero->Hurt(30);
	Hero->TrySpendStamina(Hero->Stamina());
	const FVaultCharacterRecord Saved = Hero->CaptureRecord();
	TestTrue(TEXT("Capture includes the pack and equipment"),
	         Saved.Pack.Owned.Num() == 4 && Saved.Pack.Equipped == TEXT("IronSword") &&
	             Saved.Pack.OffHand == TEXT("Shield") && Saved.Pack.Body == TEXT("LeatherArmour") &&
	             Saved.Pack.bDraw && Saved.Pack.Marks < FVaultPackSnapshot::StartingMarks);
	TestTrue(TEXT("Capture includes health, stamina and progress"),
	         Saved.Health == 70 && Saved.Stamina == 0 && Saved.bExhausted && Saved.RecoveryDelay > 0 &&
	             Saved.Experience.Level() == 2 && Saved.Experience.Pending == 1);

	// Another pawn can take over the same character.
	auto* Heir = Spawn();
	Heir->RestoreRecord(Saved);
	TestTrue(TEXT("The record moves to another pawn"), Heir->CaptureRecord() == Saved);
	TestTrue(TEXT("The new pawn uses it"), Heir->Health() == 70 && Heir->IsExhausted() &&
	                                           Heir->HasDiscovered(Shared) && Heir->LevelNotice().IsEmpty());
	Heir->Hurt(10);
	TestTrue(TEXT("Later changes leave the copy and the first pawn alone"),
	         Saved.Health == 70 && Hero->CaptureRecord() == Saved);

	// A save can name items that have left the game since. The hero still wears the same equipment, so
	// nothing may be left over from before the restore.
	FVaultCharacterRecord Older = Saved;
	for (auto& Stack : Older.Pack.Owned)
		if (Stack.Item != TEXT("Shield") && Stack.Item != TEXT("IronIngot"))
			Stack.Item = TEXT("RetiredItem");
	Older.Pack.Selected = 3;
	Hero->RestoreRecord(Older);
	const FVaultPackSnapshot Kept = Hero->CaptureRecord().Pack;
	TestTrue(TEXT("Retired items leave the pack"),
	         Kept.Owned.Num() == 2 && Kept.Owned[0].Item == TEXT("Shield"));
	TestTrue(TEXT("Retired equipment is no longer worn or drawn"),
	         Kept.Equipped.IsNone() && Kept.Body.IsNone() && !Kept.bDraw && !Pack->HeldModel());
	TestEqual(TEXT("Other equipment stays"), Kept.OffHand, FName(TEXT("Shield")));
	TestEqual(TEXT("The selection follows its item"), Kept.Selected, 1);
	if (Kept.Selected == 1)
		TestEqual(TEXT("The pack page opens on it"), Pack->Page().Pack->Item, FString(TEXT("Iron ingot")));
	Older.Pack.Selected = 0;
	Older.Pack.Owned[1].Item = TEXT("RetiredItem");
	Older.Pack.Owned[3].Item = TEXT("RetiredItem");
	Hero->RestoreRecord(Older);
	TestTrue(TEXT("A pack can be left empty"), Pack->Snapshot().Owned.IsEmpty() &&
	                                               Pack->Snapshot().OffHand.IsNone() &&
	                                               Pack->Page().Body == TEXT("Your pack is empty."));
	Older = Saved;
	Older.Pack.Selected = MAX_int32;
	Hero->RestoreRecord(Older);
	TestEqual(TEXT("A selection past the end moves to the last row"), Pack->Snapshot().Selected, 3);
	Heir->Destroy();
	Hero->Destroy();
	return true;
}
#endif
