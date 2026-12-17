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

const FDeepView SupplyViews[] = {
    {1, TEXT("Trestle"), {390, -63, 155}, {610, -235, 62}, {135, 0, 0}},
    {1, TEXT("Boards"), {710, -132, 155}, {608, -232, 69}, {-135, 0, 0}},
    {1, TEXT("Binding"), {505, -120, 155}, {572, -220, 81}, {84, -20, 0}},
    {1, TEXT("Clasp"), {640, -130, 155}, {572, -220, 81}, {-110, 0, 0}},
    {6, TEXT("Receipts"), {4060, -1210, 155}, {4460, -1410, 189}, {190, -105, 0}},
    {6, TEXT("Slots"), {4320, -1510, 155}, {4460, -1410, 192}, {42, 160, 0}},
    {6, TEXT("ClerkWall"), {4250, -1730, 155}, {4460, -1410, 183}, {-100, 210, 0}},
    {8, TEXT("Ties"), {2250, -2850, 102}, {2250, -2635, 5}, {0, 154, 0}},
    {8, TEXT("Rod"), {2310, -2730, 102}, {2250, -2635, 5}, {-110, 0, 0}},
    {8, TEXT("Salvage"), {2210, -2800, 102}, {2290, -2635, 5}, {76, 85, 0}},
    {9, TEXT("Capital"), {4800, -1670, 158}, {5100, -1480, 467}, {161, 41, 0}},
    {9, TEXT("Bands"), {5360, -1710, 158}, {5550, -1940, 199}, {54, -123, 0}},
    {9, TEXT("Bases"), {5250, -1750, 158}, {5100, -1940, 49}, {-195, 0, 0}},
    {9, TEXT("Piers"), {5810, -1650, 158}, {5130, -1700, 220}, {0, -140, 0}},
};
// Approach at eye height. Reserve the Back takes for independent review.
const FDeepView WaysideViews[] = {
    {1, TEXT("WagonRun"), {-3690, 62, 455}, {-3930, 443, 385}, {-230, 258, 0}},
    {1, TEXT("WagonWheel"), {-4100, 133, 455}, {-3922, 381, 344}, {185, 198, 0}},
    {1, TEXT("WagonBack"), {-3490, 404, 455}, {-3930, 443, 407}, {-300, 36, 0}},
    {1, TEXT("LogsRun"), {-2970, 416, 455}, {-3190, 835, 401}, {-248, 296, 0}},
    {1, TEXT("LogsWheel"), {-3400, 530, 455}, {-3215, 773, 344}, {170, 194, 0}},
    {1, TEXT("LogsBack"), {-2790, 788, 455}, {-3200, 835, 410}, {-250, 52, 0}},
    {1, TEXT("Seat"), {-3870, -65, 455}, {-3700, -385, 336}, {190, -252, 0}},
    {1, TEXT("SeatBack"), {-3460, -265, 455}, {-3700, -385, 340}, {-100, -129, 0}},
    {1, TEXT("Rim"), {-3020, 143, 455}, {-2690, 255, 356}, {240, 111, 0}},
    {1, TEXT("Windlass"), {-2310, 92, 455}, {-2652, 236, 444}, {-210, 122, 0}},
    {1, TEXT("WellBack"), {-2790, -88, 455}, {-2650, 210, 418}, {57, 212, 0}},
    {1, TEXT("Wares"), {-2670, 518, 455}, {-2330, 893, 437}, {340, 251, 0}},
    {1, TEXT("WaresLamp"), {-2165, 555, 455}, {-2217, 827, 488}, {-55, 216, 0}},
    {1, TEXT("WaresBack"), {-2030, 763, 455}, {-2330, 893, 451}, {-116, 91, 0}},
    {1, TEXT("Greens"), {-2000, -430, 455}, {-1550, -667, 436}, {408, -120, 0}},
    {1, TEXT("GreensLamp"), {-1550, -254, 455}, {-1466, -566, 488}, {72, -259, 0}},
    {1, TEXT("GreensBack"), {-1290, -392, 455}, {-1550, -667, 450}, {-137, -85, 0}},
    {1, TEXT("SquareRing"), {-2590, -46, 455}, {-2300, -280, 318}, {225, -167, 0}},
    {1, TEXT("SquareBack"), {-2020, -182, 455}, {-2300, -280, 318}, {-180, -128, 0}},
    {1, TEXT("LoosePail"), {-2370, 10, 455}, {-2551, 209, 323}, {-132, 167, 0}},
    {1, TEXT("BenchLight"), {-4020, -181, 455}, {-3750, -390, 379}, {266, -141, 0}},
    {1, TEXT("WaresLight"), {-2110, 502, 455}, {-2270, 818, 419}, {-161, 273, 0}},
    {1, TEXT("GreensLight"), {-1820, -324, 455}, {-1550, -595, 419}, {260, -220, 0}},
    {1, TEXT("GateNorth"), {-1650, 44, 455}, {-1320, 243, 324}, {370, 142, 0}},
    {1, TEXT("GateSouth"), {-1640, -80, 455}, {-1320, -243, 324}, {266, -131, 0}},
    {1, TEXT("Landing"), {-1440, 25, 455}, {-1110, -108, 323}, {280, -92, 0}},
    {1, TEXT("StepsLight"), {-817, 17, 364}, {-522, 102, 144}, {267, 26, -78}},
    {1, TEXT("Bank"), {-1780, 33, 455}, {-1140, 555, 536}, {370, 123, 0}},
    {1, TEXT("Ring"), {487, 16, 155}, {850, -195, 16}, {345, -88, 0}},
    {1, TEXT("RingBack"), {1110, -8, 155}, {850, -195, 16}, {-142, -169, 0}},
    {1, TEXT("Stores"), {954, 64, 155}, {1010, -301, 21}, {60, -290, 0}},
    {1, TEXT("StoresBack"), {1260, -119, 155}, {1025, -301, 34}, {-156, -166, 0}},
    {1, TEXT("CrateLight"), {935, -32, 155}, {1045, -323, 53}, {110, -202, 0}},
    {1, TEXT("EntryLight"), {64, -63, 155}, {340, -210, 23}, {237, -104, 0}},
    {1, TEXT("ExitLight"), {1130, 53, 155}, {1460, 188, 23}, {286, 102, 0}},
    {1, TEXT("Moss"), {315, 14, 155}, {550, 321, 10}, {236, 209, 0}},
    {1, TEXT("MossBack"), {1280, 75, 155}, {900, 311, 10}, {-331, 160, 0}},
    {1, TEXT("Edge"), {953, -17, 155}, {1250, -319, 10}, {288, -206, 0}},
    {1, TEXT("FarEdge"), {1020, 35, 155}, {1250, 316, 10}, {242, 182, 0}},
    {6, TEXT("TollLight"), {4040, -1200, 155}, {4430, -1495, 109}, {315, -210, 0}},
    {2, TEXT("ArmouryLight"), {4000, 607, 155}, {3820, 962, 136}, {-109, 309, 0}},
};

