#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "VaultMineAdventure.h"
#include "VaultHakon.h"
#include "VaultMine.h"
#include "VaultMineStory.h"
#include "VaultMineThings.h"
#include "VaultSavedGame.h"
#include "VaultWestRoad.h"
#include "GameFramework/CharacterMovementComponent.h"

// Shared by the scenarios that walk the mine. They use the keys that a player has.
namespace MineWalk
{
struct FArms
{
	const TCHAR* Weapon;
	bool bShield;
	FString Label() const
	{
		return FString(Weapon) + (bShield ? TEXT(" and shield") : TEXT(""));
	}
};

// Works through a list of steps in order. Each says when it is done.
class FWalker : public VaultSaved::FSavedGame
{
public:
	using FSavedGame::FSavedGame;

protected:
	// Fill the plan. Called once, with the world ready.
	virtual void Prepare() = 0;

	bool Step() override
	{
		if (!Stage)
		{
			Stage = 1;
			Prepare();
		}
		if (Next >= Plan.Num())
			return true;
		if (Plan[Next]())
		{
			++Next;
			Begun = false;
		}
		return false;
	}
	// The same ready character and untouched mine for every command of a scenario.
	void Ready()
	{
		static TOptional<FVaultSnapshot> Fresh;
		Do([this] {
			if (Fresh)
			{
				Hero->RestoreSnapshot(*Fresh);
				GoTo({-1950, 220, 392});
				return;
			}
			VaultMine::Start(*Hero, World->GetAuthGameMode<AVaultGameMode>()->Autosave, true);
			Fresh = Hero->LastSnapshot();
		});
		Pause(.2);
	}
	// Walk to a point unless the answer is yes when its turn comes.
	void GoUnless(FVector2D Point, TFunction<bool()> Skip)
	{
		Go(Point.X, Point.Y);
		const auto Walk = Plan.Pop();
		Plan.Add([this, Walk, Skip] { return (!Begun && Skip()) || Walk(); });
	}
	void Do(TFunction<void()> Action)
	{
		Plan.Add([Action] {
			Action();
			return true;
		});
	}
	void Pause(double Time)
	{
		Plan.Add([this, Time] {
			Wait(Time);
			return true;
		});
	}
	void Until(FString What, TFunction<bool()> Ready, double Limit = 12)
	{
		Plan.Add([this, What, Ready, Limit] {
			if (!Begun)
			{
				Begun = true;
				Since = World->GetTimeSeconds();
			}
			if (Ready())
				return true;
			if (World->GetTimeSeconds() - Since > Limit)
				Test.AddError(FString::Printf(TEXT("Waited too long for %s at %s"), *What, *Where()));
			return false;
		});
	}
	// Hold this and wear nothing.
	void Arm(const FArms& Kit) const
	{
		auto Record = Hero->CaptureRecord();
		Record.Pack.Owned = {{TEXT("Test.Weapon"), Kit.Weapon}};
		Record.Pack.Equipped = TEXT("Test.Weapon");
		Record.Pack.Body = Record.Pack.OffHand = NAME_None;
		Record.Pack.bDraw = true;
		if (Kit.bShield)
		{
			Record.Pack.Owned.Add({TEXT("Test.Shield"), TEXT("Shield")});
			Record.Pack.OffHand = TEXT("Test.Shield");
		}
		Hero->RestoreRecord(Record);
	}
	int32 Lost() const
	{
		return Hero->Attributes().MaxHealth() - Hero->Health();
	}
	// Step from side to side on one spot, which is all that a blind digger needs. Say false to stop.
	void Pace(bool bWalk = true) const
	{
		const bool bLeft = FMath::Fmod(World->GetTimeSeconds(), .8) < .4;
		SendVaultKey(Player, EKeys::A, bWalk && bLeft);
		SendVaultKey(Player, EKeys::D, bWalk && !bLeft);
	}
	void Heal() const
	{
		auto Record = Hero->CaptureRecord();
		Record.Health = Record.Attributes.MaxHealth();
		Hero->RestoreRecord(Record);
	}
	FString Where() const
	{
		return Hero->GetActorLocation().ToCompactString();
	}
	// Hold W towards a point until the character is near it.
	void Go(double X, double Y, bool bRun = false)
	{
		Plan.Add([this, X, Y, bRun] {
			const double Time = World->GetTimeSeconds();
			const FVector Here = Hero->GetActorLocation();
			const double Left = FVector::Dist2D(Here, {X, Y, 0});
			if (!Begun)
			{
				Begun = true;
				Since = Time;
				Best = Left;
				Last = Here;
				LastTime = Time;
				if (bRun)
					SendVaultKey(Player, EKeys::LeftShift, true);
				SendVaultKey(Player, EKeys::W, true);
			}
			Length += FVector::Dist(Here, Last);
			Seconds += Time - LastTime;
			Last = Here;
			LastTime = Time;
			Player->SetControlRotation({0, (FVector(X, Y, Here.Z) - Here).Rotation().Yaw, 0});
			if (Left < Best - 15)
			{
				Best = Left;
				Since = Time;
			}
			const bool bStuck = Time - Since > 1.5;
			if (Left > 24 && !bStuck)
				return false;
			SendVaultKey(Player, EKeys::W, false);
			if (bRun)
				SendVaultKey(Player, EKeys::LeftShift, false);
			if (bStuck)
				Test.AddError(FString::Printf(TEXT("Stuck at %s on the way to %.0f %.0f, health %d"),
				                              *Where(), X, Y, Hero->Health()));
			return true;
		});
	}
	void Path(TConstArrayView<FVector2D> Points, bool bBack = false, bool bRun = false)
	{
		for (int32 I = 0; I < Points.Num(); ++I)
		{
			const FVector2D Point = Points[bBack ? Points.Num() - 1 - I : I];
			Go(Point.X, Point.Y, bRun);
		}
	}
	// Look at something, check what it offers and press E.
	void Use(FVector Aim, FString Prompt)
	{
		Pause(.2);
		Do([this, Aim] { LookAt(Aim); });
		Pause(.1);
		Do([this, Prompt] {
			Test.TestEqual(TEXT("Prompt at ") + Where(), HUD().InteractionPrompt(), TEXT("[E] ") + Prompt);
			Tap(EKeys::E);
		});
		Pause(.2);
	}
	void Reads(FString Words)
	{
		Do([this, Words] {
			VaultWalk::ReadWords(Test, Body(), Words);
			const auto* Dialogue = Hero->FindComponentByClass<UVaultDialogue>();
			if (const auto* Speaker = Cast<AVaultPosedSpeaker>(Dialogue->ActiveSpeaker());
			    Speaker && Dialogue->Speech().Voice)
				Test.TestTrue(TEXT("Read aloud: ") + Words, Speaker->IsSpeaking());
		});
	}
	// Choose a row of the open page by its words.
	void Choose(FString Row)
	{
		Plan.Add([this, Row] {
			const auto Page = HUD().MenuPage();
			const int32 Wanted = Page.Rows.Find(Row);
			if (Wanted == INDEX_NONE)
			{
				Test.AddError(FString::Printf(TEXT("No row '%s' under '%s'"), *Row, *Page.Body));
				return true;
			}
			Wait(.05);
			if (Page.Selected == Wanted)
			{
				Tap(EKeys::Enter);
				Wait(.2);
				return true;
			}
			Tap(Page.Selected < Wanted ? EKeys::Down : EKeys::Up);
			return false;
		});
	}
	void Dismiss()
	{
		Do([this] { Tap(EKeys::Escape); });
		Pause(.3);
	}
	// Beat a foe at once. Other scenarios cover how the stand-ins fight.
	void Slay(FName Id)
	{
		Do([this, Id] {
			auto* Life = Get(Id).FindComponentByClass<UVaultVitality>();
			while (Life->Health > 0)
				Life->Hit(1000, 0, *Hero);
		});
		Pause(1.8);
	}
	AVaultMineStory& Story() const
	{
		return **TActorIterator<AVaultMineStory>(World);
	}
	AVaultMineCage& TheCage() const
	{
		return **TActorIterator<AVaultMineCage>(World);
	}
	void Stands(FString What, double Floor)
	{
		Until(What, [this] { return Hero->GetCharacterMovement()->IsMovingOnGround(); });
		Pause(.3);
		Do([this, What, Floor] {
			const double Feet = Hero->GetCharacterMovement()->GetActorFeetLocation().Z;
			Test.TestTrue(
			    FString::Printf(TEXT("%s: feet at %.0f, not %.0f, at %s"), *What, Feet, Floor, *Where()),
			    FMath::Abs(Feet - Floor) < 6);
		});
	}
	void Lap(FString Name)
	{
		Do([this, Name] {
			UE_LOG(LogTemp, Display, TEXT("Mine %s: %.0f m in %.0f s of walking"), *Name, Length / 100,
			       Seconds);
			Length = Seconds = 0;
		});
	}

