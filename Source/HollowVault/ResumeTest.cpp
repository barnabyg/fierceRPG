#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBelfry.h"
#include "VaultDoor.h"
#include "VaultFareCounter.h"
#include "VaultFloodedLock.h"
#include "VaultMetaHuman.h"
#include "VaultPickup.h"
#include "VaultPuzzle.h"
#include "VaultRegistryLift.h"
#include "VaultSavedGame.h"
#include "VaultSmithy.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

// Each scenario quits and starts the game again several times with one save folder. Game.ps1 gives the
// number of launches, and -Visit= says which one this is.
namespace ResumeWalk
{
const FName Flask(TEXT("Barrow.Camp.Flask"));
const FName Journal(TEXT("Barrow.Camp.Journal"));
const FName CampDoor(TEXT("Barrow.Camp.Door"));
const FName Dagger(TEXT("Barrow.Cistern.Dagger"));
const FName Shield(TEXT("Barrow.Watch.RoundShield"));
const FName Works(TEXT("Barrow.FloodedLock.Works"));
const FName Roll(TEXT("Barrow.FerryGrave.Roll"));
const FName Relic(TEXT("Barrow.Treasury.Namesake"));
const FName Hound(TEXT("Barrow.Cistern.Hound"));
const FName Sentinel(TEXT("Barrow.Armoury.Sentinel"));
const FName Warden(TEXT("Barrow.Belfry.Warden"));
const FName Keeper(TEXT("Barrow.Burial.Keeper"));
const FName Halvar(TEXT("Hollowmere.Shop.Counter"));
const FName Bryn(TEXT("Hollowmere.Smithy.Counter"));
const FName SunArch(TEXT("Hollowmere.Square.SunArch"));

// How far the player is through the last ferry.
struct FStory
{
	bool bTally = false, bLesson = false, bRite = false, bRelic = false;
};

class FResume : public VaultSaved::FSavedGame
{
public:
	using FSavedGame::FSavedGame;

protected:
	virtual bool Play(int32 Visit) = 0;

	// Write down what the player has and what the world looks like, straight from the running game. The next
	// launch must show the same. Anything done after this and before quitting must be forgotten.
	void Note() const
	{
		FString Text;
		for (const auto& [Name, Looks] : Witness())
			Text += Name + TEXT("\t") + Looks.ReplaceCharWithEscapedChar() + TEXT("\n");
		Test.TestTrue(TEXT("Note the world"), FFileHelper::SaveStringToFile(Text, *NotePath()));
	}
	void Resumed(FName Place, const FVector& Floor, float Yaw) const
	{
		SavedAt(TEXT("The launch carries on"), Place);
		StandsAt(Floor, Yaw);
		Test.TestFalse(TEXT("Nothing is in the way"), Hero->HasMenu());
		Test.TestTrue(TEXT("The hints stay away"), HUD().MenuPage().Exploration.IsEmpty());
		SameAsNoted();
	}
	void SameAsNoted() const
	{
		TArray<FString> Lines;
		Test.TestTrue(TEXT("Read the note"), FFileHelper::LoadFileToStringArray(Lines, *NotePath()));
		auto Now = Witness();
		for (const FString& Line : Lines)
		{
			FString Name, Looks;
			if (Line.Split(TEXT("\t"), &Name, &Looks))
				Test.TestEqual(*Name, Now.FindRef(Name).ReplaceCharWithEscapedChar(), Looks);
			Now.Remove(Name);
		}
		for (const auto& [Name, Looks] : Now)
			Test.AddError(TEXT("New since the last launch: ") + Name);
	}