// Use crouched eye height under the trestle rail. Reserve Back takes for independent review.
const FDeepView TracesViews[] = {
    {1, TEXT("Runner"), {360, -40, 155}, {524, -226, 2}, {112, -132, 0}},
    {1, TEXT("RunnerBack"), {876, 43, 155}, {743, -207, 2}, {-135, -149, 0}},
    {1, TEXT("Bedroll"), {520, 31, 74}, {610, -220, 38}, {95, -179, 0}},
    {1, TEXT("BedrollBack"), {706, -28, 74}, {637, -220, 38}, {-120, -105, 0}},
    {1, TEXT("Smithy"), {-2420, 51, 455}, {-2120, 365, 414}, {201, 215, 0}},
    {1, TEXT("SmithyBack"), {-1790, 75, 455}, {-2120, 367, 410}, {-221, 185, 0}},
    {2, TEXT("ForgeBody"), {4450, 1530, 155}, {4790, 1884, 111}, {282, 221, 0}},
    {2, TEXT("ForgeBodyBack"), {5040, 1580, 155}, {4790, 1884, 109}, {-154, 220, 0}},
    {1, TEXT("Soot"), {588, 21, 155}, {850, -125, 1}, {299, -97, 0}},
    {1, TEXT("CeilingSoot"), {485, 32, 155}, {850, -195, 624}, {345, -115, 0}},
    {1, TEXT("SootBack"), {1140, 75, 155}, {850, -195, 624}, {-225, -185, 0}},
    {2, TEXT("FlueSoot"), {4500, 1520, 155}, {4640, 1995, 326}, {106, 249, 0}},
    {1, TEXT("Seep"), {488, 6, 155}, {738, 597, 196}, {246, 276, 0}},
    {1, TEXT("SeepBack"), {1150, 2, 155}, {884, 360, 193}, {-213, 272, 0}},
    {1, TEXT("Runoff"), {4070, -550, 155}, {4450, -297, -73}, {296, 35, 0}},
    {3, TEXT("WallRoots"), {5590, 1650, 155}, {6040, 1950, 218}, {425, 144, 0}},
    {3, TEXT("StairRoots"), {6880, 1590, 155}, {6955, 1220, 202}, {-20, -348, 140}},
    {3, TEXT("RootsBack"), {6870, 960, 475}, {6945, 1250, 184}, {-52, 241, -160}},
    {4, TEXT("Fracture"), {5700, -36, 275}, {6080, -266, 188}, {360, -107, 0}},
    {4, TEXT("FractureBack"), {6550, -34, 275}, {6080, -266, 188}, {-426, -98, 0}},
    {7, TEXT("Gap"), {4590, -3100, 155}, {4250, -3537, 146}, {-331, -280, 0}},
    {7, TEXT("GapBack"), {4170, -3190, 155}, {4374, -3526, 135}, {148, -231, 0}},
    {5, TEXT("Wear"), {7630, 46, 155}, {8120, 5, 0}, {385, -56, 0}},
    {5, TEXT("WearBack"), {8510, -75, 155}, {8120, 5, 0}, {-320, 112, 0}},
    {6, TEXT("DeskWear"), {4020, -1220, 155}, {4243, -1486, 93}, {233, -164, 0}},
    {9, TEXT("FlagsWear"), {5510, -1605, 155}, {5985, -1730, 1}, {403, -99, 0}},
    {1, TEXT("Scale"), {4220, -546, 155}, {4440, -181, -58}, {277, 25, 0}},
    {1, TEXT("ScaleBack"), {4590, -253, 80}, {4320, -182, -66}, {-250, -20, 0}},
    {8, TEXT("LockScale"), {3500, -2580, 155}, {2980, -3030, -4}, {-43, -476, 0}},
    {8, TEXT("HullScale"), {2800, -3450, 78}, {2420, -3170, -32}, {-269, 338, 0}},
};