	// From Bryn's forge to the mine's doors.
	void UpTheRoad(bool bBack = false)
	{
		TArray<FVector2D> Points = {{-1950, 220}, {-2150, 20}, {-3900, 0}, {-4200, -50}};
		for (const auto& Station : VaultWestRoad::Route())
			if (Station.Centre.X > -7600)
				Points.Add(FVector2D(Station.Centre));
		Points.Add({-7600, -330});
		Path(Points, bBack);
	}
	void EnterDoors()
	{
		Use({-7644, -328, 1610}, TEXT("Open the doors"));
		Pause(1);
	}
	void LeaveDoors()
	{
		Go(-7990, -328);
		Use({-7912, -300, 1350}, TEXT("Go out to the west road"));
		Pause(1);
	}
	void DownToHatch()
	{
		Path({{-9250, -328}, {-9440, 60}, {-9830, 110}, {-9830, 300}, {-9930, 632}, {-10200, 632}});
		Go(-10215, 600);
	}
	void TakeOrder()
	{
		Use({-10300, 570, 1088}, TEXT("Take the order nailed to the hatch"));
		Reads(TEXT("Tonight the watch can hear knocking under the barrow floor"));
		Dismiss();
	}
	// From the hatch to the Ox Road by the timber stages, clear of the Delver.
	void ByStages(bool bRun = false)
	{
		Path({{-10345, 570},
		      {-10780, 570},
		      {-10820, 285},
		      {-11440, 285},
		      {-11772, 285},
		      {-11772, 490},
		      {-11900, 490}},
		     false, bRun);
	}
	// From the Ox Road checkpoint to the Fall, off the rails.
	void DownOxRoad(bool bRun = false)
	{
		Path({{-11890, 400},
		      {-11890, -450},
		      // Round the fallen roof, within the ox's reach.
		      {-11985, -550},
		      {-11985, -860},
		      {-11890, -960},
		      {-11890, -1420},
		      {-11960, -1500},
		      {-11960, -1755},
		      {-11780, -1755},
		      {-10230, -1755},
		      {-10150, -1620},
		      {-9900, -1540},
		      {-9640, -1540}},
		     false, bRun);
	}
	void ToHakon()
	{
		Path({{-9610, -1700}, {-9610, -1900}, {-9610, -2580}, {-9700, -2700}});
		Slay(VaultMine::Hakon);
		Path({{-9900, -2950}, {-9900, -3215}});
		Pause(.3);
	}
	void AskHakon()
	{
		// He kneels wherever the fight ended.
		Until(TEXT("the way to Hakon"), [this] {
			const FVector Man = Story().Hakon->GetActorLocation();
			LookAt(Man + FVector(0, 0, 100));
			const bool bNear = FVector::Dist2D(Man, Hero->GetActorLocation()) < 150;
			SendVaultKey(Player, EKeys::W, !bNear);
			return bNear;
		});
		Pause(.3);
		Do([this] { LookAt(Story().Hakon->GetActorLocation() + FVector(0, 0, 100)); });
		Pause(.1);
		Do([this] {
			Test.TestEqual(TEXT("Prompt by Hakon at ") + Where(), HUD().InteractionPrompt(),
			               TEXT("[E] Talk to Hakon"));
			Tap(EKeys::E);
		});
		Pause(.2);
	}
	void ToAud()
	{
		Path({{-9900, -2950},
		      {-9700, -2700},
		      {-9610, -2580},
		      {-9610, -1900},
		      {-9610, -1600},
		      {-9760, -1540},
		      {-9830, -1560}});
	}
	void AskAud()
	{
		Use({-9900, -1690, 230}, TEXT("Talk to Aud"));
	}
	// From the drain to the Drift by the cage.
	void RideHome()
	{
		Path({{-9610, -1500}, {-9650, -900}, {-9640, -430}});
		Use({-9560, -480, 200}, TEXT("Pull the cage lever"));
		Until(TEXT("the cage below"), [this] { return TheCage().IsAt(false); });
		Path({{-9660, -328}, {-9835, -328}});
		Use({-9940, -268, 238}, TEXT("Ride up to the Winding Hall"));
		Until(TEXT("the cage above"), [this] { return TheCage().IsAt(true); });
		Path({{-9650, -328}, {-9400, -328}, {-9200, -328}});
	}
	void AskBryn()
	{
		Use({-1950, 390, 395}, TEXT("Talk to Bryn the blacksmith"));
	}
	void Finished(int32 XP)
	{
		Pause(.3);
		Do([this, XP] {
			Test.TestEqual(TEXT("The ending shows"), HUD().MenuPage().Title,
			               FString(TEXT("Adventure complete")));
			Test.TestEqual(TEXT("XP at the end"), Hero->Experience().XP, XP);
			Test.TestTrue(TEXT("Complete"), Hero->HasCompleted(VaultMineAdventure::Id));
			SavedAt(TEXT("The ending saves"), TEXT("Hollowmere.Well"));
		});
		Dismiss();
	}