	template <typename T> FString Say() const
	{
		TActorIterator<T>(World)->Use(*Hero);
		const FString Words = Body();
		Hero->CloseMenu();
		return Words;
	}
	// The same line from everyone and everything that knows about the last ferry.
	void CheckStory(const FStory& Story) const
	{
		auto Says = [this](const TCHAR* Who, const FString& Words, const TCHAR* Expected) {
			Test.TestTrue(FString::Printf(TEXT("%s should say '%s', not '%s'"), Who, Expected, *Words),
			              Words.Contains(Expected));
		};
		Says(TEXT("Runa"), Say<AVaultRuna>(),
		     Story.bRite    ? TEXT("Thirteen strokes")
		     : Story.bRelic ? TEXT("You found it")
		                    : TEXT("Will you find it and bring it home?"));
		Says(TEXT("Mara"), Say<AVaultMara>(),
		     Story.bRite    ? TEXT("I remember his hand now")
		     : Story.bTally ? TEXT("You counted twelve fares")
		                    : TEXT("I was the ferry clerk"));
		Says(TEXT("Edda"), Say<AVaultEdda>(),
		     Story.bRite     ? TEXT("I heard the last stroke")
		     : Story.bLesson ? TEXT("You know the rite")
		                     : TEXT("Shall I teach you"));
		Says(TEXT("Tor"), Say<AVaultTor>(),
		     Story.bRite ? TEXT("We've made the crossing now") : TEXT("The bell never answered"));
		Says(TEXT("The rope"), TActorIterator<AVaultTollRope>(World)->Offer().Label,
		     Story.bRite ? TEXT("Sound the restored bell rope") : TEXT("The bell rope hangs slack"));
		const FString Bell = TActorIterator<AVaultMourningBell>(World)->Offer().Label;
		Test.TestEqual(TEXT("The bell knows whether it was tolled"),
		               Bell == TEXT("The last crossing has been tolled"), Story.bRite);
		Says(TEXT("The ferry stone"), Inscription(TEXT("Read ferry stone")).Page().Body,
		     Story.bRite ? TEXT("All twelve are named") : TEXT("the stone is blank"));
		Test.TestEqual(TEXT("The relic is in the pack"), Carried(TEXT("Namesake")), Story.bRelic ? 1 : 0);
		if (Story.bRelic)
			Says(TEXT("The relic"), Description(TEXT("Namesake")),
			     Story.bRite ? TEXT("Ivar is the last of them") : TEXT("her mother's hand"));
	}
	void LearnRite() const
	{
		Inscription(TEXT("Read boarding tally")).Use(*Hero);
		Hero->CloseMenu();
		TActorIterator<AVaultEdda>(World)->Use(*Hero);
		Hero->FindComponentByClass<UVaultDialogue>()->Confirm();
		Hero->CloseMenu();
		Take(Roll);
	}
	// Repeats its stage until every stone has turned.
	void SolveMural()
	{
		TArray<AVaultPillar*> Stones;
		for (TActorIterator<AVaultPillar> Stone(World); Stone; ++Stone)
			Stones.Add(*Stone);
		Stones.Sort([](const AVaultPillar& Left, const AVaultPillar& Right) {
			return Left.GetActorLocation().Y < Right.GetActorLocation().Y;
		});
		static const int32 Order[] = {0, 1, 1, 1, 2};
		if (Turns == UE_ARRAY_COUNT(Order))
			return;
		Stones[Order[Turns++]]->Use(*Hero);
		Wait(.5);
		--Stage;
	}

