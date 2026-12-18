#if WITH_DEV_AUTOMATION_TESTS
#include "AudioMixerBlueprintLibrary.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "VaultCamp.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "VaultTestInput.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"
#include "VaultFrameTimes.h"
#include "VaultTake.h"
#include "VaultWalkSteps.h"
#include "VaultWalk.h"

namespace
{
enum class EWalk
{
	Square,
	Arch,
	Descent,
	Climb
};

class FWalkBarrow final : public IAutomationLatentCommand
{
public:
	FWalkBarrow(FAutomationTestBase& InTest, EWalk InLeg) : Test(InTest), Leg(InLeg)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		if (!Player || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing explorer"));
			return true;
		}
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		const bool bReturn = Leg == EWalk::Climb;
		if (!Deadline)
		{
			if (bCapture && (Leg == EWalk::Square || bReturn))
				UAudioMixerBlueprintLibrary::StartRecordingOutput(World, 60);
			if (Leg == EWalk::Square)
				Test.TestTrue(TEXT("Start on the high approach to Hollowmere"), Eye.X < -3500 && Eye.Z > 440);
			Player->SetControlRotation({0, bReturn ? 180. : 0., 0});
			Deadline = World->TimeSeconds + 60;
			SendVaultKey(Player, EKeys::W, true);
		}
		Frames.Sample(Eye.X < -1200 ? 0 : bReturn ? 2 : 1);
		if (bCapture && Eye.X >= -3800 && Eye.X <= 100 && World->TimeSeconds >= NextFrame)
		{
			FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("%s%03d.png"),
			                                                      Leg == EWalk::Square ? TEXT("Road")
			                                                      : Leg == EWalk::Arch ? TEXT("Arch")
			                                                      : bReturn            ? TEXT("Climb")
			                                                                           : TEXT("Descent"),
			                                                      Frame++),
			                                      false, false);
			NextFrame = World->TimeSeconds + .25;
		}
		if (bReview)
		{
			auto View = [&](double X, const TCHAR* Name) {
				if (!Taken.Contains(Name) && (bReturn ? Eye.X < X : Eye.X > X))
				{
					FScreenshotRequest::RequestScreenshot(Name, false, false);
					Taken.Add(Name);
				}
			};
			if (bReturn)
			{
				View(-580, TEXT("Climb.png"));
				View(-1430, TEXT("Home.png"));
			}
			else if (Leg == EWalk::Square)
			{
				View(-3950, TEXT("Hollowmere.png"));
				View(-3170, TEXT("Square.png"));
			}
			else if (Leg == EWalk::Arch)
				View(-1830, TEXT("Barrow.png"));
			else
				View(-730, TEXT("Descent.png"));
		}
		const double Goal = Leg == EWalk::Descent ? -12 : Leg == EWalk::Arch ? -1350 : -2700;
		if ((bReturn ? Eye.X > Goal : Eye.X < Goal) && World->TimeSeconds < Deadline)
			return false;
		SendVaultKey(Player, EKeys::W, false);
		if (bCapture && (bReturn || Leg == EWalk::Descent))
			UAudioMixerBlueprintLibrary::StopRecordingOutput(
			    World, EAudioRecordingExportType::WavFile,
			    bReturn ? TEXT("VillageClimb") : TEXT("VillageApproach"), TEXT(""));
		Test.TestTrue(
		    *FString::Printf(TEXT("Walk between the square and Runa's camp at %s"), *Eye.ToString()),
		    FMath::Abs(Eye.X - Goal) < 40 && (Leg == EWalk::Descent ? Eye.Z < 170 : Eye.Z > 440));
		Frames.Report(Test, TEXT("HollowmereFrame"));
		return true;
	}

private:
	FAutomationTestBase& Test;
	EWalk Leg;
	const bool bCapture = FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp"));
	const bool bReview = bCapture || FParse::Param(FCommandLine::Get(), TEXT("ReviewViews"));
	FVaultFrameTimes Frames;
	TSet<FString> Taken;
	double Deadline = 0;
	double NextFrame = 0;
	int Frame = 0;
};

