#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBellWarden.h"
#include "VaultHound.h"
#include "VaultInkMoth.h"
#include "VaultKeeper.h"
#include "VaultSentinel.h"
#include "VaultSheetWalk.h"
#include "VaultSiltCrab.h"
#include "VaultSkills.h"
#include "VaultWisp.h"

namespace
{
using enum EVaultAttribute;

// How a scripted fighter raises a guard: seconds before each blow in turn, then from the start again. A
// negative number is a blow that they do not try to block.
struct FHands
{
	const TCHAR* Label;
	TArray<double> Leads;
};
const FHands Steady{TEXT("perfect"), {.15}};
// Half the guards fail: one goes up too soon for a weapon, and one not at all.
const FHands Slips{TEXT("slips"), {.15, .35, .15, -1}};
const FHands Open{TEXT("never blocks"), {-1}};
// How long a person needs to see that an attack is over.
constexpr double Reaction = .25;

enum class EStyle
{
	// Strike only while the foe recovers from a blow.
	Quick,
	// The same, but start with a power strike if there is time for it.
	Power,
	// Also strike early in a foe's warning, if there is time to block afterwards.
	Press,
	PressPower
};
struct FPlan
{
	const TCHAR* Label;
	// One point at a time: two at creation, then one at level 2 and one at level 3.
	TArray<EVaultAttribute> Points;
	FName Skill;
	EStyle Style = EStyle::Quick;
	const TCHAR* Weapon = TEXT("IronSword");
	// A point of Vigour also heals every wound. Without this it only raises the maximum, and the wounds stay,
	// to show what each half is worth.
	bool bRefill = true;
};

// Plays the four fights of the direct route in the real rooms, by the player's own keys. RouteDirect walks
// the way between them.
class FBarrowFights final : public VaultSaved::FSheetWalk
{
public:
	// A survey only reports, because a build in it may lose.
	FBarrowFights(FAutomationTestBase& InTest, TArray<FPlan> InPlans, bool bInSurvey)
	    : FSheetWalk(InTest), Plans(MoveTemp(InPlans)), bSurvey(bInSurvey)
	{
	}

private:
	struct FPost
	{
		const TCHAR* Source;
		FVector Entrance;
	};
	inline static const FPost Posts[] = {{TEXT("Cistern.Hound"), {3500, 0, 96}},
	                                     {TEXT("Registry.InkMoth"), {4250, -2790, 96}},
	                                     {TEXT("Bridge.Sentinel"), {6080, 0, 216}},
	                                     {TEXT("Keeper"), {7500, 0, 96}}};
	const FPlan& Plan() const
	{
		return Plans[Run / Ways()];
	}
	int32 Ways() const
	{
		return bSurvey ? 3 : 2;
	}
	const FHands& Hands() const
	{
		const int32 Way = Run % Ways();
		return Way == 0 ? Steady : Way == 1 ? Slips : Open;
	}
	FString Who() const
	{
		return FString::Printf(TEXT("%s, %s"), Plan().Label, Hands().Label);
	}
	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			Wait(1);
			return false;
		case 1:
			Untouched = Hero->LastSnapshot();
			return false;
		case 2: {
			Hero->RestoreSnapshot(FVaultSnapshot(Untouched));
			auto Record = Armed(Plan().Weapon);
			Record.Class = TEXT("Fighter");
			Record.Pack.Owned.Add({TEXT("Test.Tonic"), TEXT("Potion")});
			Spent = 0;
			while (Spent < FMath::Min(2, Plan().Points.Num()))
				Record.Attributes = Record.Attributes.With(Plan().Points[Spent++]);
			Record.Health = Record.Attributes.MaxHealth();
			Record.Stamina = Record.Attributes.MaxStamina();
			Hero->RestoreRecord(Record);
			Post = Blows = Caught = Wounds = Tonics = Healed = 0;
			Effort = Seconds = Rested = 0;
			bStalled = bSpending = false;
			return false;
		}
		case 3:
			SolveMural();
			return false;
		// Before each fight. A level brings its points, and nobody walks on tired.
		case 4:
			if (bSpending)
				CountRefill();
			if (!Plan().Points.IsEmpty() && Hero->Experience().Pending > 0)
			{
				bSpending = true;
				WoundsBefore = Hero->Attributes().MaxHealth() - Hero->Health();
				TiredBefore = Hero->Attributes().MaxStamina() - Hero->Stamina();
				PressPoint(static_cast<int32>(Plan().Points[Spent++]));
				Stage = 4;
			}
			else if (!Plan().Skill.IsNone() && !Hero->HasLearned(Plan().Skill))
			{
				PressPoint(UE_ARRAY_COUNT(VaultAttributeRows) +
				           UVaultSkills::All().IndexOfByPredicate(
				               [this](const FVaultSkill& It) { return It.Id == Plan().Skill; }));
				Stage = 4;
			}
			return false;
		case 5:
			if (Hero->Health() + TonicHealing() <= Hero->Attributes().MaxHealth() &&
			    Carried(TEXT("Potion")) > 0)
			{
				Press({EKeys::Tab, EKeys::Down, EKeys::E, EKeys::Tab});
				++Tonics;
			}
			return false;
		case 6:
			if (Hero->Stamina() < Hero->Attributes().MaxStamina())
			{
				--Stage;
				return false;
			}
			GoTo(Posts[Post].Entrance);
			Begin();
			return false;
		case 7:
			if (!Fight())
			{
				--Stage;
				return false;
			}
			Release();
			if (Hero->IsDefeated())
				break;
			Wait(1);
			if (++Post < UE_ARRAY_COUNT(Posts))
				Stage = 4;
			return false;
		default:
			break;
		}
		Finish();
		Stage = 2;
		return ++Run >= Plans.Num() * Ways();
	}
	// What the point did besides raising a maximum.
	void CountRefill()
	{
		bSpending = false;
		if (!Plan().bRefill)
		{
			auto Record = Hero->CaptureRecord();
			Record.Health = Record.Attributes.MaxHealth() - WoundsBefore;
			Hero->RestoreRecord(Record);
		}
		Healed += WoundsBefore - (Hero->Attributes().MaxHealth() - Hero->Health());
		if (Plan().Points[Spent - 1] == Endurance)
			Rested += TiredBefore - (Hero->Attributes().MaxStamina() - Hero->Stamina());
	}
	static int32 TonicHealing()
	{
		const auto* Tonic = UVaultInventory::FindItem(TEXT("Potion"));
		return Tonic ? Tonic->Healing : 0;
	}
	void PressPoint(int32 Row)
	{
		Press({EKeys::C});
		for (int32 Down = 0; Down < Row; ++Down)
			Press({EKeys::Down});
		Press({EKeys::Enter, EKeys::Down, EKeys::Enter, EKeys::C});
	}
	void Finish()
	{
		const bool bWon = Post == UE_ARRAY_COUNT(Posts) && !Hero->IsDefeated() && !bStalled;
		UE_LOG(
		    LogTemp, Display,
		    TEXT("BalanceRoute | %s | %d | %s | %s | %s | %d of %d | %d | %d | %d | %.0f | %d of %d | %.0f | "
		         "%.0f s |"),
		    Plan().Weapon, static_cast<int32>(Plan().Style), Plan().Label, Hands().Label,
		    bWon ? TEXT("yes") : *FString::Printf(TEXT("fell at %d"), Post), Caught, Blows, Wounds,
		    Tonics * TonicHealing(), Healed, Rested, Hero->Health(), Hero->Attributes().MaxHealth(), Effort,
		    Seconds);
		if (!bSurvey)
			Test.TestTrue(TEXT("The Barrow can be won by ") + Who(), bWon);
		if (!bWon || bSurvey)
			return;
		Test.TestEqual(TEXT("The direct route gives 300 XP to ") + Who(), Hero->Experience().XP, 300);
		if (&Hands() == &Steady)
			Test.TestEqual(TEXT("Perfect blocks stop every blow for ") + Who(), Wounds, 0);
		// Every source of health is on the table, so none can hide in the health that is left.
		Test.TestEqual(TEXT("Damage, tonics and points explain the health left to ") + Who(), Hero->Health(),
		               Hero->Attributes().MaxHealth() - Wounds + Tonics * TonicHealing() + Healed);
		if (!Plan().bRefill || !Plan().Points.Contains(Vigour))
			Test.TestEqual(TEXT("No point heals ") + Who(), Healed, 0);
	}

	// One fight. A foe's blow, blocked or not, opens it. The fighter strikes only while it recovers, and
	// keeps enough stamina for the next block.
	void Begin()
	{
		Foe = nullptr;
		for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
			if (auto* Life = Actor->FindComponentByClass<UVaultVitality>();
			    Life && Life->RewardSource == Posts[Post].Source)
				Foe = Life;
		Started = World->GetTimeSeconds();
		FirstBlow = OpenUntil = BusyUntil = ReleaseAt = 0;
		bThreat = bGuarded = bAmbush = false;
		Health = Hero->Health();
		Stamina = Hero->Stamina();
		FightBlows = FightCaught = FightWounds = 0;
		FightEffort = 0;
	}
	// Whether an attack is coming that the player can see, and how long it takes from its first sign.
	bool Threatens(const AActor& It, double Distance, double& Contact, double& Rest) const
	{
		if (const auto* Hound = Cast<AVaultHound>(&It))
		{
			Contact = AVaultHound::WarningTime - AVaultHound::SecondStroke +
			          FMath::Max(0., Distance - AVaultHound::BiteReach) / AVaultHound::SpringSpeed;
			Rest = AVaultHound::Recovery;
			return Hound->SecondScrape() > 0 || Hound->Snarl() > 0;
		}
		if (const auto* Moth = Cast<AVaultInkMoth>(&It))
		{
			Contact = AVaultInkMoth::MarkTime + AVaultInkMoth::DiveTime;
			Rest = AVaultInkMoth::LandedTime;
			return Moth->InkSpread() > 0;
		}
		if (const auto* Sentinel = Cast<AVaultSentinel>(&It))
		{
			Contact = AVaultSentinel::WarningTime;
			Rest = AVaultSentinel::Recovery;
			return Sentinel->RaiseFraction() > 0 || Sentinel->Downswing() > 0;
		}
		const auto* Keeper = Cast<AVaultKeeper>(&It);
		Contact = Keeper ? Keeper->Form.Warning : 0;
		Rest = AVaultKeeper::Recovery;
		return Keeper && (Keeper->RaiseFraction() > 0 || Keeper->Downswing() > 0);
	}
	bool Fight()
	{
		const double Now = World->GetTimeSeconds();
		auto* Life = Foe.Get();
		if (!Test.TestTrue(TEXT("A foe to fight for ") + Who(), Life != nullptr) || !Life)
			return true;
		Count();
		const auto* Weapon = UVaultInventory::FindItem(Plan().Weapon);
		if (Life->Health <= 0 || Hero->IsDefeated() || Now - Started > 60 || !Weapon)
		{
			const double Took = FirstBlow > 0 ? Now - FirstBlow : 0;
			UE_LOG(LogTemp, Display,
			       TEXT("BalanceFight | %s | %s | %s | left %d | blows %d | blocked %d | wounds %d | stamina "
			            "%.0f | %.1f s |"),
			       Plan().Label, Hands().Label, *Life->Label, Life->Health, FightBlows, FightCaught,
			       FightWounds, FightEffort, Took);
			Blows += FightBlows;
			Caught += FightCaught;
			Wounds += FightWounds;
			Effort += FightEffort;
			Seconds += Took;
			bStalled |= Life->Health > 0;
			if (!bSurvey)
				Test.TestTrue(Life->Label + TEXT(" falls within a minute to ") + Who(),
				              Life->Health <= 0 || Hero->IsDefeated());
			return true;
		}
		const AActor& Enemy = *Life->GetOwner();
		LookAt(Enemy.GetActorLocation());
		const double Distance = FVector::Dist2D(Enemy.GetActorLocation(), Hero->GetActorLocation());
		const bool bLow = Enemy.IsA<AVaultHound>();
		const double Near = FMath::Min(130., static_cast<double>(Weapon->ActionReach) - (bLow ? 60 : 40));
		// The moth comes to the player.
		SendVaultKey(Player, EKeys::W, Distance > Near && !Enemy.IsA<AVaultInkMoth>());

		double Contact = 0, Rest = 0;
		const bool bWasThreat = bThreat;
		bThreat = Threatens(Enemy, Distance, Contact, Rest);
		if (bThreat && !bWasThreat)
		{
			CueAt = Now;
			Lead = Hands().Leads[(Blows + FightBlows) % Hands().Leads.Num()];
			++FightBlows;
			bGuarded = false;
			if (FirstBlow <= 0)
				FirstBlow = Now;
		}
		if (bThreat && !bGuarded && Lead >= 0 && Now >= CueAt + Contact - Lead)
		{
			Tap(EKeys::RightMouseButton);
			bGuarded = true;
		}
		if (bWasThreat && !bThreat)
		{
			OpenUntil = Now + Rest;
			BusyUntil = FMath::Max(BusyUntil, Now + Reaction);
		}

		const FVaultBuild Build = Hero->Build();
		const int32 Stagger = Build.PowerStagger(*Weapon);
		const bool bBreaks = Enemy.IsA<AVaultSentinel>() && Stagger >= FVaultItem::BreaksShield;
		// Hold a strike ready and let it go once the keeper's attack is plain to see.
		const bool bStops = Enemy.IsA<AVaultKeeper>() && Stagger >= FVaultItem::StopsAttack;
		if (ReleaseAt > 0)
		{
			// Hold a charged strike until the foe is in reach.
			if (Now >= ReleaseAt && Distance < Weapon->ActionReach - 15 &&
			    (!bAmbush || (bThreat && Now >= CueAt + Reaction)))
			{
				bAmbush = false;
				SendVaultKey(Player, EKeys::LeftMouseButton, false);
				BusyUntil = Now + Weapon->PowerImpact + Weapon->PowerRecovery + .02;
				ReleaseAt = 0;
				if (bBreaks && OpenUntil < Now)
					OpenUntil = Now + Weapon->PowerImpact + Rest;
			}
			return false;
		}
		if (Now < BusyUntil)
			return false;
		const double Charge = Build.ChargeMs(*Weapon) / 1000. + .02;
		auto Affords = [&](float Cost, int32 Damage) {
			return Hero->Stamina() >= Cost + (Life->Health <= Damage ? 0 : Weapon->BlockCost) &&
			       !Hero->IsExhausted();
		};
		const int32 QuickDamage = Build.Attributes.QuickDamage(*Weapon);
		const int32 PowerDamage = Build.Attributes.PowerDamage(*Weapon);
		if ((bBreaks || bStops) && Now >= OpenUntil &&
		    Affords(Weapon->PowerCost, Build.ForcedDamage(*Weapon)) && !bThreat)
		{
			bAmbush = bStops;
			SendVaultKey(Player, EKeys::LeftMouseButton, true);
			ReleaseAt = Now + Charge;
		}
		else if (Distance < Weapon->ActionReach + 20)
		{
			// A keeper can be struck at any time. The shield and the height of the others leave no choice.
			const bool bPress = Plan().Style >= EStyle::Press && Enemy.IsA<AVaultKeeper>();
			const double Until = bPress && bThreat ? CueAt + Contact - Lead - .05 : OpenUntil;
			auto Fits = [&](double Wait, double Impact, double Recovery) {
				return bPress && bThreat ? Now + Wait + Impact + Recovery < Until && !bGuarded
				                         : Now + Wait + Impact < Until;
			};
			if ((Plan().Style == EStyle::Power || Plan().Style == EStyle::PressPower) &&
			    Life->Health > QuickDamage && Affords(Weapon->PowerCost, PowerDamage) &&
			    Fits(Charge, Weapon->PowerImpact, Weapon->PowerRecovery))
			{
				SendVaultKey(Player, EKeys::LeftMouseButton, true);
				ReleaseAt = Now + Charge;
			}
			else if (Affords(Weapon->QuickCost, QuickDamage) &&
			         Fits(0, Weapon->QuickImpact, Weapon->QuickRecovery))
			{
				Tap(EKeys::LeftMouseButton);
				BusyUntil = Now + Weapon->QuickImpact + Weapon->QuickRecovery + .02;
			}
		}
		return false;
	}
	void Count()
	{
		if (Hero->Health() < Health)
			FightWounds += Health - Hero->Health();
		Health = Hero->Health();
		if (Hero->Stamina() < Stamina)
			FightEffort += Stamina - Hero->Stamina();
		Stamina = Hero->Stamina();
		const bool bBlocked = HUD().CombatPrompt().StartsWith(TEXT("Blocked"));
		if (bBlocked && !bWasBlocked)
			++FightCaught;
		bWasBlocked = bBlocked;
	}
	void Release()
	{
		SendVaultKey(Player, EKeys::W, false);
		SendVaultKey(Player, EKeys::LeftMouseButton, false);
		Player->SetControlRotation(FRotator::ZeroRotator);
	}

	TArray<FPlan> Plans;
	const bool bSurvey;
	FVaultSnapshot Untouched;
	int32 Run = 0, Post = 0, Spent = 0;
	// Healed and Rested are the health and stamina that points gave back.
	int32 Blows = 0, Caught = 0, Wounds = 0, Tonics = 0, Healed = 0, WoundsBefore = 0;
	float Effort = 0, Rested = 0, TiredBefore = 0;
	double Seconds = 0;
	TWeakObjectPtr<UVaultVitality> Foe;
	double Started = 0, FirstBlow = 0, CueAt = 0, OpenUntil = 0, BusyUntil = 0, ReleaseAt = 0, Lead = 0;
	bool bStalled = false, bSpending = false, bAmbush = false, bThreat = false, bGuarded = false,
	     bWasBlocked = false;
	int32 Health = 0, FightBlows = 0, FightCaught = 0, FightWounds = 0;
	float Stamina = 0, FightEffort = 0;
};