	void Take(FName Id) const
	{
		Get<AVaultPickup>(Id).Use(*Hero);
	}
	bool Offered(FName Id) const
	{
		return Get<AVaultPickup>(Id).Offer().bAvailable;
	}
	bool Strike(FName Enemy) const
	{
		return Get<AActor>(Enemy).template FindComponentByClass<UVaultVitality>()->Hit(1000, 1, *Hero);
	}
	int32 XP() const
	{
		return Hero->Experience().XP;
	}
	UVaultInventory& Pack() const
	{
		return *Hero->FindComponentByClass<UVaultInventory>();
	}
	void Choose(const TCHAR* Item) const
	{
		Pack().Select(-100);
		for (int32 Row = 0; Row < Pack().Stacks().Num(); ++Row)
		{
			if (Pack().Stacks()[Row].Item == Item)
				return;
			Pack().Select(1);
		}
		Test.AddError(FString(TEXT("Not in the pack: ")) + Item);
	}
	FString Description(const TCHAR* Item) const
	{
		Choose(Item);
		return Pack().Page().Body;
	}
	// Equip, wear or drink.
	void Employ(const TCHAR* Item) const
	{
		Choose(Item);
		Pack().Confirm();
	}
	void Buy(FName Counter, int32 Row, int32 Count = 1) const
	{
		auto& Merchant = Get<AVaultFareCounter>(Counter);
		Merchant.Use(*Hero);
		if (Counter == Halvar)
			Merchant.Confirm();
		Merchant.Select(Row);
		for (int32 Unit = 0; Unit < Count; ++Unit)
			Merchant.Confirm();
		Hero->CloseMenu();
	}
	void Sell(const TCHAR* Item) const
	{
		auto& Merchant = Get<AVaultFareCounter>(Halvar);
		Merchant.Use(*Hero);
		Merchant.Select(1);
		Merchant.Confirm();
		const int32 Row = Pack().Stacks().IndexOfByPredicate(
		    [Item](const FVaultStack& Stack) { return Stack.Item == Item; });
		Merchant.Select(Row);
		Merchant.Confirm();
		Hero->CloseMenu();
	}
	void Craft(const TCHAR* Output) const
	{
		for (TActorIterator<AVaultWorkstation> Station(World); Station; ++Station)
		{
			Station->Use(*Hero);
			if (Station->Page().Rows.Contains(Output))
				Station->Confirm();
			Hero->CloseMenu();
		}
	}
	int32 Stock(FName Counter, FName Item) const
	{
		return Get<AVaultFareCounter>(Counter).Snapshot().Quantities.FindRef(Item);
	}
	void Holds(const TCHAR* Item, int32 Count) const
	{
		Test.TestEqual(FString(TEXT("Carried: ")) + Item, Carried(Item), Count);
	}
	void InStock(FName Counter, const TCHAR* Item, int32 Count) const
	{
		Test.TestEqual(FString(TEXT("In stock: ")) + Item, Stock(Counter, Item), Count);
	}
	void HasMarks(int32 Count) const
	{
		Test.TestEqual(TEXT("Marks"), Pack().Balance(), Count);
	}
	void LookAt(const FVector& Point) const
	{
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		Player->SetControlRotation((Point - Eye).Rotation());
	}
	// Stand at the well and look at its rim.
	void FaceWell()
	{
		LookAt({-2650, 180, 369});
		Wait(.1);
	}

	const FVector Passage{10030, 0, 100};
	const FVector ArchFloor{-1350, 0, 300}, SquareFloor{-1570, 0, 300}, WellFloor{-2650, 0, 300};
	const FVector CisternFloor{3100, 0, 0}, BelfryFloor{4650, -1750, 0}, KeeperFloor{7500, 0, 0};
	int32 Turns = 0;

private:
	bool Step() override
	{
		int32 Visit = 0;
		if (FParse::Value(FCommandLine::Get(), TEXT("-Visit="), Visit))
			return Play(Visit);
		Test.AddError(TEXT("Run this through Game.ps1, which sets -Visit="));
		return true;
	}
	FString NotePath() const
	{
		return FPaths::GetPath(Store.CurrentPath({})) / TEXT("Note.txt");
	}
	AVaultInscription& Inscription(const TCHAR* Label) const
	{
		for (TActorIterator<AVaultInscription> Words(World); Words; ++Words)
			if (Words->Offer().Label == Label)
				return **Words;
		UE_LOG(LogTemp, Fatal, TEXT("Missing %s"), Label);
		return **TActorIterator<AVaultInscription>(World);
	}
	TMap<FString, FString> Witness() const
	{
		auto Looks = VaultSaved::Describe(*World);
		auto Listed = [](const TSet<FName>& Names) {
			TArray<FString> Words;
			for (const FName Name : Names)
				Words.Add(Name.ToString());
			Words.Sort();
			return FString::Join(Words, TEXT(", "));
		};
		for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
			if (const auto* Life = Actor->FindComponentByClass<UVaultVitality>())
				Looks.Add(UVaultStableId::Of(**Actor).ToString() + TEXT(" health"),
				          FString::FromInt(Life->Health));
		for (const FName Counter : {Halvar, Bryn})
		{
			auto Goods = Get<AVaultFareCounter>(Counter).Snapshot().Quantities;
			Goods.KeySort(FNameLexicalLess());
			FString Text;
			for (const auto& [Item, Count] : Goods)
				Text += FString::Printf(TEXT("%s x%d, "), *Item.ToString(), Count);
			Looks.Add(Counter.ToString() + TEXT(" stock"), Text);
		}
		const FVaultCharacterRecord Record = Hero->CaptureRecord();
		FString Rows;
		for (int32 Row = 0; Row < Record.Pack.Owned.Num(); ++Row)
			Rows += Pack().RowLabel(Row) + TEXT(", ");
		Looks.Add(TEXT("Pack"), Rows);
		Looks.Add(TEXT("Equipment"),
		          FString::Printf(TEXT("%s, %s, %s, drawn %d"), *Record.Pack.Equipped.ToString(),
		                          *Record.Pack.OffHand.ToString(), *Record.Pack.Body.ToString(),
		                          Record.Pack.bDraw));
		Looks.Add(TEXT("Marks"), FString::FromInt(Record.Pack.Marks));
		Looks.Add(TEXT("Experience"),
		          FString::Printf(TEXT("%d XP, %d to spend, %d health, %d stamina, %s"), Record.Experience.XP,
		                          Record.Experience.Pending, Record.Experience.MaxHealth,
		                          Record.Experience.MaxStamina, *Listed(Record.Experience.Awards)));
		Looks.Add(TEXT("Condition"),
		          FString::Printf(TEXT("%d health, %.0f stamina"), Record.Health, Record.Stamina));
		Looks.Add(TEXT("Discoveries"), Listed(Record.Discoveries));
		return Looks;
	}
};

// Saves in Hollowmere, and every way to turn a quit into free goods.
class FTradeAndQuit final : public FResume
{
	using FResume::FResume;

