#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHakon.h"
#include "VaultMineWalk.h"
#include "UnrealClient.h"

// Hakon in the Deep Heading, fought with key presses and with nothing but his own warnings to go by.
namespace HakonFight
{
using MineWalk::FArms;
using enum EVaultAttribute;
using EPhase = AVaultHakon::EPhase;

// Somebody who reaches him at level 3, which is as low as the game allows.
struct FBuild
{
	const TCHAR* Label;
	FArms Kit;
	// One for each point. Empty is the standard fighter.
	TArray<EVaultAttribute> Points;
	// Seconds before each blow that the guard goes up, in turn. A negative one never goes up.
	TArray<double> Leads = {.15};
};

class FMeeting : public MineWalk::FWalker
{
public:
	FMeeting(FAutomationTestBase& InTest, FBuild InBuild) : FWalker(InTest), Build(MoveTemp(InBuild))
	{
	}

protected:
	AVaultHakon& Foe() const
	{
		return Get<AVaultHakon>(VaultMine::Hakon);
	}
	void Arrive(FVector Place)
	{
		Ready();
		Do([this, Place] {
			Arm(Build.Kit);
			auto Record = Hero->CaptureRecord();
			Record.Experience.XP = 250;
			Record.Attributes = {};
			for (const EVaultAttribute Point : Build.Points)
				Record.Attributes = Record.Attributes.With(Point);
			Record.Health = Record.Attributes.MaxHealth();
			Record.Stamina = Record.Attributes.MaxStamina();
			Hero->RestoreRecord(Record);
			GoTo(Place);
		});
	}
	void Picture(const TCHAR* Name)
	{
		Do([this, Name] { Shoot(Name); });
	}
	void Shoot(const TCHAR* Name) const
	{
		if (FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")))
			FScreenshotRequest::RequestScreenshot(FString(TEXT("Hakon")) + Name + TEXT(".png"), false, false);
	}
	double Gap() const
	{
		return FVector::Dist2D(Foe().GetActorLocation(), Hero->GetActorLocation());
	}
	const FBuild Build;
};

// Guard the two blows, step back from the scrape, step aside from the charge, and strike while he is open.
class FDuel final : public FMeeting
{
public:
	using FMeeting::FMeeting;

private:
	void Prepare() override
	{
		Arrive({-9700, -2700, 92});
		Do([this] {
			Started = World->GetTimeSeconds();
			Weapon = UVaultInventory::FindItem(Build.Kit.Weapon);
		});
		Until(TEXT("the end of the fight"), [this] { return Fight(); }, 150);
		Do([this] {
			for (const FKey& Key : {EKeys::W, EKeys::S, EKeys::D})
				SendVaultKey(Player, Key, false);
			UE_LOG(LogTemp, Display,
			       TEXT("Hakon, %s: beaten in %.0f s after %d blows, %d of %d health lost, %d sweeps, dark "
			            "for %.0f s"),
			       Build.Label, World->GetTimeSeconds() - Started, Blows, Lost(),
			       Hero->Attributes().MaxHealth(), Sweeps, Dark);
			Test.TestTrue(FString(TEXT("Hakon is beaten by ")) + Build.Label,
			              Foe().Life->Health <= 0 && !Hero->IsDefeated());
			Test.TestTrue(TEXT("The second half is fought in the dark"), Dark > 2);
			Test.TestEqual(TEXT("XP"), Hero->Experience().XP, 250 + 160);
		});
		Pause(2.5);
		Do([this] { Test.TestFalse(TEXT("The lamps burn again"), Foe().IsDark()); });
		AskHakon();
		Reads(TEXT("We were alive"));
		Pause(1);
		Picture(TEXT("Kneels"));
		Pause(.2);
		Dismiss();
	}
	bool Fight()
	{
		const double Time = World->GetTimeSeconds();
		const auto& Man = Foe();
		if (Man.Life->Health <= 0 || Hero->IsDefeated())
			return true;
		Dark += Man.IsDark() ? Time - LastTime : 0;
		LastTime = Time;
		LookAt(Man.GetActorLocation() + FVector(0, 0, 100));
		const EPhase Now = Man.GetPhase();
		const bool bNew = Now != Was;
		Was = Now;
		if (bNew)
			Since = Time;
		const bool bBlow = Man.Warning() > 0 &&
		                   (Now == EPhase::FirstBlow || Now == EPhase::SecondBlow || Now == EPhase::Quench);
		const float Warned = Now == EPhase::FirstBlow    ? AVaultHakon::FirstWarning
		                     : Now == EPhase::SecondBlow ? AVaultHakon::SecondWarning
		                                                 : AVaultHakon::QuenchWarning;
		if (bNew)
		{
			bGuarded = false;
			bMet = false;
		}
		if (bBlow && !bMet)
		{
			bMet = true;
			Lead = Build.Leads[Blows++ % Build.Leads.Num()];
		}
		Sweeps += bNew && Now == EPhase::Scrape;
		// A person needs a quarter of a second to see what has begun.
		const bool bSeen = Time - Since > .25;
		const bool bAway = (Now == EPhase::Scrape || Now == EPhase::Sweep) && bSeen;
		const bool bAside = (Now == EPhase::Lower && Man.Warning() > .7f) || Now == EPhase::Charge;
		SendVaultKey(Player, EKeys::S, bAway && Gap() < 290);
		SendVaultKey(Player, EKeys::D, bAside);
		const double Near = FMath::Min(132., Weapon->ActionReach - 38.);
		SendVaultKey(Player, EKeys::W, !bAway && !bAside && Now != EPhase::Sweep && Gap() > Near);
		if (bBlow && !bGuarded && Lead >= 0 && Man.Warning() * Warned >= Warned - Lead)
		{
			Tap(EKeys::RightMouseButton);
			bGuarded = true;
		}
		const double Left = Now == EPhase::Recover   ? AVaultHakon::Recovery
		                    : Now == EPhase::Stagger ? AVaultHakon::Staggered
		                    : Now == EPhase::Listen  ? AVaultHakon::ListenTime
		                                             : 0;
		if (Man.IsOpen() && bSeen && Time >= FreeAt && Time + Weapon->QuickImpact < Since + Left &&
		    Gap() < Weapon->ActionReach + 15 && Hero->Stamina() >= Weapon->QuickCost + Weapon->BlockCost &&
		    !Hero->IsExhausted())
		{
			Tap(EKeys::LeftMouseButton);
			FreeAt = Time + Weapon->QuickImpact + Weapon->QuickRecovery + .02;
		}
		if (Man.IsDark() && bBlow && Man.Warning() > .5f && !bShot && Build.Kit.bShield)
		{
			bShot = true;
			Shoot(TEXT("Dark"));
		}
		return false;
	}
	const FVaultItem* Weapon = nullptr;
	double Started = 0, Since = 0, FreeAt = 0, Lead = 0, Dark = 0, LastTime = 0;
	EPhase Was = EPhase::Wait;
	int32 Blows = 0, Sweeps = 0;
	bool bGuarded = false, bMet = false, bShot = false;
};

// One attack at a time, met well or badly.
class FLesson final : public FMeeting
{
public:
	using FMeeting::FMeeting;

private:
	void Prepare() override
	{
		// Nothing but a guard, held at the right time. It stops the blows and not the sweep.
		Arrive({-9900, -3180, 92});
		Until(TEXT("the first blow"), [this] { return Watch(EPhase::FirstBlow); });
		Picture(TEXT("Raises"));
		Guard(EPhase::FirstBlow, AVaultHakon::FirstWarning);
		Until(TEXT("the second blow"), [this] { return Watch(EPhase::SecondBlow); });
		Guard(EPhase::SecondBlow, AVaultHakon::SecondWarning);
		Until(TEXT("the scrape"), [this] { return Watch(EPhase::Scrape); });
		Do([this] { Test.TestEqual(TEXT("Two guards on time cost nothing"), Lost(), 0); });
		Pause(.7);
		Picture(TEXT("Scrapes"));
		Guard(EPhase::Scrape, AVaultHakon::ScrapeWarning);
		Until(TEXT("the end of the sweep"), [this] { return Watch(EPhase::Recover); });
		Do([this] {
			Test.TestEqual(TEXT("A guard does not stop the sweep"), Lost(), AVaultHakon::Damage);
			Test.TestTrue(TEXT("The notice says why"), HUD().CombatPrompt().Contains(TEXT("Step back")));
		});

		// Stand behind a post while he runs. The post stops him.
		Arrive({-9900, -2760, 92});
		Do([this] {
			// Line up the post at -9900 -3700 behind the player.
			Foe().SetActorLocation({-9900, -2900, 0});
			GoTo({-9900, -3400, 92});
		});
		Until(TEXT("the lowered shoulder"), [this] { return Watch(EPhase::Lower); });
		Pause(.6);
		Picture(TEXT("Lowers"));
		Until(TEXT("the charge"), [this] { return Watch(EPhase::Charge); });
		Do([this] { SendVaultKey(Player, EKeys::D, true); });
		Until(TEXT("the crash"), [this] { return Foe().GetPhase() == EPhase::Stagger; });
		Do([this] {
			SendVaultKey(Player, EKeys::D, false);
			Test.TestEqual(TEXT("Stepping aside from the charge costs nothing"), Lost(), 0);
		});
		Do([this] { Watch(EPhase::Stagger); });
		Pause(.2);
		Picture(TEXT("Staggers"));

		// In the dark, somebody who stands still is lost to him.
		Arrive({-10300, -3180, 92});
		Do([this] { Foe().Life->Hit(80, 0, *Hero); });
		Until(TEXT("the lamps to go out"), [this] { return Foe().IsDark(); });
		Do([this] { Test.TestTrue(TEXT("He is out of reach as he does it"), Lost() == 0); });
		Until(TEXT("him to listen"), [this] { return Foe().GetPhase() == EPhase::Listen; }, 14);
		Do([this] { Watch(EPhase::Listen); });
		Pause(.1);
		Picture(TEXT("Listens"));
		Do([this] { Test.TestEqual(TEXT("Stillness costs nothing"), Lost(), 0); });
		// A step gives them away.
		Pause(.4);
		Until(TEXT("him to strike again"), [this] {
			Pace(Foe().GetPhase() != EPhase::FirstBlow);
			return Foe().GetPhase() == EPhase::FirstBlow;
		});

		// A retry puts back the man, his health and the lamps.
		Do([this] { Hero->RestoreSnapshot(FVaultSnapshot(Hero->LastSnapshot())); });
		Pause(.2);
		Do([this] {
			Test.TestEqual(TEXT("Whole after a retry"), Foe().Life->Health, 150);
			Test.TestTrue(TEXT("At his post after a retry"),
			              FVector::Dist(Foe().GetActorLocation(), {-9900, -3370, 0}) < 2);
			Test.TestFalse(TEXT("The lamps burn after a retry"), Foe().IsDark());
			Test.TestTrue(TEXT("Waiting after a retry"), Foe().GetPhase() == EPhase::Wait);
			Test.TestFalse(TEXT("He does not talk before he is beaten"), Foe().Offer().bAvailable);
		});

		// The doorway that he keeps out of is no place to hide.
		Arrive({-9610, -2545, 92});
		Until(TEXT("a blow into the doorway"), [this] { return Watch(EPhase::FirstBlow); }, 20);
		Until(TEXT("it to land"), [this] { return Watch(EPhase::SecondBlow); });
		Do([this] { Test.TestEqual(TEXT("Hurt in the doorway"), Lost(), AVaultHakon::Damage); });
	}
	bool Watch(EPhase Phase) const
	{
		LookAt(Foe().GetActorLocation() + FVector(0, 0, 100));
		return Foe().GetPhase() == Phase;
	}
	void Guard(EPhase Phase, float Warned)
	{
		Until(TEXT("the moment to guard"), [this, Phase, Warned] {
			Watch(Phase);
			return Foe().GetPhase() == Phase && (1 - Foe().Warning()) * Warned < .15f;
		});
		Do([this] { Tap(EKeys::RightMouseButton); });
	}
};
} // namespace HakonFight

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHakonTest, "HollowVault.Hakon",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHakonTest::RunTest(const FString&)
{
	using namespace HakonFight;
	// One guard in four is too early, and another is missing.
	const TArray<double> HalfMissed = {.15, .6, .15, -1};
	ADD_LATENT_AUTOMATION_COMMAND(FLesson(*this, {TEXT("Lesson"), {TEXT("IronSword"), true}, {}}));
	for (const FBuild& Build : TArray<FBuild>{
	         {TEXT("the standard fighter"), {TEXT("IronSword"), true}, {}},
	         {TEXT("a strong axe"), {TEXT("Axe"), false}, {Strength, Strength, Strength, Vigour}},
	         {TEXT("a tough sword and shield"),
	          {TEXT("IronSword"), true},
	          {Vigour, Vigour, Vigour, Strength},
	          HalfMissed},
	         {TEXT("a long reach"), {TEXT("ScalingBar"), false}, {Strength, Strength, Endurance, Vigour}},
	         {TEXT("a quick dagger"), {TEXT("Dagger"), false}, {Endurance, Endurance, Endurance, Vigour}}})
		ADD_LATENT_AUTOMATION_COMMAND(FDuel(*this, Build));
	return true;
}
#endif
