#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBones.h"
#include "VaultHouse.h"
#include "VaultHouseAdventure.h"
#include "VaultHouseLamp.h"
#include "VaultHouseStory.h"
#include "VaultMineWalk.h"
#include "VaultOrm.h"
#include "VaultShade.h"

// Shared by the scenarios in Orm's House. Points indoors are measured from the corner of the hall, as in
// VaultHouse.cpp.
namespace HouseWalk
{
using VaultHouse::Below;
using VaultHouse::Upstairs;

class FHouse : public MineWalk::FStory
{
protected:
	using FStory::FStory;

	static FVector At(double X, double Y, double Z = 0)
	{
		return VaultHouse::At(X, Y, Z);
	}
	// The same ready character and untouched house for every command of a scenario.
	void ReadyAtDoor()
	{
		static TOptional<FVaultSnapshot> Fresh;
		Do([this] {
			if (Fresh)
				Hero->RestoreSnapshot(*Fresh);
			else
			{
				VaultHouse::Start(*Hero, World->GetAuthGameMode<AVaultGameMode>()->Autosave);
				Fresh = Hero->LastSnapshot();
			}
		});
		Pause(.4);
	}
	UVaultVitality& Life(FName Id) const
	{
		return *Get(Id).FindComponentByClass<UVaultVitality>();
	}
	// Stand on the floor at a point indoors.
	void Put(double X, double Y, double Z = 0)
	{
		Do([this, X, Y, Z] { GoTo(At(X, Y, Z + 92)); });
		Pause(.3);
	}
	void Walk(TConstArrayView<FVector2D> Points)
	{
		for (const FVector2D& Point : Points)
			Go(VaultHouse::Corner.X + Point.X, VaultHouse::Corner.Y + Point.Y);
	}
	AVaultHouseLamp& LampNear(const FVector& Point) const
	{
		AVaultHouseLamp* Nearest = nullptr;
		for (TActorIterator<AVaultHouseLamp> Lamp(World); Lamp; ++Lamp)
			if (Lamp->Room().IsInsideOrOn(Point) &&
			    (!Nearest || FVector::Dist2D(Lamp->GetActorLocation(), Point) <
			                     FVector::Dist2D(Nearest->GetActorLocation(), Point)))
				Nearest = *Lamp;
		check(Nearest);
		return *Nearest;
	}
	void LightUp(double X, double Y, double Z = 0)
	{
		Do([this, X, Y, Z] { LampNear(At(X, Y, Z + 20)).SetLit(true); });
	}
	// Beat a foe at once, in the light, where it counts. Other scenarios cover how they fight.
	void Fell(FName Id)
	{
		Do([this, Id] {
			auto& Foe = Get(Id);
			auto& Lamp = LampNear(Foe.GetActorLocation() + FVector(0, 0, 20));
			Lamp.SetLit(true);
			const FVector Floor(0, 0, Foe.GetActorLocation().Z);
			const FVector Middle = Lamp.Room().GetCenter() * FVector(1, 1, 0) + Floor;
			const FVector Foot = Lamp.GetActorLocation() * FVector(1, 1, 0) + Floor;
			Foe.SetActorLocation(Foot + (Middle - Foot).GetSafeNormal2D() * 150);
			for (int32 Blow = 0; Blow < 50 && Life(Id).Health > 0; ++Blow)
				Life(Id).Hit(1000, 0, *Hero);
			Test.TestEqual(TEXT("Beaten: ") + Id.ToString(), Life(Id).Health, 0);
		});
		Pause(.3);
	}
	void AskEira()
	{
		Use(At(1210, 610, Upstairs + 100), TEXT("Talk to Eira"));
	}
	// He kneels wherever he fell.
	void AskOrm()
	{
		Until(TEXT("Orm on his knees"), [this] { return TheHouse().Orm->Offer().bAvailable; });
		Do([this] {
			const FVector Man = TheHouse().Orm->GetActorLocation();
			const FVector Middle = VaultHouse::Rooms::Study.GetCenter();
			const FVector Way = (Middle - Man).GetSafeNormal2D();
			GoTo(FVector(Man.X, Man.Y, At(0, 0, Upstairs + 92).Z) +
			     (Way.IsNearlyZero() ? FVector::ForwardVector : Way) * 125);
		});
		Pause(.3);
		Do([this] { LookAt(TheHouse().Orm->GetActorLocation() + FVector(0, 0, 90)); });
		Pause(.1);
		Do([this] {
			Test.TestEqual(TEXT("Prompt by Orm at ") + Where(), HUD().InteractionPrompt(),
			               FString(TEXT("[E] Talk to Orm")));
			Tap(EKeys::E);
		});
		Pause(.2);
	}
	void GetCandle()
	{
		Put(1140, 740, Upstairs);
		AskEira();
		Choose(TEXT("I'll look for him."));
		Reads(TEXT("my very last candle"));
		Dismiss();
	}
	void HearOrm()
	{
		Fell(VaultHouse::Orm);
		AskOrm();
		Reads(TEXT("My name is Orm"));
	}
	void Decide(bool bLight)
	{
		Choose(TEXT("Eira gave me her last candle."));
		Reads(TEXT("she will learn that she is dead"));
		Offers({TEXT("Not yet"), TEXT("Light the candle"), TEXT("Leave it unlit")});
		Choose(bLight ? TEXT("Light the candle") : TEXT("Leave it unlit"));
	}
	void GoOut()
	{
		Put(450, 120);
		Use(At(450, 6, 112), TEXT("Go out to the west road"));
		Pause(.6);
	}
	void EnterHouse()
	{
		Use(VaultHouse::FrontDoor + FVector(0, -14, 110), TEXT("Open the door"));
		Pause(.6);
	}
	void Ended(int32 XP)
	{
		Pause(.3);
		Do([this, XP] {
			Test.TestEqual(TEXT("The ending shows"), HUD().MenuPage().Title,
			               FString(TEXT("Adventure complete")));
			Test.TestEqual(TEXT("XP earned"), Hero->Experience().XP - Before, XP);
			Test.TestTrue(TEXT("Complete"), Hero->HasCompleted(VaultHouseAdventure::Id));
			SavedAt(TEXT("The ending saves"), TEXT("Hollowmere.Well"));
		});
		Dismiss();
	}
	void CountXP()
	{
		Do([this] { Before = Hero->Experience().XP; });
	}
	AVaultHouseStory& TheHouse() const
	{
		return **TActorIterator<AVaultHouseStory>(World);
	}
	int32 Before = 0;
};
} // namespace HouseWalk
#endif