	double Length = 0, Seconds = 0;

private:
	TArray<TFunction<bool()>> Plan;
	int32 Next = 0;
	bool Begun = false;
	double Since = 0, Best = 0, LastTime = 0;
	FVector Last = FVector::ZeroVector;
};

// What the story asks for below ground and at home. It jumps between places.
class FStory : public FWalker
{
protected:
	using FWalker::FWalker;

	void At(FVector Place)
	{
		Do([this, Place] { GoTo(Place); });
		Pause(.3);
	}
	void Objective(FString Road)
	{
		Do([this, Road] {
			Test.TestEqual(TEXT("Objective"), HUD().ArrivalObjective(), Road);
			// It has to be on the screen, however deep the player is.
			Test.TestEqual(TEXT("Objective shown at ") + Where(), Body(), Road);
		});
	}
	// The offers of the open page, without Leave.
	void Offers(TArray<FString> Rows)
	{
		Do([this, Rows] {
			auto Shown = HUD().MenuPage().Rows;
			Shown.Remove(TEXT("Leave"));
			Test.TestEqual(TEXT("Offers of ") + HUD().MenuPage().Title, FString::Join(Shown, TEXT(" | ")),
			               FString::Join(Rows, TEXT(" | ")));
		});
	}
	void GetOrder()
	{
		At({-10215, 600, 1052});
		TakeOrder();
	}
	void GetSecond()
	{
		Slay(VaultMine::NorthDelver);
		Slay(VaultMine::SouthDelver);
		At({-10990, -1000, 652});
		Use({-10900, -1000, 580}, TEXT("Search the satchel"));
		Reads(TEXT("Open the doors"));
		Dismiss();
	}
	void NearHakon()
	{
		At({-9900, -3215, 92});
	}
	void NearAud()
	{
		At({-9830, -1560, 212});
	}
	void SeeRuna()
	{
		At({710, -220, 92});
		Use({795, -345, 94}, TEXT("Talk to Runa"));
	}
	void SeeHalvar()
	{
		At({-2700, -1155, 392});
		Use({-2700, -1340, 437}, TEXT("Talk to Halvar"));
	}
	void SeeBryn()
	{
		At({-1950, 220, 392});
		AskBryn();
	}
	void ReadIt()
	{
		NearHakon();
		AskHakon();
		Choose(TEXT("I have the order here."));
		Choose(TEXT("Give Hakon the order"));
		Reads(TEXT("the knocking stops"));
		Dismiss();
	}
	void BurnIt()
	{
		NearAud();
		AskAud();
		Choose(TEXT("What would you do with it?"));
		Choose(TEXT("Give Aud the order"));
		Reads(TEXT("until"));
		Dismiss();
	}
	void Holds(FName Item, int32 Count)
	{
		Do([this, Item, Count] { Test.TestEqual(TEXT("Carried ") + Item.ToString(), Carried(Item), Count); });
	}
	void Retry(FName Expected)
	{
		Do([this] { Hero->Hurt(1000); });
		Pause(.2);
		Do([this] {
			Test.TestTrue(TEXT("Retry is offered"),
			              HUD().InteractionPrompt().StartsWith(TEXT("[Enter] Retry from")));
			Tap(EKeys::Enter);
		});
		Pause(.3);
		Do([this, Expected] { SavedAt(TEXT("Retry"), Expected); });
	}
	void Knocks(bool bExpected)
	{
		Do([this, bExpected] {
			Test.TestEqual(TEXT("Knocking at ") + Where(), Story().IsKnocking(), bExpected);
		});
	}
};
} // namespace MineWalk
#endif