class FCheckStores final : public IAutomationLatentCommand
{
public:
	explicit FCheckStores(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		if (!Test.TestNotNull(TEXT("Camp world"), World))
			return true;
		int CampPails = 0, WellPails = 0;
		for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
		{
			TInlineComponentArray<UStaticMeshComponent*> Props(*Actor);
			for (auto* Prop : Props)
			{
				const UStaticMesh* Mesh = Prop->GetStaticMesh();
				if (!Mesh || Mesh->GetName() != TEXT("Bucket"))
					continue;
				Test.TestEqual(TEXT("Approved loose pail"), Mesh->GetPathName(),
				               FString(TEXT("/FierceAssets/Containers/Bucket.Bucket")));
				Test.TestFalse(TEXT("Loose pail leaves collision to guards"), Prop->IsCollisionEnabled());
				const auto& Pose = Prop->GetComponentTransform();
				if (Pose.Equals(FTransform(FRotator(0, 37, 0), FVector(974, -287, 0)), .01))
					++CampPails;
				if (Pose.Equals(FTransform(FRotator(0, -21, 0), FVector(-2551, 209, 302), FVector(.87)), .01))
					++WellPails;
			}
		}
		Test.TestEqual(TEXT("One loose pail beside the fire"), CampPails, 1);
		Test.TestEqual(TEXT("One loose pail beside the well"), WellPails, 1);
		int Crates = 0, Lamps = 0;
		for (TActorIterator<AVaultCamp> Camp(World); Camp; ++Camp)
		{
			TInlineComponentArray<UStaticMeshComponent*> Props(*Camp);
			for (auto* Prop : Props)
			{
				const UStaticMesh* Mesh = Prop->GetStaticMesh();
				if (!Mesh)
					continue;
				if (Mesh->GetName() == TEXT("Lantern") &&
				    Prop->GetComponentLocation().Equals({1045, -323, 30}, .01))
					++Lamps;
				if (!Prop->GetComponentLocation().Equals({1030, -320, 0}, .01))
					continue;
				++Crates;
				Test.TestEqual(TEXT("Selected crate at the fire"), Mesh->GetPathName(),
				               FString(TEXT("/FierceAssets/Containers/Coffer.Coffer")));
				Test.TestTrue(TEXT("Seated without scaling or extra collision"),
				              Prop->GetComponentRotation().Equals({0, -13, 0}, .01) &&
				                  Prop->GetComponentScale().Equals(FVector::OneVector) &&
				                  FMath::Abs(Prop->Bounds.GetBox().Min.Z) < .1 &&
				                  !Prop->IsCollisionEnabled());
			}
		}
		Test.TestEqual(TEXT("One crate on the floor"), Crates, 1);
		Test.TestEqual(TEXT("One lamp at the 30 cm bearing plane"), Lamps, 1);
		// Sample the top outside the lantern guard, then through the exposed end.
		auto Trace = [&](FVector From, FVector To, FVector Expected) {
			FHitResult Hit;
			Test.TestTrue(TEXT("Visibility stops on the original crate guard"),
			              World->LineTraceSingleByChannel(Hit, From, To, ECC_Visibility) &&
			                  Hit.ImpactPoint.Equals(Expected, .1));
		};
		Trace({1015, -317, 90}, {1015, -317, 0}, {1015, -317, 30});
		const FVector Centre(1030, -320, 15), Axis = FRotator(0, -13, 0).Vector();
		Trace(Centre + Axis * 80, Centre, Centre + Axis * 35);
		return true;
	}

private:
	FAutomationTestBase& Test;
};

class FVisitFire final : public IAutomationLatentCommand
{
public:
	explicit FVisitFire(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		if (!Player || !Player->GetPawn())
		{
			Test.AddError(TEXT("Missing player"));
			return true;
		}
		// Sample moving views as well as the three landmarks for exposure and clipping review.
		if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp")) && World->TimeSeconds >= NextFrame &&
		    World->TimeSeconds < Next - .05)
		{
			FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Walk%03d.png"), Frame++), false,
			                                      false);
			NextFrame = World->TimeSeconds + .25;
		}
		Take.Sample(Player);
		Frames.Sample(Stage);
		if (World->TimeSeconds < Next)
			return false;
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp")) ||
			    FParse::Param(FCommandLine::Get(), TEXT("ReviewViews")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		Next = World->TimeSeconds;
		switch (Stage++)
		{
		case 0:
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp")))
				UAudioMixerBlueprintLibrary::StartRecordingOutput(World, 25);
			Next += 2;
			break;
		case 1:
			Capture(TEXT("Arrival.png"));
			Key(EKeys::W, true);
			Next += 3.08;
			break;
		case 2:
			Key(EKeys::W, false);
			Player->SetControlRotation({-26, -90, 0});
			Next += 1;
			break;
		case 3:
			Test.AddInfo(FString::Printf(TEXT("Hearth.png %s %s"), *Eye.ToString(), *Look.ToString()));
			Capture(TEXT("Hearth.png"));
			Take.Begin(TEXT("Hearth"), 9);
			Key(EKeys::W, true);
			Next += 1;
			break;
		case 4:
			Key(EKeys::W, false);
			Test.AddInfo(Eye.ToString());
			Test.TestTrue(TEXT("Walk up to the fire and stop outside the burning logs"),
			              Eye.Y < -60 && Eye.Y > -140 && Eye.Z < 165);
			Capture(TEXT("Near.png"));
			// Hold through two cycles of the slowest sparks for the optional hearth take.
			Next += Take.Recording() ? 8 : 1;
			break;
		case 5:
			Key(EKeys::S, true);
			Next += .38;
			break;
		case 6:
			Key(EKeys::S, false);
			Player->SetControlRotation({5, 0, 0});
			Next += 2;
			break;
		case 7:
			Key(EKeys::W, true);
			Next += 1.4;
			break;
		case 8:
			Key(EKeys::W, false);
			Capture(TEXT("Exit.png"));
			Test.TestTrue(TEXT("Back away and continue to the exit"), Eye.X > 1100);
			Next += 2;
			break;
		case 9:
			Key(EKeys::S, true);
			Next += 1.4;
			break;
		case 10:
			Key(EKeys::S, false);
			Next += 2;
			break;
		case 11:
			Player->SetControlRotation({0, 180, 0});
			Next += 2;
			break;
		case 12:
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureCamp")))
				UAudioMixerBlueprintLibrary::StopRecordingOutput(World, EAudioRecordingExportType::WavFile,
				                                                 TEXT("CampWalk"), TEXT(""));
			Next += 1;
			break;
		default:
			Frames.Report(Test);
			return true;
		}
		return false;
	}