	bool Play(int32 Visit) override
	{
		switch (Visit * 10 + Stage++)
		{
		case 10:
			SavedAt(TEXT("A new character"), TEXT("Hollowmere.Arrival"));
			Note();
			Learn();
			Buy(Bryn, 0);
			Holds(TEXT("IronIngot"), 1);
			return true;
		case 20:
			// The purchase came after the save.
			Resumed(TEXT("Hollowmere.Arrival"), {-4000, 0, 300}, 0);
			HasMarks(10);
			Holds(TEXT("IronIngot"), 0);
			InStock(Bryn, TEXT("IronIngot"), 5);
			Learn();
			Buy(Bryn, 0);
			Craft(TEXT("Iron sword"));
			Holds(TEXT("IronSword"), 1);
			Buy(Bryn, 1, 2);
			HasMarks(2);
			Get<AVaultDoor>(SunArch).Use(*Hero);
			Wait(4);
			break;
		case 21:
			GoTo(BeyondArch);
			break;
		case 22:
			SavedAt(TEXT("Leaving Hollowmere"), TEXT("Hollowmere.SunArch"));
			Note();
			Take(Flask);
			return true;
		case 30:
			Resumed(TEXT("Hollowmere.SunArch"), ArchFloor, 0);
			HasMarks(2);
			Holds(TEXT("Leather"), 2);
			Holds(TEXT("IronSword"), 1);
			Holds(TEXT("Potion"), 0);
			InStock(Bryn, TEXT("IronIngot"), 4);
			InStock(Bryn, TEXT("Leather"), 2);
			Test.TestTrue(TEXT("The tonic is back on the table"), Offered(Flask));
			Take(Flask);
			GoTo(Square);
			break;
		case 31:
			SavedAt(TEXT("Entering Hollowmere"), TEXT("Hollowmere.Square"));
			Note();
			Sell(TEXT("Potion"));
			HasMarks(6);
			Holds(TEXT("Potion"), 0);
			return true;
		case 40:
			// Neither the marks nor the shelf keep the sale.
			Resumed(TEXT("Hollowmere.Square"), SquareFloor, 180);
			HasMarks(2);
			Holds(TEXT("Potion"), 1);
			InStock(Halvar, TEXT("Potion"), 1);
			Test.TestFalse(TEXT("The tonic stays off the table"), Offered(Flask));
			Sell(TEXT("Potion"));
			Craft(TEXT("Leather armour"));
			Employ(TEXT("LeatherArmour"));
			GoTo(BeyondArch);
			break;
		case 41:
			SavedAt(TEXT("Leaving with the trade done"), TEXT("Hollowmere.SunArch"));
			Note();
			return true;
		case 50:
			Resumed(TEXT("Hollowmere.SunArch"), ArchFloor, 0);
			HasMarks(6);
			Holds(TEXT("Potion"), 0);
			Holds(TEXT("Leather"), 0);
			Holds(TEXT("LeatherArmour"), 1);
			InStock(Halvar, TEXT("Potion"), 2);
			InStock(Bryn, TEXT("Leather"), 2);
			Test.TestEqual(TEXT("The armour is worn"), Pack().WornProtection(), 2);
			Test.TestFalse(TEXT("The sold tonic is not back on the table"), Offered(Flask));
			Take(Flask);
			Holds(TEXT("Potion"), 0);
			// The counter goes on numbering what it sells, so new goods join the old.
			Buy(Bryn, 1, 2);
			Holds(TEXT("Leather"), 2);
			HasMarks(0);
			InStock(Bryn, TEXT("Leather"), 0);
			return true;
		default:
			Test.AddError(TEXT("Unexpected launch"));
			return true;
		}
		return false;
	}
	void Learn() const
	{
		TActorIterator<AVaultBryn>(World)->Use(*Hero);
		Hero->FindComponentByClass<UVaultDialogue>()->Confirm();
		Hero->CloseMenu();
	}
};

// The ferry before the relic, with a launch at every save on the way and one after the ending.
class FFerryFirst final : public FResume
{
	using FResume::FResume;

