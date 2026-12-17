#if WITH_DEV_AUTOMATION_TESTS
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "DynamicRHI.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/HUD.h"
#include "RHIStats.h"
#include "VaultFloodedLock.h"
#include "VaultFrameTimes.h"
#include "VaultTake.h"

namespace
{
// Short eye-height tracking shots in a fresh adventure. Keep AI at rest for matching.
// Ordinary input walks cover interaction, combat, opening doors and changing water levels.
struct FDeepView
{
	int Group;
	const TCHAR* Name;
	FVector Eye;
	FVector Aim;
	FVector Travel;
};
const FDeepView Views[] = {
    {1, TEXT("Cistern"), {3110, 8, 158}, {3970, -124, 96}, {300, 22, 0}},
    {1, TEXT("Seal"), {3860, 86, 158}, {3220, -94, 58}, {-245, 0, 0}},
    {1, TEXT("Basin"), {4060, -554, 158}, {4500, -265, 17}, {0, 240, 0}},
    {2, TEXT("Armoury"), {4030, 1640, 158}, {4720, 1840, 140}, {320, 30, 0}},
    {2, TEXT("Forge"), {4960, 1510, 158}, {4640, 1970, 146}, {-170, 0, 0}},
    {3, TEXT("Chapel"), {5710, 1850, 158}, {6810, 1120, 385}, {395, 30, 0}},
    {3, TEXT("Roots"), {6590, 824, 478}, {6000, 1810, 240}, {-330, 20, 0}},
    {3, TEXT("Shrine"), {6270, 795, 478}, {6880, 875, 464}, {330, -5, 0}},
    {4, TEXT("Bridge"), {5460, 20, 278}, {6280, -256, 189}, {410, 0, 0}},
    {4, TEXT("Names"), {6830, -140, 278}, {6140, -270, 183}, {-379, 0, 0}},
    {4, TEXT("Ravine"), {5850, -385, -330}, {5350, -330, -80}, {-275, 0, 180}},
    {4, TEXT("Overlook"), {6260, 608, 478}, {6690, -90, 164}, {0, -200, -52}},
    {5, TEXT("Keeper"), {7470, 0, 158}, {8390, 4, 180}, {403, 10, 0}},
    {5, TEXT("Biers"), {8620, 45, 158}, {7570, -200, 74}, {-378, -40, 0}},
    {5, TEXT("Treasury"), {8910, 0, 158}, {9690, -95, 72}, {485, 40, 0}},
    {5, TEXT("Gate"), {9700, 68, 158}, {9150, -180, 49}, {-335, 0, 0}},
    {6, TEXT("Fare"), {3890, -1170, 158}, {4230, -1520, 109}, {250, -160, 0}},
    {6, TEXT("Clerk"), {4365, -1740, 158}, {4030, -1360, 138}, {-270, 0, 0}},
    {7, TEXT("Registry"), {4290, -2380, 158}, {4100, -3340, 182}, {0, -510, 0}},
    {7, TEXT("Niches"), {4370, -3440, 158}, {4050, -2860, 171}, {-88, 315, 0}},
    {7, TEXT("Lift"), {5110, -2840, 425}, {5080, -2360, 458}, {0, 295, 93}},
    {8, TEXT("Lock"), {3690, -2430, 158}, {3060, -3200, 25}, {-125, -237, 0}},
    {8, TEXT("Ferry"), {2840, -3520, 78}, {2180, -3040, 0}, {-374, 0, 0}},
    {8, TEXT("Stern"), {2260, -2730, 101}, {2260, -3650, 6}, {0, -430, 0}},
    {9, TEXT("Belfry"), {4760, -1730, 158}, {6060, -1740, 208}, {585, 30, 0}},
    {9, TEXT("Rope"), {5760, -1490, 158}, {6070, -1750, 119}, {248, 0, 0}},
    {9, TEXT("Return"), {6020, -1350, 158}, {4730, -1680, 158}, {-301, -45, 0}},
};

const FDeepView DetailViews[] = {
    {1, TEXT("StepsUp"), {-560, 15, 291}, {-910, 44, 253}, {-225, 0, 67}},
    {1, TEXT("StepsDown"), {-1075, 10, 436}, {-736, -65, 172}, {225, 0, -67}},
    {1, TEXT("SquareWood"), {-2410, -236, 455}, {-2300, -280, 321}, {40, 60, 0}},
    {1, TEXT("CampWood"), {750, -155, 155}, {850, -195, 20}, {15, -100, 0}},
    {1, TEXT("BellLip"), {3615, 0, 155}, {3990, -195, 356}, {260, 0, 0}},
    {1, TEXT("BellChain"), {4220, 0, 155}, {3990, -195, 455}, {140, 0, 0}},
    {1, TEXT("Cleat"), {3185, -15, 155}, {3289, -80, 78}, {95, 40, 0}},
    {2, TEXT("Grille"), {5010, 1594, 155}, {5150, 1812, 125}, {209, 62, 0}},
    {3, TEXT("Apse"), {6650, 877, 475}, {6900, 980, 479}, {72, 123, 0}},
    {4, TEXT("Letters"), {6030, -100, 275}, {6100, -265, 183}, {150, -54, 0}},
    {4, TEXT("Opposite"), {5780, 98, 275}, {5700, 265, 183}, {-130, 55, 0}},
    {5, TEXT("Standard"), {8900, -108, 155}, {9110, -253, 232}, {130, -46, 0}},
    {5, TEXT("Reverse"), {9680, 115, 155}, {9450, 253, 211}, {-110, 36, 0}},
    {7, TEXT("Tablet"), {4260, -2940, 155}, {4050, -3060, 148}, {-55, -190, 0}},
    {8, TEXT("Wreck"), {2260, -2740, 102}, {2330, -2635, 9}, {70, 22, 0}},
};

// Capture only. Keep the normal survey and uncapped timing route identical.
const FDeepView Wade = {1, TEXT("Wade"), {4350, -252, 80}, {4460, -175, -57}, {130, 0, 0}};

// Observe both drops without turning back to the wheels. Ferry covers the player inputs.
const FDeepView Sluices[] = {
    {8, TEXT("Gauge"), {3454, -2800, 158}, {3110, -2800, -36}, {}},
    {8, TEXT("GaugeBack"), {3470, -2800, 158}, {3110, -2800, -36}, {}},
    {8, TEXT("TowGate"), {3830, -3530, 158}, {3410, -3530, 137}, {}},
};

class FDeepSurvey final : public IAutomationLatentCommand
{
public:
	explicit FDeepSurvey(FAutomationTestBase& InTest) : Test(InTest)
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
		if (!Camera.IsValid())
		{
			Camera = World->SpawnActor<ACameraActor>();
			Camera->GetCameraComponent()->SetConstraintAspectRatio(false);
			Player->SetViewTarget(Camera.Get());
			if (Player->GetHUD())
				Player->GetHUD()->bShowHUD = false;
		}
		const int32 Count = Route.Num() + (bWade && !bSluices && !bDetails ? 1 : 0);
		if (Index == Count)
		{
			Player->SetViewTarget(Player->GetPawn());
			if (Player->GetHUD())
				Player->GetHUD()->bShowHUD = true;
			Camera->Destroy();
			Frames.Report(Test, TEXT("DeepFrame"));
			for (int32 Group = 1; Group <= 9; ++Group)
				UE_LOG(LogTemp, Display, TEXT("DeepPeak %d %llu"), Group, Peak[Group]);
			return true;
		}
		const auto& View = Index == Route.Num() ? Wade : Route[Index];
		if (!Tick)
		{
			if (bSluices)
			{
				TActorIterator<AVaultFloodedLock> It(World);
				if (!Test.TestNotNull(TEXT("Flooded lock"), It ? *It : nullptr))
					return true;
				Lock = *It;
				Lock->Restore(EFloodLevel::High);
			}
			Start = World->TimeSeconds;
			Camera->SetActorLocationAndRotation(View.Eye, (View.Aim - View.Eye).Rotation());
		}
		double Elapsed = World->TimeSeconds - Start;
		const bool bFixed = FApp::UseFixedTimeStep();
		if (bFixed)
			Elapsed = Tick / 60.;
		if (!Index)
			Elapsed -= 5.;
		++Tick;
		Frames.Sample(Elapsed > 1 ? View.Group : 0);
		if (Elapsed < 1)
			return false;
		if (Tick == (Index ? 61 : 361) && bFixed)
		{
			FVector Eye;
			FRotator Look;
			Player->GetPlayerViewPoint(Eye, Look);
			Test.TestTrue(View.Name, Eye.Equals(View.Eye, .1));
			UE_LOG(LogTemp, Display, TEXT("DeepPose %s %s %s %.2f"), View.Name, *Eye.ToString(),
			       *Look.ToString(), Player->PlayerCameraManager->GetFOVAngle());
			if (bStills)
			{
				FScreenshotRequest::RequestScreenshot(FString(View.Name) + TEXT(".png"), false, false);
				Next();
				return false;
			}
			Take.Begin(View.Name, bSluices ? 5 : 2);
		}
		if (!bFixed)
		{
			FRHIMemoryStats Memory;
			RHIGetMemoryStats(Memory);
			Peak[View.Group] = FMath::Max<uint64>(Peak[View.Group], Memory.UsedLocal);
		}
		Take.Sample(Player);
		if (bSluices)
		{
			if (Elapsed == 1.5 || Elapsed == 3.5)
				Lock->Work(Elapsed == 3.5);
			if (Elapsed >= 6)
				Next();
			return false;
		}
		const FVector Eye = View.Eye + View.Travel * ((Elapsed - 1) * .5);
		Camera->SetActorLocationAndRotation(Eye, (View.Aim - Eye).Rotation());
		if (Elapsed >= 3)
			Next();
		return false;
	}

private:
	void Next()
	{
		Take = FVaultTake{};
		++Index;
		Tick = 0;
	}
	FAutomationTestBase& Test;
	TWeakObjectPtr<ACameraActor> Camera;
	TWeakObjectPtr<AVaultFloodedLock> Lock;
	FVaultTake Take;
	FVaultFrameTimes Frames;
	uint64 Peak[10] = {};
	int32 Index = 0, Tick = 0;
	double Start = 0;
	const bool bWade = FApp::UseFixedTimeStep() && FParse::Param(FCommandLine::Get(), TEXT("DeepWade"));
	const bool bStills = FParse::Param(FCommandLine::Get(), TEXT("DeepStills"));
	const bool bSluices =
	    FApp::UseFixedTimeStep() && !bStills && FParse::Param(FCommandLine::Get(), TEXT("DeepSluices"));
	const bool bDetails = FApp::UseFixedTimeStep() && FParse::Param(FCommandLine::Get(), TEXT("DeepDetails"));
	const TConstArrayView<FDeepView> Route = bSluices   ? MakeArrayView(Sluices)
	                                         : bDetails ? MakeArrayView(DetailViews)
	                                                    : MakeArrayView(Views);
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDeepReviewTest, "HollowVault.DeepReview",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FDeepReviewTest::RunTest(const FString&)
{
	if (FParse::Param(FCommandLine::Get(), TEXT("ProfileVault")) &&
	    (!TestFalse(TEXT("Timing requires an uncapped walk"), FApp::UseFixedTimeStep()) ||
	     !TestEqual(TEXT("Deep vault profile at 1440p"), GEngine->GameViewport->Viewport->GetSizeXY(),
	                FIntPoint(2560, 1440))))
		return false;
	ADD_LATENT_AUTOMATION_COMMAND(FDeepSurvey(*this));
	return true;
}
#endif
