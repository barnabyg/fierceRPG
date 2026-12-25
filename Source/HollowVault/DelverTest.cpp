#if WITH_DEV_AUTOMATION_TESTS
#include "VaultDelver.h"
#include "VaultRoughWalk.h"
#include "UnrealClient.h"

// The Delver in the Stope, met with key presses and with nothing but its own warnings to go by.
namespace DelverFight
{
using namespace VaultRoughMine;

struct FKit
{
	const TCHAR* Weapon;
	bool bShield;
	FString Label() const
	{
		return FString(Weapon) + (bShield ? TEXT(" and shield") : TEXT(""));
	}
};

class FMeeting : public RoughWalk::FWalker
{
public:
	FMeeting(FAutomationTestBase& InTest, FKit InKit = {TEXT("IronSword"), false})
	    : FWalker(InTest), Kit(InKit)
	{
	}

protected:
	AVaultDelver& Foe() const
	{
		return Get<AVaultDelver>(FirstDelver);
	}
	int32 Lost() const
	{
		return Hero->Attributes().MaxHealth() - Hero->Health();
	}
	void Arrive()
	{
		Ready();
		Do([this] {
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
			GoTo({-10980, 610, 742});
		});
		Pause(1);
	}
	// Walk on the spot until the spoil has rattled for this much of the warning.
	void WalkUntilWarned(float Fraction = .2f)
	{
		Until(TEXT("the rattle"), [this, Fraction] {
			LookAt(Foe().GetActorLocation());
			const bool bWarned = Foe().Warning() > Fraction;
			Pace(!bWarned);
			return bWarned;
		});
	}
	void Picture(const TCHAR* Name)
	{
		Do([Name] {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")))
				FScreenshotRequest::RequestScreenshot(FString(TEXT("Delver")) + Name + TEXT(".png"), false,
				                                      false);
		});
	}
	const FKit Kit;
};

// Stand still at every rattle and strike when it comes up to listen. It never lands a blow.
class FStandStill final : public FMeeting
{
public:
	using FMeeting::FMeeting;

private:
	void Prepare() override
	{
		Arrive();
		// It has heard nothing yet.
		Pause(1.5);
		Do([this] {
			Test.TestTrue(TEXT("It leaves someone who has not moved alone"), Foe().IsBuried());
			Started = World->GetTimeSeconds();
		});
		WalkUntilWarned();
		Picture(TEXT("Heap"));
		// Nothing reaches it below ground.
		Do([this] { Tap(EKeys::LeftMouseButton); });
		Until(TEXT("it to come up and listen"), [this] { return Foe().IsListening(); });
		Do([this] { Test.TestEqual(TEXT("Unhurt below ground"), Foe().Life->Health, 45); });
		Pause(.6);
		Picture(TEXT("Listens"));
		Until(TEXT("the end of the Delver"), [this] { return Fight(); }, 60);
		Do([this] {
			Release();
			UE_LOG(LogTemp, Display, TEXT("Delver, %s: beaten in %.0f s after coming up %d times"),
			       *Kit.Label(), World->GetTimeSeconds() - Started, Times);
			Test.TestEqual(TEXT("Standing still costs nothing with ") + Kit.Label(), Lost(), 0);
			Test.TestEqual(TEXT("XP"), Hero->Experience().XP, 390);
		});
		Pause(1);
		Picture(TEXT("Fallen"));
		Pause(.2);
	}
	void Release() const
	{
		Pace(false);
		SendVaultKey(Player, EKeys::W, false);
	}
	bool Fight()
	{
		const auto* Weapon = UVaultInventory::FindItem(Kit.Weapon);
		const double Time = World->GetTimeSeconds();
		const FVector Back = Foe().GetActorLocation() + FVector(0, 0, 22);
		LookAt(Back);
		if (Foe().Life->Health <= 0)
			return true;
		Times += !bUp && !Foe().IsBuried();
		bUp = !Foe().IsBuried();
		if (!bUp)
		{
			SendVaultKey(Player, EKeys::W, false);
			Pace(Foe().Warning() <= .2f);
			return false;
		}
		Pace(false);
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		const double Distance = FVector::Dist(Back, Eye);
		SendVaultKey(Player, EKeys::W, Distance > Weapon->ActionReach - 20);
		if (Time >= FreeAt && Distance < Weapon->ActionReach && Hero->Stamina() >= Weapon->QuickCost)
		{
			Tap(EKeys::LeftMouseButton);
			FreeAt = Time + Weapon->QuickImpact + Weapon->QuickRecovery + .02;
		}
		return false;
	}
	double Started = 0, FreeAt = 0;
	int32 Times = 0;
	bool bUp = false;
};

// Never stop walking. Guard at the silence, too early, or not at all.
class FKeepWalking final : public FMeeting
{
public:
	FKeepWalking(FAutomationTestBase& InTest, FKit InKit, const TCHAR* InWhen, float InGuardAt, int32 InLoss)
	    : FMeeting(InTest, InKit), When(InWhen), GuardAt(InGuardAt), Loss(InLoss)
	{
	}

private:
	void Prepare() override
	{
		Arrive();
		Until(TEXT("the burst"), [this] {
			LookAt(Foe().GetActorLocation());
			Pace();
			if (!bGuarded && GuardAt > 0 && Foe().Warning() >= GuardAt)
			{
				Tap(EKeys::RightMouseButton);
				bGuarded = true;
			}
			return !Foe().IsBuried();
		});
		Pause(.12);
		Picture(TEXT("Burst"));
		Pause(.4);
		Do([this] {
			Pace(false);
			Test.TestEqual(FString::Printf(TEXT("Lost with a %s guard and %s"), When, *Kit.Label()), Lost(),
			               Loss);
		});
	}
	const TCHAR* When;
	const float GuardAt;
	const int32 Loss;
	bool bGuarded = false;
};

// A retry puts it back below its post, whole.
class FRetry final : public FMeeting
{
	using FMeeting::FMeeting;
	void Prepare() override
	{
		Arrive();
		Do([this] {
			Post = Foe().GetActorLocation();
			Saved = Hero->LastSnapshot();
		});
		WalkUntilWarned();
		Until(TEXT("it to come up"), [this] { return Foe().IsListening(); });
		Do([this] {
			Foe().Life->Hit(10, 0, *Hero);
			Test.TestTrue(TEXT("It has left its post"), FVector::Dist(Foe().GetActorLocation(), Post) > 40);
			Hero->RestoreSnapshot(FVaultSnapshot(Saved));
		});
		Pause(.3);
		Do([this] {
			Test.TestEqual(TEXT("Whole after a retry"), Foe().Life->Health, 45);
			Test.TestTrue(TEXT("Below ground after a retry"), Foe().IsBuried());
			Test.TestTrue(TEXT("At its post after a retry"),
			              FVector::Dist(Foe().GetActorLocation(), Post) < 2);
			GoTo({-10980, 610, 742});
		});
		// It hunts again.
		WalkUntilWarned();
		// Between the two in the Old Workings, under the air shaft, neither can come.
		Do([this] { GoTo({-10900, -1000, 652}); });
		Pause(.3);
		Do([this] { QuietUntil = World->GetTimeSeconds() + 5; });
		Until(TEXT("five quiet seconds"), [this] {
			const bool bOver = World->GetTimeSeconds() > QuietUntil;
			Pace(!bOver);
			for (const FName Id : {NorthDelver, SouthDelver})
				if (Get<AVaultDelver>(Id).Warning() > 0)
				{
					Test.AddError(TEXT("The light of the shaft is not safe from ") + Id.ToString());
					return true;
				}
			return bOver;
		});
	}
	FVaultSnapshot Saved;
	FVector Post = FVector::ZeroVector;
	double QuietUntil = 0;
};
} // namespace DelverFight

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDelverTest, "HollowVault.Delver",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FDelverTest::RunTest(const FString&)
{
	using namespace DelverFight;
	// About as long as a person takes to act on the silence.
	constexpr float Reaction = .22f;
	constexpr float Timely = 1 - (AVaultDelver::Silence - Reaction) / AVaultDelver::WarningTime;
	for (const TCHAR* Weapon : {TEXT("IronSword"), TEXT("Dagger"), TEXT("Axe")})
		for (const bool bShield : {false, true})
		{
			const FKit Kit{Weapon, bShield};
			ADD_LATENT_AUTOMATION_COMMAND(FStandStill(*this, Kit));
			ADD_LATENT_AUTOMATION_COMMAND(FKeepWalking(*this, Kit, TEXT("timely"), Timely, 0));
		}
	const FKit Sword{TEXT("IronSword"), false};
	ADD_LATENT_AUTOMATION_COMMAND(FKeepWalking(*this, Sword, TEXT("hasty"), .3f, AVaultDelver::Damage));
	ADD_LATENT_AUTOMATION_COMMAND(FKeepWalking(*this, Sword, TEXT("missing"), 0, AVaultDelver::Damage));
	ADD_LATENT_AUTOMATION_COMMAND(FRetry(*this));
	return true;
}
#endif