	bool Play(int32 Visit) override
	{
		const FStory Before{true, true, false, false}, After{true, true, true, false};
		const FStory Home{true, true, true, true};
		switch (Visit * 10 + Stage++)
		{
		case 10:
			SolveMural();
			break;
		case 11:
			Test.TestEqual(TEXT("The mural teaches"), XP(), 100);
			for (const FName Item : {Dagger, Shield, Flask})
				Take(Item);
			Employ(TEXT("Dagger"));
			Employ(TEXT("Shield"));
			Get<AVaultDoor>(CampDoor).Use(*Hero);
			Get<AVaultFloodedLock>(Works).Work(false);
			Get<AVaultRegistryLift>(TEXT("Barrow.Registry.Lift")).Restore({360, true, true});
			Test.TestTrue(TEXT("The hound falls"), Strike(Hound));
			Hero->Hurt(25);
			Wait(6);
			break;
		case 12:
			GoTo(CisternFloor + FVector(0, 0, 90));
			break;
		case 13:
			SavedAt(TEXT("Cistern"), TEXT("Barrow.Cistern"));
			Note();
			Test.TestTrue(TEXT("The sentinel falls"), Strike(Sentinel));
			Test.TestEqual(TEXT("The sentinel is worth something"), XP(), 190);
			Take(Journal);
			return true;
		case 20:
			Resumed(TEXT("Barrow.Cistern"), CisternFloor, 0);
			Test.TestEqual(TEXT("XP at the save"), XP(), 150);
			Test.TestEqual(TEXT("One increase to choose"), Hero->Experience().Pending, 1);
			Test.TestEqual(TEXT("Wounds are kept"), Hero->Health(), 75);
			Test.TestFalse(TEXT("The hound stays down"), Strike(Hound));
			Test.TestEqual(TEXT("It gives no more XP"), XP(), 150);
			Test.TestTrue(TEXT("The sentinel stands again"), Strike(Sentinel));
			Test.TestEqual(TEXT("Its XP counts once"), XP(), 190);
			for (const FName Item : {Dagger, Shield, Flask})
			{
				Test.TestFalse(TEXT("Taken items stay taken"), Offered(Item));
				Take(Item);
			}
			Holds(TEXT("Dagger"), 1);
			Holds(TEXT("Shield"), 1);
			Holds(TEXT("Potion"), 1);
			CheckStory({});
			Tap(EKeys::Tab);
			Wait(.1);
			break;
		case 21:
			Tap(EKeys::One);
			Tap(EKeys::Tab);
			Wait(4);
			break;
		case 22:
			Test.TestEqual(TEXT("The increase is spent"), Hero->Experience().MaxHealth, 110);
			GoTo(BelfryFloor + FVector(0, 0, 90));
			break;
		case 23:
			SavedAt(TEXT("Belfry"), TEXT("Barrow.Belfry"));
			Note();
			return true;
		case 30:
			Resumed(TEXT("Barrow.Belfry"), BelfryFloor, 0);
			Test.TestEqual(TEXT("The increase stays spent"), Hero->Experience().Pending, 0);
			Test.TestEqual(TEXT("And its benefit stays"), Hero->Health(), 110);
			CheckStory({});
			LearnRite();
			Wait(.1);
			break;
		case 31:
			SavedAt(TEXT("Belfry with the leads"), TEXT("Barrow.Belfry.WithLeads"));
			Note();
			Toll();
			CheckStory(After);
			return true;
		case 40:
			// The rite came after the save.
			Resumed(TEXT("Barrow.Belfry.WithLeads"), BelfryFloor, 0);
			CheckStory(Before);
			Toll();
			Wait(13);
			break;
		case 41:
			GoTo(KeeperFloor + FVector(0, 0, 90));
			break;
		case 42:
			SavedAt(TEXT("Keeper after the rite"), TEXT("Barrow.Keeper.AfterRite"));
			Note();
			return true;
		case 50:
			Resumed(TEXT("Barrow.Keeper.AfterRite"), KeeperFloor, 0);
			CheckStory(After);
			Test.TestFalse(TEXT("The Warden stays down"), Strike(Warden));
			Test.TestTrue(TEXT("The keeper falls"), Strike(Keeper));
			Take(Relic);
			Wait(6);
			break;
		case 51:
			GoTo(Passage);
			break;
		case 52:
			SavedAt(TEXT("Home"), TEXT("Hollowmere.Square"));
			Note();
			return true;
		case 60:
			Resumed(TEXT("Hollowmere.Square"), SquareFloor, 180);
			CheckStory(Home);
			Test.TestTrue(TEXT("Halvar sees the relic"), Say<AVaultHalvar>().Contains(TEXT("Namesake")));
			Test.TestTrue(TEXT("So does Bryn"), Say<AVaultBryn>().Contains(TEXT("Namesake")));
			GoTo(WellFloor + FVector(0, 0, 90));
			break;
		case 61:
			FaceWell();
			break;
		case 62:
			Test.TestEqual(TEXT("The well asks for the relic"), HUD().InteractionPrompt(),
			               FString(TEXT("[E] Return the Namesake")));
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 63:
			Test.TestEqual(TEXT("The ending shows"), HUD().MenuPage().Title,
			               FString(TEXT("Adventure complete")));
			Test.TestTrue(TEXT("Runa finds her brother"), Body().Contains(TEXT("Ivar")));
			SavedAt(TEXT("The ending"), TEXT("Hollowmere.Well"));
			Note();
			return true;
		case 70:
			Resumed(TEXT("Hollowmere.Well"), WellFloor, 90);
			CheckStory(Home);
			Test.TestEqual(TEXT("Still one character"), Files(TEXT("*.save")).Num(), 1);
			Test.TestFalse(TEXT("The relic is not back on its seat"), Offered(Relic));
			for (const auto& Stack : Pack().Stacks())
				Test.TestEqual(FString(TEXT("One of each: ")) + Stack.Item.ToString(), Carried(Stack.Item),
				               1);
			FaceWell();
			break;
		case 71:
			Test.TestEqual(TEXT("The well still knows the relic"), HUD().InteractionPrompt(),
			               FString(TEXT("[E] Return the Namesake")));
			SendVaultKey(Player, EKeys::S, true);
			Wait(1);
			break;
		case 72:
			SendVaultKey(Player, EKeys::S, false);
			Test.TestTrue(TEXT("The player can walk on"), Hero->GetActorLocation().Y < -100);
			GoTo(BeyondArch);
			break;
		case 73:
			SavedAt(TEXT("The game goes on saving"), TEXT("Hollowmere.SunArch"));
			return true;
		default:
			Test.AddError(TEXT("Unexpected launch"));
			return true;
		}
		return false;
	}
	void Toll() const
	{
		Test.TestTrue(TEXT("The Warden falls"), Strike(Warden));
		TActorIterator<AVaultMourningBell>(World)->Use(*Hero);
	}
};

// The relic before the ferry, with a trip home between them.
class FRelicFirst final : public FResume
{
	using FResume::FResume;