private:
	FVaultFrameTimes Frames;
	FVaultTake Take;
	FAutomationTestBase& Test;
	int Stage = 0;
	double Next = 0;
	double NextFrame = 0;
	int Frame = 0;
};
} // namespace
void VaultWalk::QueueDescent(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkBarrow(Test, EWalk::Square));
	QueueFirstSword(Test);
	QueuePassage(Test);
}

void VaultWalk::QueuePassage(FAutomationTestBase& Test)
{
	ADD_LATENT_AUTOMATION_COMMAND(FWalkBarrow(Test, EWalk::Arch));
	static const FStep Arch[] = {
	    {EStep::Prompt, 0, TEXT("[E] Open sun arch")},
	    {EStep::Use},
	    {EStep::Wait, 1.2},
	    {EStep::Prompt},
	};
	QueueSteps(Test, Arch);
	ADD_LATENT_AUTOMATION_COMMAND(FWalkBarrow(Test, EWalk::Descent));
}
namespace
{
void QueueJourney(FAutomationTestBase& Test)
{
	using namespace VaultWalk;
	using S = EStep;
	static const FStep Warm[] = {{S::Wait, 4}, {S::Capture, 0, TEXT("Road.png")}};
	static const FStep Square[] = {{S::Segment, 1},
	                               {S::X, -3170},
	                               {S::Capture, 0, TEXT("Square.png")},
	                               {S::Turn, -36},
	                               {S::Pan, 36, TEXT(""), {}, TEXT("StreetPan")},
	                               {S::Pan, -36, TEXT(""), {}, TEXT("ReversePan")},
	                               {S::AimAt, 0, TEXT(""), {-2930, -150, 300}},
	                               {S::Capture, 0, TEXT("Paving.png")},
	                               {S::View},
	                               {S::X, -2700},
	                               {S::Turn, -90},
	                               {S::Capture, 0, TEXT("Shop.png")},
	                               {S::View},
	                               {S::Y, -546},
	                               {S::Turn, -90},
	                               {S::Prompt, 0, TEXT("[E] Open door")},
	                               {S::Use},
	                               {S::Wait, 1.2},
	                               {S::Prompt, 0, TEXT("[E] Close door")},
	                               {S::Capture, 0, TEXT("Doorway.png")}};
	static const FStep Enter[] = {{S::View}, {S::Y, -890}, {S::Y, 0}};
	static const FStep Down[] = {{S::Segment, 2},
	                             {S::X, -1350},
	                             {S::Prompt, 0, TEXT("[E] Open sun arch")},
	                             {S::Use},
	                             {S::Wait, 1.2},
	                             {S::View, -14},
	                             {S::X, -730},
	                             {S::Capture, 0, TEXT("Descent.png")},
	                             {S::View},
	                             {S::X, 0},
	                             {S::EyeHeight, 155}};
	static const FStep Fire[] = {{S::Segment, 3}, {S::Capture, 0, TEXT("Arrival.png")},
	                             {S::Turn, -38},  {S::Pan, 34, TEXT(""), {}, TEXT("CampPan")},
	                             {S::View},       {S::X, 710}};
	static const FStep Talk[] = {{S::Y, -220, TEXT(""), {}, TEXT("Runa")},
	                             {S::Speaker},
	                             {S::Prompt, 0, TEXT("[E] Talk to Runa")},
	                             {S::Use},
	                             {S::Capture, 0, TEXT("Runa.png")},
	                             {S::ReadText, 0, TEXT("Bryn")},
	                             {S::Use},
	                             {S::Clue},
	                             {S::Dismiss},
	                             {S::View},
	                             {S::Y, 0},
	                             {S::X, 350},
	                             {S::Y, 245},
	                             {S::Turn, -13},
	                             {S::Capture, 0, TEXT("Arches.png")}};
	static const FStep FireEnd[] = {{S::View}, {S::Y, 0}};
	static const FStep Gate[] = {{S::Segment, 4}, {S::X, 1470}, {S::Use}, {S::Wait, 1.2}};
	static const FStep Mural[] = {
	    {S::X, 1880}, {S::View, 12}, {S::Capture, 0, TEXT("Chamber.png")},
	    {S::View},    {S::X, 2270},  {S::Prompt, 0, TEXT("[E] Turn stone - Waves")}};
	static const FStep Up[] = {{S::Segment, 5},
	                           {S::Turn, 180},
	                           {S::ForwardToX, 0},
	                           {S::ForwardToX, -580},
	                           {S::Capture, 0, TEXT("Climb.png")},
	                           {S::ForwardToX, -1510},
	                           {S::Capture, 0, TEXT("Home.png")},
	                           {S::ForwardToX, -2700},
	                           {S::EyeHeight, 455}};
	QueueSteps(Test, Warm);
	// A segment ends with its latent command. Keep the walk through the shop
	// in the same command as the approach, including when stills are disabled.
	static const bool bViews = FParse::Param(FCommandLine::Get(), TEXT("JourneyViews"));
	static const auto SquareWalk = [] {
		TArray<FStep> Steps(Square, UE_ARRAY_COUNT(Square));
		if (bViews)
			Steps.Append({{S::AimAt, 0, TEXT(""), {-2750, -676, 318}}, {S::Capture, 0, TEXT("Sill.png")}});
		Steps.Append(Enter, UE_ARRAY_COUNT(Enter));
		return Steps;
	}();
	QueueSteps(Test, SquareWalk);
	QueueFirstSword(Test);
	QueueSteps(Test, Down);
	static const auto CampWalk = [] {
		TArray<FStep> Steps(Fire, UE_ARRAY_COUNT(Fire));
		if (bViews)
			Steps.Append({{S::AimAt, 0, TEXT(""), {722, -287, 32}},
			              {S::Capture, 0, TEXT("Runner.png")},
			              {S::AimAt, 0, TEXT(""), {900, -232, 525}},
			              {S::Capture, 0, TEXT("Soot.png")},
			              {S::AimAt, 0, TEXT(""), {792, 405, 180}},
			              {S::Capture, 0, TEXT("Seep.png")},
			              {S::View}});
		FString Token;
		if (FParse::Value(FCommandLine::Get(), TEXT("-CastFlicker="), Token))
		{
			// Keep each dialogue page open through a full 2π-second light cycle.
			Steps.Add({S::Record, 21, TEXT("Flicker")});
			for (const auto& Step : Talk)
			{
				Steps.Add(Step);
				if (Step.Action == S::Use)
					Steps.Add({S::Wait, 7});
			}
		}
		else
			Steps.Append(Talk, UE_ARRAY_COUNT(Talk));
		if (bViews)
			Steps.Append({{S::AimAt, 0, TEXT(""), {550, 396, 162}}, {S::Capture, 0, TEXT("Pier.png")}});
		Steps.Append(FireEnd, UE_ARRAY_COUNT(FireEnd));
		return Steps;
	}();
	static const auto GateWalk = [] {
		TArray<FStep> Steps(Gate, UE_ARRAY_COUNT(Gate));
		if (bViews)
			Steps.Append(
			    {{S::AimAt, 0, TEXT(""), {600, 0, 360}}, {S::Capture, 0, TEXT("Return.png")}, {S::View}});
		Steps.Append(Mural, UE_ARRAY_COUNT(Mural));
		return Steps;
	}();
	QueueSteps(Test, CampWalk);
	QueueSteps(Test, GateWalk);
	QueueSteps(Test, Up);
	// Repeat the threshold crossing after the matched views, without any screenshot holds.
	FString Take;
	if (FParse::Value(FCommandLine::Get(), TEXT("-CastStairs="), Take))
	{
		static const FStep Stairs[] = {
		    {S::View, -14},         {S::X, -1250},          {S::X, -550, TEXT(""), {}, TEXT("Stairs")},
		    {S::Turn, 180},         {S::ForwardToX, -1070}, {S::Wait, 1},
		    {S::ForwardToX, -2000}, {S::EyeHeight, 455}};
		QueueSteps(Test, Stairs);
	}
}
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStoresTest, "HollowVault.Stores",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FStoresTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	using S = EStep;
	QueueDescent(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FCheckStores(*this));
	static const FStep Walk[] = {{S::X, 1000},
	                             {S::Y, -202},
	                             {S::AimAt, 0, TEXT(""), {1010, -301, 21}},
	                             {S::Prompt},
	                             {S::View},
	                             {S::X, 1155},
	                             {S::Y, -322},
	                             {S::Turn, 180},
	                             {S::AimAt, 0, TEXT(""), {1060, -327, 18}},
	                             {S::Prompt},
	                             {S::View},
	                             {S::Y, 0},
	                             {S::X, 710},
	                             {S::Y, -220},
	                             {S::Speaker},
	                             {S::Prompt, 0, TEXT("[E] Talk to Runa")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Bryn")},
	                             {S::Use},
	                             {S::Clue},
	                             {S::Dismiss},
	                             {S::View},
	                             {S::Y, 0},
	                             {S::X, 590},
	                             {S::Y, -90},
	                             {S::Camp},
	                             {S::Prompt, 0, TEXT("[E] Take Field journal")},
	                             {S::Use},
	                             {S::Pack},
	                             {S::SelectItem, 0, TEXT("Field journal")},
	                             {S::Use},
	                             {S::ReadJournal},
	                             {S::Dismiss},
	                             {S::Dismiss},
	                             {S::Tonic},
	                             {S::Prompt, 0, TEXT("[E] Take Rowan tonic")},
	                             {S::Use},
	                             {S::Pack},
	                             {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                             {S::Pack},
	                             {S::View},
	                             {S::Y, 0},
	                             {S::X, 1470},
	                             {S::Prompt, 0, TEXT("[E] Open door")}};
	QueueSteps(*this, Walk);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCampTest, "HollowVault.Camp",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCampTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	static const FStep Arrival[] = {{EStep::Pack},
	                                {EStep::Purse, 0, TEXT("10 marks")},
	                                {EStep::Pack},
	                                {EStep::Pause, 0, TEXT("blacksmith by the well")}};
	QueueSteps(*this, Arrival);
	if (FParse::Param(FCommandLine::Get(), TEXT("Journey")))
	{
		QueueJourney(*this);
		return true;
	}
	QueueDescent(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FVisitFire(*this));
	ADD_LATENT_AUTOMATION_COMMAND(FWalkBarrow(*this, EWalk::Climb));
	static const FStep Well[] = {{EStep::View},
	                             {EStep::Y, 75},
	                             {EStep::AimAt, 0, TEXT(""), {-2662, 255, 401}},
	                             {EStep::Prompt, 0, TEXT("Bring the Namesake")},
	                             {EStep::AimAt, 0, TEXT(""), {-2650, 180, 369}},
	                             {EStep::Prompt, 0, TEXT("Bring the Namesake")},
	                             {EStep::Use},
	                             {EStep::Prompt, 0, TEXT("Bring the Namesake")},
	                             {EStep::View},
	                             {EStep::Y, 0}};
	QueueSteps(*this, Well);
	// Circle behind the well, between the stalls and barrow, then past the shop to the boarded cottage.
	static const FStep Market[] = {
	    {EStep::View},           {EStep::X, -3450},       {EStep::Y, 565},   {EStep::X, -1840},
	    {EStep::EyeHeight, 455}, {EStep::Y, -485},        {EStep::X, -3380}, {EStep::Y, -870},
	    {EStep::Turn, 180},      {EStep::Blocked, -3438}, {EStep::View},     {EStep::Y, 0},
	};
	QueueSteps(*this, Market);
	// Check the boundary at the end of the road, then
	// retrace the road. The journey benchmarks use a separate walk.
	static const FStep WestBank[] = {
	    {EStep::Turn, 180},
	    {EStep::Capture, 0, TEXT("WestBank.png")},
	    {EStep::ForwardToX, -4190},
	    {EStep::Blocked, -4355},
	    {EStep::Capture, 0, TEXT("BankEdge.png")},
	    {EStep::View},
	    {EStep::X, -2700},
	    {EStep::EyeHeight, 455},
	};
	QueueSteps(*this, WestBank);
	return true;
}
#endif