// One change at a time, for docs/combat.md. Run it with Game.ps1 -SurveyBuilds.
TArray<FPlan> Survey()
{
	const TArray<EVaultAttribute> Strong{Strength, Strength, Strength, Strength},
	    Hardy{Vigour, Vigour, Vigour, Vigour}, Tireless{Endurance, Endurance, Endurance, Endurance};
	TArray<FPlan> Plans;
	for (const TCHAR* Weapon : {TEXT("IronSword"), TEXT("Dagger"), TEXT("Axe")})
		for (const EStyle Style : {EStyle::Quick, EStyle::Power, EStyle::Press, EStyle::PressPower})
		{
			Plans.Append({{TEXT("Nothing"), {}, NAME_None, Style, Weapon},
			              {TEXT("4 Strength"), Strong, NAME_None, Style, Weapon},
			              {TEXT("4 Vigour"), Hardy, NAME_None, Style, Weapon},
			              {TEXT("4 Vigour, no healing"), Hardy, NAME_None, Style, Weapon, false},
			              {TEXT("4 Endurance"), Tireless, NAME_None, Style, Weapon}});
			for (const auto& Skill : UVaultSkills::All())
				Plans.Add({*Skill.Label, {}, Skill.Id, Style, Weapon});
		}
	return Plans;
}
TArray<FPlan> Builds()
{
	return {{TEXT("Standard fighter"), {}, NAME_None},
	        {TEXT("Shieldbreaker"), {Strength, Strength, Strength, Strength}, TEXT("Breaker")},
	        {TEXT("Duellist"), {Vigour, Vigour, Vigour, Vigour}, TEXT("Riposte")},
	        {TEXT("Heavy hitter"),
	         {Endurance, Endurance, Endurance, Endurance},
	         TEXT("HeavyHand"),
	         EStyle::Power},
	        // The healing must not decide whether the Duellist lives.
	        {TEXT("Duellist, no healing"),
	         {Vigour, Vigour, Vigour, Vigour},
	         TEXT("Riposte"),
	         EStyle::Quick,
	         TEXT("IronSword"),
	         false}};
}