	bool Play(int32 Visit) override
	{
		const FStory Before{true, true, false, true}, After{true, true, true, true};
		switch (Visit * 10 + Stage++)
		{
		case 10:
			GoTo(KeeperFloor + FVector(0, 0, 90));
			break;
		case 11:
			SavedAt(TEXT("Keeper"), TEXT("Barrow.Keeper"));
			Note();
			return true;
		case 20:
			Resumed(TEXT("Barrow.Keeper"), KeeperFloor, 0);
			CheckStory({});
			Test.TestTrue(TEXT("The keeper falls"), Strike(Keeper));
			Test.TestEqual(TEXT("The keeper's XP"), XP(), 100);
			Take(Relic);
			Wait(6);
			break;
		case 21:
			GoTo(Passage);
			break;
		case 22:
			SavedAt(TEXT("Home"), TEXT("Hollowmere.Square"));
			Note();
			return true;
		case 30:
			Resumed(TEXT("Hollowmere.Square"), SquareFloor, 180);
			CheckStory({false, false, false, true});
			Test.TestFalse(TEXT("The keeper stays down"), Strike(Keeper));
			Test.TestEqual(TEXT("It gives no more XP"), XP(), 100);
			LearnRite();
			GoTo(WellFloor + FVector(0, 0, 90));
			break;
		case 31:
			FaceWell();
			break;
		case 32:
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 33:
			Test.TestTrue(TEXT("The well asks about the missing names"),
			              Body().Contains(TEXT("twelve names from the last ferry are still missing")));
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 34:
			Test.TestFalse(TEXT("Not yet"), Hero->HasMenu());
			GoTo(KeeperFloor + FVector(0, 0, 90));
			break;
		case 35:
			SavedAt(TEXT("Keeper with the relic"), TEXT("Barrow.Keeper"));
			GoTo(BelfryFloor + FVector(0, 0, 90));
			break;
		case 36:
			SavedAt(TEXT("Belfry on the way back"), TEXT("Barrow.Belfry.Return"));
			Note();
			return true;
		case 40:
			Resumed(TEXT("Barrow.Belfry.Return"), BelfryFloor, 0);
			CheckStory(Before);
			Test.TestTrue(TEXT("The Warden falls"), Strike(Warden));
			Hero->Hurt(1000);
			Wait(.1);
			break;
		case 41:
			// Retry works from a save that an earlier launch made.
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 42:
			StandsAt(BelfryFloor, 0);
			SameAsNoted();
			Test.TestTrue(TEXT("The Warden falls again"), Strike(Warden));
			TActorIterator<AVaultMourningBell>(World)->Use(*Hero);
			Wait(13);
			break;
		case 43:
			GoTo(KeeperFloor + FVector(0, 0, 90));
			break;
		case 44:
			SavedAt(TEXT("Keeper after the rite"), TEXT("Barrow.Keeper.AfterRite"));
			Note();
			return true;
		case 50:
			Resumed(TEXT("Barrow.Keeper.AfterRite"), KeeperFloor, 0);
			CheckStory(After);
			GoTo(Passage);
			break;
		case 51:
			GoTo(WellFloor + FVector(0, 0, 90));
			break;
		case 52:
			FaceWell();
			break;
		case 53:
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 54:
			// No question this time.
			Test.TestEqual(TEXT("The ending shows"), HUD().MenuPage().Title,
			               FString(TEXT("Adventure complete")));
			Test.TestTrue(TEXT("Runa finds her brother"), Body().Contains(TEXT("Ivar")));
			SavedAt(TEXT("The ending"), TEXT("Hollowmere.Well"));
			return true;
		default:
			Test.AddError(TEXT("Unexpected launch"));
			return true;
		}
		return false;
	}
};

// Files that are damaged, missing or from a later version when the game starts.
class FBadFiles final : public FResume
{
	using FResume::FResume;