const FDeepView LandmarkViews[] = {
    {1, TEXT("Plinth"), {3070, 20, 158}, {3260, -95, 65}, {138, 0, 0}},
    {1, TEXT("Cap"), {3315, -8, 158}, {3260, -95, 76}, {-105, 0, 0}},
    {1, TEXT("Inlay"), {3750, 0, 158}, {4000, 0, 0}, {164, 0, 0}},
    {1, TEXT("Spokes"), {4000, 129, 158}, {4000, 0, 0}, {0, -130, 0}},
    {1, TEXT("Grates"), {4075, -516, 158}, {4380, -624, -42}, {0, -110, 0}},
    {1, TEXT("Lip"), {3325, -258, 145}, {3377, -400, -42}, {60, -93, 0}},
    {2, TEXT("Chimney"), {4520, 1510, 158}, {4770, 1990, 265}, {254, 0, 0}},
    {2, TEXT("Straps"), {4990, 1740, 158}, {4790, 1990, 312}, {-140, 0, 0}},
    {6, TEXT("Counter"), {3950, -1290, 158}, {4290, -1480, 60}, {210, 0, 0}},
    {6, TEXT("Tally"), {4240, -1360, 158}, {4340, -1490, 90}, {120, 0, 0}},
    {8, TEXT("Line"), {2780, -3310, 78}, {2505, -3090, -76}, {-180, 90, 0}},
    {8, TEXT("Coil"), {2610, -3080, 78}, {2505, -3090, -76}, {0, -145, 0}},
    {9, TEXT("Flags"), {5530, -1730, 158}, {5990, -1750, 0}, {240, 0, 0}},
    {9, TEXT("Bed"), {5850, -1620, 158}, {6010, -1770, 0}, {155, 0, 0}},
    {5, TEXT("Eclipse"), {7930, 0, 158}, {8690, 0, 197}, {166, 0, 0}},
    {5, TEXT("Reveal"), {8500, -92, 158}, {8690, -128, 212}, {97, 64, 0}},
    {5, TEXT("Aisle"), {8880, 0, 158}, {9460, 0, 0}, {334, 0, 0}},
    {5, TEXT("Border"), {9540, 12, 158}, {9340, 111, 0}, {-148, 0, 0}},
    {5, TEXT("Altar"), {9260, 17, 158}, {9675, -148, 134}, {230, 0, 0}},
    {5, TEXT("Crown"), {9590, 2, 158}, {9675, -148, 131}, {155, 0, 0}},
    // Check the integrated scene from the Tollhouse spoke, the dry rim and beside the forge.
    {1, TEXT("Fourth"), {4000, -435, 158}, {4000, 0, 0}, {0, 295, 0}},
    {1, TEXT("Rim"), {3300, -480, 158}, {3380, -397, -42}, {-55, 101, 0}},
    {2, TEXT("Hood"), {4510, 1770, 158}, {4770, 1930, 290}, {65, -130, 0}},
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
	const bool bSupplies =
	    FApp::UseFixedTimeStep() && FParse::Param(FCommandLine::Get(), TEXT("SupplyViews"));
	const bool bWayside =
	    FApp::UseFixedTimeStep() && FParse::Param(FCommandLine::Get(), TEXT("WaysideViews"));
	const bool bTraces = FApp::UseFixedTimeStep() && FParse::Param(FCommandLine::Get(), TEXT("TracesViews"));
	const bool bLandmarks =
	    FApp::UseFixedTimeStep() && FParse::Param(FCommandLine::Get(), TEXT("LandmarkViews"));
	const TConstArrayView<FDeepView> Route = bTraces      ? MakeArrayView(TracesViews)
	                                         : bWayside   ? MakeArrayView(WaysideViews)
	                                         : bLandmarks ? MakeArrayView(LandmarkViews)
	                                         : bSupplies  ? MakeArrayView(SupplyViews)
	                                         : bSluices   ? MakeArrayView(Sluices)
	                                         : bDetails   ? MakeArrayView(DetailViews)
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
