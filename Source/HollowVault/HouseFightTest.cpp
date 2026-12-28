#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHouseWalk.h"
#include "UnrealClient.h"

// The light that decides every fight in Orm's House, and the fights themselves with key presses.
namespace HouseFight
{
using namespace VaultHouse;
using HouseWalk::FHouse;
using MineWalk::FArms;

class FFight : public FHouse
{
protected:
	using FHouse::FHouse;
	bool IsWarning(FName Id) const
	{
		const auto& Foe = Get(Id);
		if (const auto* Bones = Cast<AVaultBones>(&Foe))
			return Bones->Warning() > .55f;
		const auto* Shade = Cast<AVaultShade>(&Foe);
		const auto& Mind = Shade ? Shade->Mind() : CastChecked<AVaultOrm>(&Foe)->Mind();
		return Mind.Warning() > .7f || (Mind.Phase == FVaultHaunt::EPhase::Rush && Mind.Age < .3f);
	}
	FVector Chest(FName Id) const
	{
		const auto* Bones = Cast<AVaultBones>(&Get(Id));
		const bool bDown = Bones && Bones->GetPhase() == AVaultBones::EPhase::Down;
		return Get(Id).GetActorLocation() + FVector(0, 0, bDown ? 20 : 105);
	}
	double Reach() const
	{
		return UVaultInventory::FindItem(Kit.Weapon)->ActionReach;
	}
	// Strike once if the foe is near enough and there is the strength for it.
	void Strike(FName Id)
	{
		const auto* Weapon = UVaultInventory::FindItem(Kit.Weapon);
		const double Time = World->GetTimeSeconds();
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		if (Time < FreeAt || FVector::Dist(Chest(Id), Eye) > Reach() - 8 ||
		    Hero->Stamina() < Weapon->QuickCost)
			return;
		Tap(EKeys::LeftMouseButton);
		FreeAt = Time + Weapon->QuickImpact + Weapon->QuickRecovery + .02;
	}
	void Stop() const
	{
		SendVaultKey(Player, EKeys::W, false);
		SendVaultKey(Player, EKeys::RightMouseButton, false);
	}
	void Picture(const TCHAR* Name)
	{
		Do([Name] {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")))
				FScreenshotRequest::RequestScreenshot(FString(TEXT("House")) + Name + TEXT(".png"), false,
				                                      false);
		});
		Pause(.1);
	}
	FArms Kit{TEXT("IronSword"), false};
	double FreeAt = 0;
};

class FLight final : public FFight
{
public:
	using FFight::FFight;

private:
	void Prepare() override
	{
		ReadyAtDoor();
		Do([this] { Arm(Kit); });
		// Bones get up in the dark, and a lamp lit over them ends it.
		Put(520, 640);
		Do([this] { LookAt(Chest(HallBones)); });
		Pause(.5);
		Picture(TEXT("BonesDark"));
		Until(TEXT("the bones to fall in the dark"), [this] { return Beat(HallBones); }, 25);
		Do([this] {
			Stop();
			Test.TestTrue(TEXT("They are only down"), Life(HallBones).Health > 0);
		});
		Pause(1);
		Picture(TEXT("BonesDown"));
		Until(TEXT("the bones to get up"),
		      [this] { return Get<AVaultBones>(HallBones).GetPhase() == AVaultBones::EPhase::Stalk; });
		Do([this] { Test.TestTrue(TEXT("Half its health is back"), Life(HallBones).Health >= 25); });
		Until(TEXT("the bones to fall again"), [this] { return Beat(HallBones); }, 25);
		Do([this] {
			Stop();
			auto& Fallen = Get(HallBones);
			auto& Lamp = LampNear(Fallen.GetActorLocation() + FVector(0, 0, 20));
			// It fell somewhere between the two lamps.
			Fallen.SetActorLocation(Lamp.GetActorLocation() * FVector(1, 1, 0) +
			                        FVector(-150, 0, Fallen.GetActorLocation().Z));
			Lamp.Use(*Hero);
		});
		Pause(.7);
		Do([this] {
			Test.TestEqual(TEXT("The lamp ends them"), Life(HallBones).Health, 0);
			Heal();
		});

		// A blade goes through a shade in the dark.
		Put(1330, 430);
		Do([this] {
			GoTo(At(1330, 540, 92));
			LookAt(Chest(DiningShade));
			FreeAt = 0;
		});
		Pause(.15);
		Do([this] { Strike(DiningShade); });
		Pause(.7);
		Do([this] {
			Test.TestEqual(TEXT("Unhurt in the dark"), Life(DiningShade).Health, 40);
			UE_LOG(LogTemp, Display, TEXT("House notice: %s"), *Body());
		});
		Picture(TEXT("ShadeDark"));
		// It comes to a lamp and puts it out.
		Put(1010, 220);
		Do([this] {
			LampNear(At(1010, 90, 20)).SetLit(true);
			Get(DiningShade)
			    .SetActorLocation(At(1250, 100, Get(DiningShade).GetActorLocation().Z - Corner.Z));
			GoTo(At(1060, 330, 92));
		});
		Until(TEXT("the shade to breathe on the lamp"), [this] {
			Heal();
			LookAt(Chest(DiningShade));
			return Get<AVaultShade>(DiningShade).Mind().Phase == FVaultHaunt::EPhase::Snuff ||
			       IsWarning(DiningShade);
		});
		Picture(TEXT("ShadeLit"));
		Do([this] {
			Test.TestTrue(TEXT("It stands in the light"), Get<AVaultShade>(DiningShade).IsLit());
			// Leave it to the lamp.
			GoTo(At(1640, 330, 92));
			LampNear(At(1010, 90, 20)).SetLit(true);
		});
		Until(
		    TEXT("the lamp to go out"),
		    [this] {
			    Heal();
			    return !LampNear(At(1010, 90, 20)).IsLit();
		    },
		    20);
		// Nothing follows the player out, and a room that has been cleared stays lit.
		Fell(DiningShade);
		Do([this] {
			LampNear(At(1010, 90, 20)).SetLit(true);
			LampNear(At(1620, 720, 20)).SetLit(true);
			Hero->Hurt(1000);
		});
		Pause(.2);
		Do([this] { Tap(EKeys::Enter); });
		Pause(.4);
		Do([this] {
			Test.TestTrue(TEXT("Retried from the front door"),
			              FVector::Dist2D(Hero->GetActorLocation(), Outside) < 200);
			Test.TestFalse(TEXT("Lamps go back with the save"), LampNear(At(1010, 90, 20)).IsLit());
		});
		// Orm, and what he does when he is half beaten.
		Put(-160, 560, Upstairs);
		LightUp(-120, 390, Upstairs);
		Do([this] {
			Life(VaultHouse::Orm).Hit(85, 0, *Hero);
			LookAt(Chest(VaultHouse::Orm));
		});
		Picture(TEXT("OrmLit"));
		Until(TEXT("Orm's moan"), [this] {
			Heal();
			LookAt(Chest(VaultHouse::Orm));
			return Get<AVaultOrm>(VaultHouse::Orm).Mind().Phase == FVaultHaunt::EPhase::Moan;
		});
		Pause(.6);
		Picture(TEXT("OrmMoans"));
		Until(TEXT("the steward to get up"), [this] {
			Heal();
			return Get<AVaultBones>(Steward).GetPhase() == AVaultBones::EPhase::Stalk;
		});
		Do([this] {
			Test.TestFalse(TEXT("The study is dark"), LampNear(At(-120, 390, Upstairs + 20)).IsLit());
			LookAt(Chest(Steward));
		});
		Pause(.2);
		Picture(TEXT("Steward"));
	}
	// In the dark, without guarding. True once it is down.
	bool Beat(FName Id)
	{
		Heal();
		LookAt(Chest(Id));
		if (Get<AVaultBones>(Id).GetPhase() == AVaultBones::EPhase::Down)
			return true;
		SendVaultKey(Player, EKeys::W, FVector::Dist2D(Chest(Id), Hero->GetActorLocation()) > Reach() - 75);
		Strike(Id);
		return false;
	}
};

// Somebody who keeps a lamp lit, guards when warned and strikes when they can. Each fight starts with full
// health.
class FBout final : public FFight
{
public:
	FBout(FAutomationTestBase& InTest, FArms InKit) : FFight(InTest)
	{
		Kit = InKit;
	}

private:
	void Prepare() override
	{
		ReadyAtDoor();
		Do([this] { Arm(Kit); });
		Bout(TEXT("Hall"), {HallBones}, {450, 300, 0});
		Bout(TEXT("Dining room"), {DiningShade}, {1040, 360, 0});
		Bout(TEXT("Kitchen"), {KitchenBones}, {1260, 900, 0});
		Bout(TEXT("Gallery"), {GalleryShade, GalleryBones}, {225, 1060, Upstairs});
		Bout(TEXT("Cellar"), {WestBones, EastBones}, {1570, 2140, Below});
		Bout(TEXT("Study"), {VaultHouse::Orm, Steward}, {-160, 940, Upstairs});
	}
	void Bout(FString Name, TArray<FName> Foes, FVector Start)
	{
		Do([this, Start] {
			Heal();
			GoTo(At(Start.X, Start.Y, Start.Z + 92));
			Began = World->GetTimeSeconds();
			FreeAt = 0;
			Lit = 0;
		});
		Until(Name, [this, Foes] { return Hero->IsDefeated() || Fight(Foes); }, 110);
		Do([this, Name] {
			Stop();
			UE_LOG(LogTemp, Display, TEXT("House, %s with %s: %.0f s, lost %d of %d health, lit %d lamps"),
			       *Name, *Kit.Label(), World->GetTimeSeconds() - Began, Lost(),
			       Hero->Attributes().MaxHealth(), Lit);
			Test.TestFalse(FString::Printf(TEXT("Beaten in the %s with %s"), *Name, *Kit.Label()),
			               Hero->IsDefeated());
		});
		Pause(.5);
	}
	void WalkTo(const FVector& Point, double Near) const
	{
		LookAt(Point);
		SendVaultKey(Player, EKeys::W, FVector::Dist2D(Point, Hero->GetActorLocation()) > Near);
	}
	bool Fight(const TArray<FName>& Foes)
	{
		FName Foe;
		double Nearest = UE_BIG_NUMBER;
		bool bWarned = false;
		for (const FName Id : Foes)
		{
			if (Life(Id).Health <= 0)
				continue;
			const auto* Bones = Cast<AVaultBones>(&Get(Id));
			if (Bones && Bones->GetPhase() == AVaultBones::EPhase::Asleep)
				continue;
			const double Away = FVector::Dist2D(Chest(Id), Hero->GetActorLocation());
			const bool bNow = Away < 330 && IsWarning(Id);
			if ((bNow && !bWarned) || (bNow == bWarned && Away < Nearest))
			{
				Nearest = Away;
				Foe = Id;
			}
			bWarned |= bNow;
		}
		if (Foe.IsNone())
			return true;
		SendVaultKey(Player, EKeys::RightMouseButton, bWarned);
		if (bWarned)
		{
			WalkTo(Chest(Foe), 1000);
			return false;
		}
		auto& Lamp = LampNear(Hero->GetActorLocation());
		if (!Lamp.IsLit() && World->GetTimeSeconds() > FreeAt)
		{
			const FVector Flint =
			    Lamp.GetActorLocation() + FVector(0, 0, &Lamp == &LampNear(At(1655, 1165, 20)) ? 32 : 100);
			WalkTo(Flint, 105);
			if (HUD().InteractionPrompt().StartsWith(TEXT("[E] Light")))
			{
				Tap(EKeys::E);
				++Lit;
				FreeAt = World->GetTimeSeconds() + .3;
			}
			return false;
		}
		const bool bLit = AVaultHouseLamp::IsLitAt(*World, Get(Foe).GetActorLocation() + FVector(0, 0, 20));
		// Draw it into the light.
		if (!bLit && FVector::Dist2D(Lamp.GetActorLocation(), Hero->GetActorLocation()) > 130)
		{
			WalkTo(Lamp.GetActorLocation() + FVector(0, 0, 100), 120);
			return false;
		}
		WalkTo(Chest(Foe), bLit ? Reach() - 75 : 1000);
		if (bLit)
			Strike(Foe);
		return false;
	}
	double Began = 0;
	int32 Lit = 0;
};
} // namespace HouseFight

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHouseLightTest, "HollowVault.HouseLight",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHouseLightTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(HouseFight::FLight(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHouseFightTest, "HollowVault.HouseFight",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHouseFightTest::RunTest(const FString&)
{
	using namespace HouseFight;
	ADD_LATENT_AUTOMATION_COMMAND(FBout(*this, {TEXT("IronSword"), true}));
	ADD_LATENT_AUTOMATION_COMMAND(FBout(*this, {TEXT("OrmSabre"), false}));
	return true;
}
#endif
