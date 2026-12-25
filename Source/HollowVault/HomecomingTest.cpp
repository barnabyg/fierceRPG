#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBelfry.h"
#include "VaultDoor.h"
#include "VaultNamesake.h"
#include "VaultPickup.h"
#include "VaultSavedGame.h"
#include "VaultSmithy.h"

namespace
{
// Returns the Namesake with the crossing unfinished, plays on in the village and the barrow, then does the
// same with a save from before the game could go on. ResumeFerry and ResumeRelic cover the restored ending.
class FHomecoming final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		switch (Stage++)
		{
		case 0:
			Test.TestFalse(TEXT("The rim is bare in a new character's world"), RelicOnRim());
			// The sword from the lesson is long sold.
			for (const FName Learned : {VaultSmithy::Lesson, VaultSmithy::BoughtIngot, VaultSmithy::Complete,
			                            VaultBelfry::Tally, VaultBelfry::Lesson})
				Hero->Discover(Learned);
			Test.TestFalse(TEXT("The arch asks for the sword"), Get<AVaultDoor>(Arch).Offer().bAvailable);
			Get<AVaultPickup>(TEXT("Barrow.FerryGrave.Roll")).Use(*Hero);
			for (const FName Foe : Fallen)
				Test.TestTrue(TEXT("A foe falls"), Strike(Foe));
			Test.TestFalse(TEXT("The gate asks for the relic"), Get<AVaultDoor>(Gate).Offer().bAvailable);
			Test.TestEqual(TEXT("XP before the return"), Hero->Experience().XP, XP);
			Get<AVaultPickup>(Relic).Use(*Hero);
			Get<AVaultDoor>(Gate).Use(*Hero);
			Wait(3);
			break;
		case 1:
			Reach(TEXT("Barrow.Keeper"));
			break;
		case 2:
			GoTo(Passage);
			break;
		case 3:
			SavedAt(TEXT("Home with the relic"), TEXT("Hollowmere.Square"));
			Carrying = Hero->LastSnapshot();
			ToWell();
			break;
		case 4:
			FaceWell();
			break;
		case 5:
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 6:
			Test.TestEqual(
			    TEXT("The well asks first"), Body(),
			    FString(
			        TEXT("The twelve names from the last ferry are still missing from the Namesake. If you "
			             "return it now, they can never be restored. You can carry on playing afterwards.")));
			Test.TestEqual(TEXT("Not yet comes first"), HUD().MenuPage().Selected, 0);
			Tap(EKeys::Down);
			Tap(EKeys::Enter);
			// Read for longer than a notice lasts.
			Wait(4);
			break;
		case 7:
			Test.TestEqual(TEXT("The ending keeps its words"), Body(),
			               FString(TEXT("You set the Namesake down on the rim of Hollowmere's well. For the "
			                            "first time since the vault was sealed, the families in the valley "
			                            "can come and read the names of the people they lost.")));
			SavedAt(TEXT("The ending"), TEXT("Hollowmere.Well"));
			Returned(XP + 50);
			Ended = Hero->LastSnapshot();
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 8:
			Test.TestFalse(TEXT("Control returns"), Hero->HasMenu());
			StandsAt(WellFloor, 90);
			Test.TestEqual(TEXT("The level is announced once the page has closed"), HUD().LevelNotice(),
			               FString(TEXT("Level 3 reached")));
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 9:
			Test.TestFalse(TEXT("The well has nothing more to ask"), Hero->HasMenu());
			Returned(XP + 50);
			Reload();
			break;
		case 10:
			Test.TestTrue(TEXT("A reload is wholly after the ending"), Hero->LastSnapshot() == Ended);
			StandsAt(WellFloor, 90);
			Returned(XP + 50);
			Test.TestEqual(TEXT("The arch opens without the sword"), Get<AVaultDoor>(Arch).Offer().Label,
			               FString(TEXT("Open sun arch")));
			Test.TestTrue(TEXT("At once"), Get<AVaultDoor>(Arch).Offer().bAvailable);
			Reach(TEXT("Barrow.Belfry"));
			break;
		case 11:
			SavedAt(TEXT("No checkpoint waits for the rite"), TEXT("Barrow.Belfry"));
			CrossingIsOver();
			for (const FName Foe : Fallen)
				Test.TestFalse(TEXT("The fallen stay down"), Strike(Foe));
			Test.TestFalse(TEXT("The relic is not back on its seat"),
			               Get<AVaultPickup>(Relic).Offer().bAvailable);
			Hero->Hurt(1000);
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 12:
			Returned(XP + 50);
			CrossingIsOver();
			Test.TestEqual(TEXT("The double gate is still open"), Get<AVaultDoor>(Gate).Offer().Label,
			               FString(TEXT("Close door")));
			Get<AVaultDoor>(Gate).Restore({});
			Test.TestEqual(TEXT("Closed, it opens without the relic"), Get<AVaultDoor>(Gate).Offer().Label,
			               FString(TEXT("Open gate to Hollowmere")));
			GoTo(Passage);
			break;
		case 13:
			SavedAt(TEXT("The passage still leads home"), TEXT("Hollowmere.Square"));
			// Back to a save from before the ending.
			Hero->RestoreSnapshot(Carrying);
			Test.TestFalse(TEXT("The rim is bare again"), RelicOnRim());
			Test.TestTrue(TEXT("The bell can answer again"), VaultBelfry::IsCrossingUnfinished(*Hero));
			WriteOldSave();
			Reload();
			break;
		case 14:
			Test.TestEqual(TEXT("The old save holds the relic"), Carried(TEXT("Namesake")), 1);
			Test.TestFalse(TEXT("Its rim is bare"), RelicOnRim());
			Test.TestEqual(TEXT("Its XP"), Hero->Experience().XP, OldXP);
			ToWell();
			break;
		case 15:
			FaceWell();
			break;
		case 16:
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 17:
			Tap(EKeys::Down);
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 18:
			Test.TestEqual(TEXT("The old save reaches the ending"), HUD().MenuPage().Title,
			               FString(TEXT("Adventure complete")));
			Tap(EKeys::Escape);
			Wait(.1);
			break;
		case 19:
			Test.TestFalse(TEXT("Esc returns control too"), Hero->HasMenu());
			Returned(OldXP + 50);
			// This character never had the roll.
			GoTo({4400, -1750, 90});
			break;
		case 20:
			Test.TestEqual(TEXT("The Belfry door asks for no leads"),
			               Get<AVaultDoor>(TEXT("Barrow.Belfry.Door")).Offer().Label,
			               FString(TEXT("Enter the Mourning Belfry")));
			CrossingIsOver();
			Reload();
			break;
		case 21:
			Returned(OldXP + 50);
			return true;
		}
		return false;
	}
	void ToWell()
	{
		GoTo(WellFloor + FVector(0, 0, 90));
	}
	void FaceWell()
	{
		LookAt({-2650, 180, 369});
		Wait(.1);
	}
	bool Strike(FName Foe) const
	{
		return Get(Foe).FindComponentByClass<UVaultVitality>()->Hit(1000, 1, *Hero);
	}
	bool RelicOnRim() const
	{
		TArray<const UStaticMeshComponent*> Parts;
		TActorIterator<AVaultWell>(World)->GetComponents(Parts);
		return Parts.ContainsByPredicate([](const UStaticMeshComponent* Part) {
			return Part->GetStaticMesh() && Part->GetStaticMesh()->GetName() == TEXT("Namesake") &&
			       Part->IsVisible();
		});
	}
	void Returned(int32 Expected) const
	{
		const auto Character = Hero->CaptureRecord();
		Test.TestTrue(TEXT("The adventure is complete"),
		              Character.StatusOf(VaultNamesake::Adventure()) == EVaultAdventureStatus::Complete);
		Test.TestEqual(TEXT("The relic has left the pack"), Carried(TEXT("Namesake")), 0);
		Test.TestTrue(TEXT("It rests on the rim"), RelicOnRim());
		Test.TestEqual(TEXT("The reward counts once"), Character.Experience.XP, Expected);
		const FVaultOffer Well = TActorIterator<AVaultWell>(World)->Offer();
		Test.TestTrue(TEXT("The well only shows it"),
		              Well.Label == TEXT("The Namesake rests on the rim") && !Well.bAvailable);
	}
	void CrossingIsOver() const
	{
		Test.TestFalse(TEXT("Nothing is unfinished"), VaultBelfry::IsCrossingUnfinished(*Hero));
		auto& Bell = **TActorIterator<AVaultMourningBell>(World);
		Test.TestEqual(TEXT("The bell says why"), Bell.Offer().Label,
		               FString(TEXT("The Namesake rests at the well, too far to take the names")));
		Bell.Use(*Hero);
		Test.TestFalse(TEXT("It cannot be tolled"), Hero->HasDiscovered(VaultBelfry::Rite));
	}
	// A version 3 file whose armour is the relic, as if its player had stopped at the old ending.
	void WriteOldSave() const
	{
		FString Samples;
		FParse::Value(FCommandLine::Get(), TEXT("-SaveSamples="), Samples, false);
		TArray<uint8> File = Bytes(Samples / TEXT("Version3.save"));
		const FAnsiStringView Armour("\x0d\0\0\0LeatherArmour", 17), Name("\x08\0\0\0Namesake", 12);
		for (int32 At = 16; At + Armour.Len() <= File.Num(); ++At)
			if (FMemory::Memcmp(&File[At], Armour.GetData(), Armour.Len()) == 0)
			{
				File.RemoveAt(At, Armour.Len());
				File.Insert(reinterpret_cast<const uint8*>(Name.GetData()), Name.Len(), At);
				VaultSaved::Reseal(File);
				Test.TestTrue(TEXT("Write the old save"),
				              FFileHelper::SaveArrayToFile(File, *Store.CurrentPath(LastId())));
				return;
			}
		Test.AddError(TEXT("The sample has no armour"));
	}

	const FName Relic{TEXT("Barrow.Treasury.Namesake")}, Gate{TEXT("Barrow.Treasury.HomeGate")},
	    Arch{TEXT("Hollowmere.Square.SunArch")};
	const FName Fallen[3] = {TEXT("Barrow.Cistern.Hound"), TEXT("Barrow.Burial.Keeper"),
	                         TEXT("Barrow.Belfry.Warden")};
	const FVector Passage{10030, 0, 100}, WellFloor{-2650, 0, 300};
	// The hound, the keeper and the Warden. The sample had 150.
	const int32 XP = 175, OldXP = 150;
	FVaultSnapshot Carrying, Ended;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHomecomingTest, "HollowVault.Homecoming",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHomecomingTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FHomecoming(*this));
	return true;
}
#endif
