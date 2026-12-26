#if WITH_DEV_AUTOMATION_TESTS
#include "VaultPitOx.h"
#include "VaultMineWalk.h"
#include "UnrealClient.h"

// The Pit Ox in the Ox Road, met with key presses and with nothing but its own warnings to go by.
namespace PitOxFight
{
using MineWalk::FArms;
constexpr double RailsX = -12080, OffX = -12215;

class FMeeting : public MineWalk::FWalker
{
public:
	FMeeting(FAutomationTestBase& InTest, FArms InKit = {TEXT("IronSword"), false})
	    : FWalker(InTest), Kit(InKit)
	{
	}

protected:
	AVaultPitOx& Foe() const
	{
		return Get<AVaultPitOx>(VaultMine::PitOx);
	}
	void Arrive(FVector Place)
	{
		Ready();
		Do([this, Place] {
			Arm(Kit);
			GoTo(Place);
		});
	}
	void Picture(const TCHAR* Name)
	{
		Do([Name] {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")))
				FScreenshotRequest::RequestScreenshot(FString(TEXT("Ox")) + Name + TEXT(".png"), false,
				                                      false);
		});
	}
	const FArms Kit;
};

// Stand on the rails near a tub, step off when they ring, and strike while it is dazed.
class FTub final : public FMeeting
{
public:
	using FMeeting::FMeeting;

private:
	void Prepare() override
	{
		Arrive({RailsX, -100, 532});
		Do([this] { Started = World->GetTimeSeconds(); });
		Until(TEXT("the rails to ring"), [this] {
			LookAt(Foe().GetActorLocation());
			return Foe().ChargeCue() > .5f;
		});
		Until(TEXT("the end of the Ox"), [this] { return Fight(); }, 90);
		Do([this] {
			SendVaultKey(Player, EKeys::W, false);
			UE_LOG(LogTemp, Display, TEXT("Pit Ox, %s: beaten in %.0f s after %d tubs, %d health lost"),
			       *Kit.Label(), World->GetTimeSeconds() - Started, Tubs, Lost());
			Test.TestEqual(TEXT("Stepping off the rails costs nothing with ") + Kit.Label(), Lost(), 0);
			Test.TestEqual(TEXT("XP"), Hero->Experience().XP, 420);
		});
		Pause(1.3);
		Picture(TEXT("Fallen"));
		Pause(.2);
	}
	void WalkTo(FVector2D Point)
	{
		const FVector Here = Hero->GetActorLocation();
		const bool bThere = FVector2D::Distance(FVector2D(Here), Point) < 26;
		if (!bThere)
			Player->SetControlRotation({0, (FVector(Point, Here.Z) - Here).Rotation().Yaw, 0});
		SendVaultKey(Player, EKeys::W, !bThere);
	}
	bool Fight()
	{
		const auto* Weapon = UVaultInventory::FindItem(Kit.Weapon);
		const double Time = World->GetTimeSeconds();
		const FVector Ox = Foe().GetActorLocation();
		const FVector Here = Hero->GetActorLocation();
		if (Foe().Life->Health <= 0)
			return true;
		Tubs += !bDazed && Foe().IsDazed();
		if (Foe().IsDazed() && !bDazed)
			DazedAt = Time;
		bDazed = Foe().IsDazed();
		// Leave in time for it to recover alone.
		if (bDazed && Time - DazedAt < AVaultPitOx::Dazed - .45)
		{
			FVector Eye;
			FRotator Look;
			Player->GetPlayerViewPoint(Eye, Look);
			const FVector Flank(Ox.X, FMath::Clamp(Eye.Y, Ox.Y - 90, Ox.Y + 90), Ox.Z + 40);
			LookAt(Flank);
			const double Distance = FVector::Dist2D(Flank, Eye) - 34;
			SendVaultKey(Player, EKeys::W, Distance > 55);
			if (Time >= FreeAt && Distance < Weapon->ActionReach - 45 && Hero->Stamina() >= Weapon->QuickCost)
			{
				Tap(EKeys::LeftMouseButton);
				FreeAt = Time + Weapon->QuickImpact + Weapon->QuickRecovery + .02;
			}
			return false;
		}
		const bool bRun = Foe().IsCharging() || Foe().ChargeCue() > .35f;
		// It turns round while the player gets ready by the other tub.
		const double Spot = Ox.Y > -400 ? -960 : -100;
		if (bRun)
			WalkTo({OffX, bStepped ? StepY : Here.Y});
		else
			WalkTo({FMath::Abs(Here.Y - Spot) > 40 ? OffX : RailsX, Spot});
		if (bRun && !bStepped)
			StepY = Here.Y;
		bStepped = bRun;
		return false;
	}
	double Started = 0, FreeAt = 0, DazedAt = 0, StepY = 0;
	int32 Tubs = 0;
	bool bDazed = false, bStepped = false;
};

// Stay where it can reach, and guard on time, too early or not at all.
class FStay final : public FMeeting
{
public:
	enum class EGuard
	{
		Timely,
		Hasty,
		None
	};
	FStay(FAutomationTestBase& InTest, FArms InKit, bool bInHook, EGuard InGuard)
	    : FMeeting(InTest, InKit), bHook(bInHook), Guard(InGuard)
	{
	}

private:
	void Prepare() override
	{
		Arrive(bHook ? FVector(-11945, -930, 532) : FVector(RailsX, -300, 532));
		Until(TEXT("the blow"), [this] {
			LookAt(Foe().GetActorLocation() + FVector(0, 0, 30));
			const double Gap = FVector::Dist2D(Foe().GetActorLocation(), Hero->GetActorLocation()) - 150;
			const bool bWarned = bHook ? Foe().HookCue() > .2f : Foe().ChargeCue() > .3f;
			const bool bNow =
			    bHook ? Foe().HookCue() > .9f : Foe().IsCharging() && Gap < .18 * AVaultPitOx::ChargeSpeed;
			if (!bGuarded && ((Guard == EGuard::Hasty && bWarned) || (Guard == EGuard::Timely && bNow)))
			{
				Tap(EKeys::RightMouseButton);
				bGuarded = true;
			}
			bSeen |= bWarned;
			return bSeen && !Foe().IsCharging() && Foe().ChargeCue() == 0 && Foe().HookCue() == 0;
		});
		if (bHook && Guard == EGuard::None)
			Picture(TEXT("Hooks"));
		Pause(.3);
		Do([this] {
			const TCHAR* Names[] = {TEXT("timely"), TEXT("hasty"), TEXT("missing")};
			Test.TestEqual(FString::Printf(TEXT("Lost to a %s with a %s guard and %s"),
			                               bHook ? TEXT("hook") : TEXT("charge"),
			                               Names[static_cast<int32>(Guard)], *Kit.Label()),
			               Lost(), Guard == EGuard::Timely ? 0 : AVaultPitOx::Damage);
		});
	}
	const bool bHook;
	const EGuard Guard;
	bool bGuarded = false, bSeen = false;
};

// The yoke turns a blow from the front. A retry puts the ox back at its post, whole.
class FYoke final : public FMeeting
{
	using FMeeting::FMeeting;
	void Prepare() override
	{
		Arrive({RailsX, -680, 532});
		Until(TEXT("the rails to ring"), [this] {
			LookAt(Foe().GetActorLocation() + FVector(0, 0, 20));
			return Foe().ChargeCue() > .45f;
		});
		Picture(TEXT("Lowers"));
		Do([this] {
			LookAt(Foe().GetActorLocation() + FVector(0, 0, 40));
			Tap(EKeys::LeftMouseButton);
		});
		Until(
		    TEXT("the yoke to turn the blow"),
		    [this] { return HUD().CombatPrompt().Contains(TEXT("Yoke held")); }, 1.2);
		Do([this] {
			Test.TestEqual(TEXT("Unhurt from the front"), Foe().Life->Health, 80);
			Foe().Life->Hit(30, 0, *Hero);
			Hero->RestoreSnapshot(FVaultSnapshot(Hero->LastSnapshot()));
		});
		Pause(.3);
		Do([this] {
			Test.TestEqual(TEXT("Whole after a retry"), Foe().Life->Health, 80);
			Test.TestTrue(TEXT("At its post after a retry"),
			              FVector::Dist(Foe().GetActorLocation(), {RailsX, -900, 520}) < 2);
			Test.TestEqual(TEXT("Quiet after a retry"), Foe().ChargeCue(), 0.f);
		});
	}
};
} // namespace PitOxFight

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPitOxTest, "HollowVault.PitOx",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FPitOxTest::RunTest(const FString&)
{
	using namespace PitOxFight;
	using EGuard = FStay::EGuard;
	for (const TCHAR* Weapon : {TEXT("IronSword"), TEXT("Dagger"), TEXT("Axe"), TEXT("ScalingBar")})
		for (const bool bShield : {false, true})
		{
			const FArms Kit{Weapon, bShield};
			ADD_LATENT_AUTOMATION_COMMAND(FTub(*this, Kit));
			for (const bool bHook : {false, true})
				ADD_LATENT_AUTOMATION_COMMAND(FStay(*this, Kit, bHook, EGuard::Timely));
		}
	for (const bool bHook : {false, true})
		for (const EGuard Guard : {EGuard::Hasty, EGuard::None})
			ADD_LATENT_AUTOMATION_COMMAND(FStay(*this, {TEXT("IronSword"), false}, bHook, Guard));
	ADD_LATENT_AUTOMATION_COMMAND(FYoke(*this));
	return true;
}
#endif