// The same builds with the gear that suits them, for the table. All of it lies on the way.
struct FKit
{
	FPlan Plan;
	const TCHAR* Weapon;
	const TCHAR* Guard;
	// The axe is the prize of the armoury, so whoever wants it fights the guard there with the sword.
	bool bWing;
};
TArray<FKit> Kits()
{
	const auto Plans = Builds();
	return {{Plans[0], TEXT("IronSword"), nullptr, false},
	        {Plans[1], TEXT("Axe"), nullptr, true},
	        {Plans[2], TEXT("Dagger"), TEXT("Shield"), false},
	        {Plans[3], TEXT("IronSword"), nullptr, false}};
}
struct FMeeting
{
	const TCHAR* Source;
	// The fights that have to come before it.
	TArray<const TCHAR*> After;
};
const TCHAR* const ForgeSentinel = TEXT("Armoury.Sentinel");
TArray<FMeeting> Meetings()
{
	const TCHAR* const Hound = TEXT("Cistern.Hound");
	const TCHAR* const Moth = TEXT("Registry.InkMoth");
	const TCHAR* const Bridge = TEXT("Bridge.Sentinel");
	return {{Hound, {}},
	        {ForgeSentinel, {Hound}},
	        {TEXT("Chapel.Wisp"), {Hound, ForgeSentinel}},
	        {TEXT("FloodedLock.Crab"), {Hound}},
	        {Moth, {Hound}},
	        {TEXT("Belfry.Warden"), {Hound, Moth}},
	        {Bridge, {Hound, Moth}},
	        {TEXT("Keeper"), {Hound, Moth, Bridge}}};
}
int32 BlowOf(const AActor& Foe)
{
	if (const auto* Keeper = Cast<AVaultKeeper>(&Foe))
		return Keeper->Form.Damage;
	return Foe.IsA<AVaultHound>()        ? AVaultHound::Damage
	       : Foe.IsA<AVaultSentinel>()   ? AVaultSentinel::Damage
	       : Foe.IsA<AVaultWisp>()       ? AVaultWisp::Damage
	       : Foe.IsA<AVaultSiltCrab>()   ? AVaultSiltCrab::Damage
	       : Foe.IsA<AVaultInkMoth>()    ? AVaultInkMoth::Damage
	       : Foe.IsA<AVaultBellWarden>() ? AVaultBellWarden::Damage
	                                     : 0;
}
// What the plan comes to with this much XP.
FVaultBuild BuildAt(const FPlan& Plan, int32 XP)
{
	FVaultExperience Earned;
	Earned.Gain(XP);
	FVaultBuild Build;
	const int32 Points = FMath::Min(2 + Earned.AttributePoints(), Plan.Points.Num());
	for (int32 At = 0; At < Points; ++At)
		Build = Build.With(Plan.Points[At]);
	return Plan.Skill.IsNone() || Earned.SkillPoints() < 1 ? Build : Build.With(Plan.Skill);
}
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBalanceTableTest, "HollowVault.BalanceTable",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FBalanceTableTest::RunTest(const FString&)
{
	auto* World = GEngine->GetCurrentPlayWorld();
	if (!TestNotNull(TEXT("Playable world"), World) || !World)
		return false;
	TMap<FName, const UVaultVitality*> Foes;
	for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
		if (const auto* Life = Actor->FindComponentByClass<UVaultVitality>())
			Foes.Add(Life->RewardSource, Life);

	// docs/combat.md holds the expected rows, as for HollowVault.Attributes. Copy them from the log.
	FString Path, Guide;
	FParse::Value(FCommandLine::Get(), TEXT("-CombatGuide="), Path, false);
	TestTrue(TEXT("Read docs/combat.md"),
	         FFileHelper::LoadFileToString(Guide, *Path, FFileHelper::EHashOptions::None, FILEREAD_Silent));
	auto Expect = [&](const FString& Row) {
		UE_LOG(LogTemp, Display, TEXT("BalanceTable %s"), *Row);
		TestTrue(TEXT("docs/combat.md has the row ") + Row, Guide.Contains(Row, ESearchCase::CaseSensitive));
	};
	auto Strikes = [](int32 Health, int32 Damage, float Cost) {
		const int32 Count = FMath::DivideAndRoundUp(Health, FMath::Max(1, Damage));
		return FString::Printf(TEXT("%d (%.0f)"), Count, Count * Cost);
	};
	for (const FKit& Kit : Kits())
	{
		for (const FMeeting& Meeting : Meetings())
		{
			const auto* Foe = Foes.FindRef(Meeting.Source);
			if (!TestTrue(FString(TEXT("The barrow has ")) + Meeting.Source, Foe != nullptr) || !Foe)
				return false;
			// The mural comes first and gives 100.
			int32 XP = 100;
			TArray<const TCHAR*> Before = Meeting.After;
			if (Kit.bWing && Meeting.Source != ForgeSentinel && !Before.IsEmpty())
				Before.AddUnique(ForgeSentinel);
			for (const TCHAR* Earlier : Before)
				if (const auto* Won = Foes.FindRef(Earlier))
					XP += Won->RewardXP;
			const FVaultBuild Build = BuildAt(Kit.Plan, XP);
			const bool bFound = !Kit.bWing || Before.Contains(ForgeSentinel);
			const auto* Weapon = UVaultInventory::FindItem(bFound ? Kit.Weapon : TEXT("IronSword"));
			if (!TestTrue(TEXT("The weapon is in the game"), Weapon != nullptr) || !Weapon)
				return false;
			const int32 Damage = BlowOf(*Foe->GetOwner());
			TestTrue(Foe->Label + TEXT(" does damage"), Damage > 0);
			const int32 Riposte = Build.RiposteDamage(*Weapon);
			Expect(FString::Printf(
			    TEXT("| %s | %s, %d health | %s | %s | %s | %s | %d (%d) |"), Kit.Plan.Label,
			    Meeting.Source == ForgeSentinel ? TEXT("Armoury sentinel") : *Foe->Label, Foe->MaxHealth(),
			    *Weapon->Label,
			    *Strikes(Foe->MaxHealth(), Build.Attributes.QuickDamage(*Weapon), Weapon->QuickCost),
			    *Strikes(Foe->MaxHealth(), Build.Attributes.PowerDamage(*Weapon), Weapon->PowerCost),
			    Riposte > 0 ? *Strikes(Foe->MaxHealth(), Riposte, Weapon->QuickCost) : TEXT("–"),
			    (Build.Attributes.MaxHealth() - 1) / FMath::Max(1, Damage), Damage));
		}
		// The whole character at level 3, as at the keeper.
		const FVaultBuild Build = BuildAt(Kit.Plan, 200);
		const auto* Weapon = UVaultInventory::FindItem(Kit.Weapon);
		const auto* Guard = Kit.Guard ? UVaultInventory::FindItem(Kit.Guard) : Weapon;
		if (!TestTrue(TEXT("The gear is in the game"), Weapon && Guard) || !Weapon || !Guard)
			return false;
		Expect(FString::Printf(TEXT("| %s | %s | %d | %d | %.0f | %d ms | %d ms | %d |"), Kit.Plan.Label,
		                       *(Kit.Guard ? Weapon->Label + TEXT(", ") + Guard->Label : Weapon->Label),
		                       Build.Attributes.MaxHealth(), Build.Attributes.MaxStamina(),
		                       Guard->BlockCost - Build.BlockRefund(*Guard), Build.GuardMs(*Guard),
		                       Build.ChargeMs(*Weapon), Build.Recovery()));
	}

	// Breaker with the axe stops a foe that is about to attack. That must never go on for a whole fight, so
	// each of the three has to fall to the strike after the first that stops it.
	const auto* Axe = UVaultInventory::FindItem(TEXT("Axe"));
	if (!TestTrue(TEXT("The axe is in the game"), Axe != nullptr) || !Axe)
		return false;
	for (const TCHAR* Source : {TEXT("Cistern.Hound"), TEXT("FloodedLock.Crab"), TEXT("Keeper")})
		if (const auto* Foe = Foes.FindRef(Source))
			TestTrue(Foe->Label + TEXT(" can be stopped only once"),
			         FMath::DivideAndRoundUp(Foe->MaxHealth(), FVaultAttributes().PowerDamage(*Axe)) <= 2);
	return !HasAnyErrors();
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBalanceRouteTest, "HollowVault.BalanceRoute",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FBalanceRouteTest::RunTest(const FString&)
{
	const bool bSurvey = FParse::Param(FCommandLine::Get(), TEXT("SurveyBuilds"));
	ADD_LATENT_AUTOMATION_COMMAND(FBarrowFights(*this, bSurvey ? Survey() : Builds(), bSurvey));
	return true;
}
#endif