	bool Play(int32 Visit) override
	{
		switch (Visit * 10 + Stage++)
		{
		case 10:
			Take(Flask);
			GoTo(BeyondArch);
			break;
		case 11:
			SavedAt(TEXT("First save"), TEXT("Hollowmere.SunArch"));
			Note();
			Take(Journal);
			GoTo(CisternFloor + FVector(0, 0, 90));
			break;
		case 12:
			SavedAt(TEXT("Second save"), TEXT("Barrow.Cistern"));
			Spoil(Store.CurrentPath(Store.Latest()));
			return true;
		case 20:
			// The save before the damaged one.
			Shows(TEXT("An earlier save was used"),
			      TEXT("Your latest save was damaged, so you will carry on from the one before it."));
			Test.TestTrue(TEXT("The page names the place"), Body().Contains(TEXT("at the sun arch")));
			Test.TestEqual(TEXT("The earlier save is loaded"), LastPlace(),
			               FName(TEXT("Hollowmere.SunArch")));
			SameAsNoted();
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 21:
			Test.TestFalse(TEXT("The player carries on"), Hero->HasMenu());
			StandsAt(ArchFloor, 0);
			GoTo(CisternFloor + FVector(0, 0, 90));
			break;
		case 22:
			SavedAt(TEXT("The game goes on saving"), TEXT("Barrow.Cistern"));
			Test.TestEqual(TEXT("The good save is still the backup"), Backup(Store.Latest()).ReturnPointId,
			               FName(TEXT("Hollowmere.SunArch")));
			Spoil(Store.CurrentPath(Store.Latest()));
			Spoil(Store.BackupPath(Store.Latest()));
			return true;
		case 30:
			Refused(TEXT("The save for your last character is damaged."));
			break;
		case 31:
			StartedAgain(2);
			MakeLater(Store.CurrentPath(Store.Latest()));
			return true;
		case 40:
			Refused(TEXT("A later version of the game saved your last character. Use that version to play "
			             "them again."));
			break;
		case 41:
			StartedAgain(3);
			Note();
			GoTo(BeyondArch);
			break;
		case 42:
			SavedAt(TEXT("The new character plays on"), TEXT("Hollowmere.SunArch"));
			Test.TestTrue(TEXT("Lose the latest save"),
			              IFileManager::Get().Delete(*Store.CurrentPath(Store.Latest())));
			return true;
		case 50:
			Shows(TEXT("An earlier save was used"), TEXT("at the edge of Hollowmere"));
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 51:
			StandsAt({-4000, 0, 300}, 0);
			SameAsNoted();
			for (const TCHAR* Kind : {TEXT("*.save"), TEXT("*.backup")})
				for (const FString& Name : Files(Kind))
					Test.TestTrue(
					    TEXT("Lose every file"),
					    IFileManager::Get().Delete(*(FPaths::GetPath(Store.CurrentPath({})) / Name)));
			return true;
		case 60:
			// Nothing is left, so this is an ordinary first launch.
			StartedAgain(1);
			return true;
		default:
			Test.AddError(TEXT("Unexpected launch"));
			return true;
		}
		return false;
	}
	void Shows(const TCHAR* Title, const TCHAR* Words) const
	{
		Test.TestEqual(TEXT("The page's title"), HUD().MenuPage().Title, FString(Title));
		Test.TestTrue(FString::Printf(TEXT("The page should say '%s', not '%s'"), Words, *Body()),
		              Body().Contains(Words));
	}
	void Refused(const TCHAR* Reason)
	{
		Shows(TEXT("Your save cannot be opened"), Reason);
		Shows(TEXT("Your save cannot be opened"), TEXT("You can start a new character."));
		Test.TestTrue(TEXT("Nothing is saved before the player decides"), LastPlace().IsNone());
		Old = Store.Latest();
		OldBytes = Bytes(Store.CurrentPath(Old));
		Tap(EKeys::Enter);
		Wait(.1);
	}
	void StartedAgain(int32 Characters) const
	{
		Test.TestFalse(TEXT("Nothing is in the way"), Hero->HasMenu());
		SavedAt(TEXT("A new character"), TEXT("Hollowmere.Arrival"));
		StandsAt({-4000, 0, 300}, 0);
		Test.TestEqual(TEXT("They have nothing"), Pack().Stacks().Num(), 0);
		Test.TestEqual(TEXT("Characters"), Files(TEXT("*.save")).Num(), Characters);
		if (Old.IsValid())
			Test.TestTrue(TEXT("The old file is untouched"), Bytes(Store.CurrentPath(Old)) == OldBytes);
	}

	FGuid Old;
	TArray<uint8> OldBytes;
};
} // namespace ResumeWalk

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FResumeTradeTest, "HollowVault.ResumeTrade",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FResumeTradeTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(ResumeWalk::FTradeAndQuit(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FResumeFerryTest, "HollowVault.ResumeFerry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FResumeFerryTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(ResumeWalk::FFerryFirst(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FResumeRelicTest, "HollowVault.ResumeRelic",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FResumeRelicTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(ResumeWalk::FRelicFirst(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FResumeFilesTest, "HollowVault.ResumeFiles",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FResumeFilesTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(ResumeWalk::FBadFiles(*this));
	return true;
}
#endif
