#include "VaultWestRoad.h"
#include "VaultCharacter.h"
#include "VaultInscription.h"
#include "VaultMineAdventure.h"
#include "VaultNamesake.h"
#include "VaultVillageArt.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

namespace
{
using VaultWestRoad::FStation;

const FStation WestLine[] = {
    {{-4370, -55, 301}, 138},   {{-4390, -58, 301}, 138},   {{-4480, -78, 354}, 116},
    {{-4550, -115, 401}, 130},  {{-4620, -178, 440}, 138},  {{-4760, -300, 502}, 138},
    {{-4906, -395, 584}, 138},  {{-5100, -463, 692}, 138},  {{-5300, -520, 802}, 138},
    {{-5450, -545, 868}, 150},  {{-5550, -550, 874}, 195},  {{-5850, -544, 876}, 195},
    {{-5950, -536, 878}, 150},  {{-6100, -520, 924}, 138},  {{-6500, -497, 1057}, 138},
    {{-6900, -464, 1158}, 138}, {{-7300, -400, 1330}, 138}, {{-7450, -372, 1416}, 150},
    {{-7580, -343, 1496}, 205}, {{-7710, -328, 1500}, 205},
};
constexpr int32 Stations = UE_ARRAY_COUNT(WestLine);
// The gate hangs across the road where it leaves the village.
constexpr double GateX = -4396, SouthPier = -198, NorthPier = 82;
const FVector MineDoor(-7670, -328, 1498);

double DistanceToRoad(const FVector& Point)
{
	double Nearest = UE_BIG_NUMBER;
	for (int32 I = 1; I < Stations; ++I)
		Nearest = FMath::Min(Nearest, FMath::PointDistToSegment(FVector(Point.X, Point.Y, 0),
		                                                        WestLine[I - 1].Centre * FVector(1, 1, 0),
		                                                        WestLine[I].Centre * FVector(1, 1, 0)) -
		                                  WestLine[I].HalfWidth);
	return Nearest;
}

// Close enough to see the bar and the lock, and looking that way.
bool Sees(const AVaultCharacter& Hero, const FVector& Door)
{
	const FVector To = Door - Hero.GetActorLocation();
	return To.Size() < 650 &&
	       (To.GetSafeNormal2D() | FRotator(0, Hero.GetControlRotation().Yaw, 0).Vector()) > .8;
}

struct FWestRoad
{
	const FVaultScenery& Scenery;

	void Wall(FVector Centre, FVector Extent, double Yaw = 0) const
	{
		auto* Box = NewObject<UBoxComponent>(&Scenery.Room);
		Box->SetBoxExtent(Extent);
		Box->SetWorldLocationAndRotation(Centre, FRotator(0, Yaw, 0));
		Box->SetCollisionProfileName(TEXT("BlockAll"));
		Box->RegisterComponent();
	}

	// The village's own boulders and firs stand where the road goes. Hide them after they are placed, because
	// their random draws decide where everything after them stands.
	void ClearCorridor() const
	{
		TInlineComponentArray<UStaticMeshComponent*> Pieces(&Scenery.Room);
		for (auto* Piece : Pieces)
		{
			const FString Name = GetNameSafe(Piece->GetStaticMesh());
			if (!Name.StartsWith(TEXT("Fir")) && !Name.StartsWith(TEXT("Rubble")))
				continue;
			const auto& Bounds = Piece->Bounds;
			const double Radius = .95 * FMath::Max(Bounds.BoxExtent.X, Bounds.BoxExtent.Y);
			const bool bInGateway = FMath::PointDistToSegment(Bounds.Origin * FVector(1, 1, 0),
			                                                  {-4430, -640, 0}, {-4430, 560, 0}) < Radius;
			if (Bounds.Origin.X < -4400 && (bInGateway || DistanceToRoad(Bounds.Origin) < Radius))
			{
				UE_LOG(LogTemp, Verbose, TEXT("West road hides %s at %s"), *Name,
				       *Bounds.Origin.ToCompactString());
				Piece->SetVisibility(false);
				// Some of their shadows reach the first view of the village.
				Piece->SetCastHiddenShadow(true);
			}
		}
	}

	// The hills have no collision, so close both sides of the road for its whole length.
	void Banks() const
	{
		// Either side of the gate. The gate has its own wall while it is shut.
		Wall({-4415, (SouthPier - 1840) / 2, 490}, {20, (SouthPier + 1840) / 2, 230});
		Wall({-4415, (NorthPier + 1840) / 2, 490}, {20, (1840 - NorthPier) / 2, 230});
		constexpr double Thickness = 30;
		for (double Side : {-1., 1.})
		{
			auto Edge = [Side](int32 I) {
				const FVector Along =
				    (WestLine[FMath::Min(I + 1, Stations - 1)].Centre - WestLine[FMath::Max(I - 1, 0)].Centre)
				        .GetSafeNormal2D();
				return WestLine[I].Centre + FVector(Along.Y, -Along.X, 0) * Side * WestLine[I].HalfWidth;
			};
			for (int32 I = 2; I < Stations; ++I)
			{
				const FVector A = Edge(I - 1), B = Edge(I);
				const FVector Along = (B - A).GetSafeNormal2D();
				const FVector Out(Along.Y * Side, -Along.X * Side, 0);
				Wall((A + B) / 2 + Out * Thickness + FVector(0, 0, 100),
				     {FVector::Dist2D(A, B) / 2 + 4, Thickness, 260 + FMath::Abs(A.Z - B.Z) / 2},
				     Along.Rotation().Yaw);
			}
		}
		Wall(MineDoor + FVector(-30, 0, 200), {50, 330, 330});
	}

	void Hillside() const
	{
		struct FPlace
		{
			FVector Foot;
			double Yaw, Scale;
		};
		static const FPlace Firs[] = {{{-5854, -979, 873}, 92, 0.66},    {{-5887, -1438, 1075}, 254, 0.85},
		                              {{-5940, -1192, 944}, 49, 0.66},   {{-6184, 209, 1017}, 47, 0.96},
		                              {{-6187, -1225, 1112}, 193, 0.88}, {{-6206, 603, 1211}, 82, 0.58},
		                              {{-6335, -1412, 1346}, 325, 0.89}, {{-6352, 5, 1094}, 158, 0.58},
		                              {{-6431, 286, 1149}, 35, 0.71},    {{-6615, 653, 1356}, 333, 0.59},
		                              {{-6628, -1441, 1489}, 3, 0.55},   {{-6633, -996, 1142}, 152, 0.92},
		                              {{-6636, -4, 1193}, 51, 0.87},     {{-6811, -1153, 1323}, 224, 0.67},
		                              {{-6874, 403, 1385}, 22, 0.51},    {{-6942, -1383, 1441}, 348, 0.9},
		                              {{-7012, -1034, 1227}, 328, 0.91}, {{-7015, 68, 1267}, 41, 0.87},
		                              {{-7060, 613, 1466}, 120, 0.66},   {{-7173, -1337, 1490}, 317, 1.03},
		                              {{-7289, 401, 1491}, 71, 0.63},    {{-7299, -1007, 1337}, 79, 0.74},
		                              {{-7357, 633, 1636}, 58, 0.99},    {{-7378, 124, 1396}, 163, 0.81},
		                              {{-7429, -1431, 1638}, 223, 0.52}, {{-7673, -999, 1508}, 350, 0.64},
		                              {{-7698, 543, 1728}, 295, 0.53},   {{-7762, 292, 1643}, 32, 0.79},
		                              {{-7831, -1356, 1737}, 51, 1.04},  {{-7906, -900, 1628}, 356, 0.95},
		                              {{-7986, 575, 1818}, 202, 0.79},   {{-8038, -1212, 1784}, 20, 0.55},
		                              {{-8094, 318, 1793}, 337, 0.66},   {{-8227, -860, 1825}, 123, 0.92}};
		static const FPlace Boulders[] = {{{-4797, -818, 581}, 325, 2.8},   {{-4915, -916, 730}, 123, 1.15},
		                                  {{-5023, -799, 734}, 153, 2.14},  {{-5264, -919, 961}, 254, 2.52},
		                                  {{-5407, -966, 1012}, 2, 3.37},   {{-5710, -866, 920}, 296, 1.42},
		                                  {{-5880, -984, 843}, 270, 2.34},  {{-5905, -216, 896}, 63, 2.06},
		                                  {{-5929, -835, 831}, 138, 1.08},  {{-6011, -21, 997}, 35, 3.16},
		                                  {{-6081, -982, 875}, 21, 2.3},    {{-6088, -806, 882}, 120, 1.07},
		                                  {{-6124, -230, 948}, 283, 1.19},  {{-6259, -58, 1020}, 165, 1.19},
		                                  {{-6415, -970, 972}, 334, 2.05},  {{-6517, -146, 1106}, 122, 2.18},
		                                  {{-6577, -870, 1026}, 201, 1.46}, {{-6725, 17, 1165}, 228, 3.26},
		                                  {{-6825, -903, 1083}, 45, 3.14},  {{-7025, -52, 1187}, 35, 2.91},
		                                  {{-7068, -845, 1149}, 136, 3.0},  {{-7070, 101, 1270}, 82, 3.23},
		                                  {{-7162, -162, 1193}, 334, 1.65}, {{-7250, -673, 1221}, 219, 1.53},
		                                  {{-7335, 20, 1319}, 217, 3.03},   {{-7392, -922, 1374}, 295, 1.08},
		                                  {{-7477, -784, 1392}, 198, 1.69}, {{-7501, 278, 1499}, 209, 1.18},
		                                  {{-7793, 262, 1618}, 257, 3.16},  {{-7826, -935, 1572}, 335, 1.66}};
		static constexpr const TCHAR* Shapes[] = {TEXT("Fir"), TEXT("FirMantle"), TEXT("FirSpire")};
		int32 Index = 0;
		for (const auto& [Foot, Yaw, Scale] : Firs)
			Scenery.SetPiece(Shapes[Index++ % 3], Foot, Yaw, FVector(Scale));
		for (const auto& [Foot, Yaw, Scale] : Boulders)
			Scenery.SetPiece(Index++ % 2 ? TEXT("Rubble2") : TEXT("Rubble0"), Foot, Yaw,
			                 {Scale, Scale, Scale * 1.2}, false, TEXT("Camp"));
	}

	void Rest() const
	{
		// A level place to stop and look back at the village.
		Scenery.SetPiece(TEXT("Bench"), {-5700, -778, 870}, 2, FVector::OneVector, true);
		Scenery.Lantern({-5752, -782, 924});
	}

	void Mine() const
	{
		Scenery.Inscription(MineDoor + FVector(22, 186, 142), {6, 62, 48}, Scenery.Stone,
		                    TEXT("stone tablet"),
		                    TEXT("This mine was closed in the same week as the barrow. By whose order is not "
		                         "known."));
		Scenery.Sign(MineDoor + FVector(30, 186, 140), TEXT("CLOSED"), 15, 0, FColor(190, 175, 145));
		Scenery.Lantern(MineDoor + FVector(50, 186, 4));
		Scenery.Lantern(MineDoor + FVector(50, -176, 4));
	}

	void Air() const
	{
		Scenery.Lantern({-4430, 114, 521});
		Scenery.Lantern({-4430, -230, 521});
		Scenery.SkyFill({-4760, -290, 900}, 800, 55);
		Scenery.SkyFill({-5250, -500, 1200}, 1500, 45);
		Scenery.SkyFill({-6500, -490, 1450}, 1500, 45);
		Scenery.SkyFill({-7400, -360, 1800}, 1300, 45);
		Scenery.Breeze({-6300, -500, 1300}, 9);
	}
};
} // namespace

TConstArrayView<FStation> VaultWestRoad::Route()
{
	return WestLine;
}

void DressWestRoad(const FVaultScenery& Scenery)
{
	const FWestRoad West{Scenery};
	West.ClearCorridor();
	West.Banks();
	Scenery.SetPiece(TEXT("WestRoad"), FVector::ZeroVector, 0, FVector::OneVector, true);
	for (const TCHAR* Dressing :
	     {TEXT("WestWalls"), TEXT("WestVerge"), TEXT("WestGateway"), TEXT("WestMine")})
		Scenery.SetPiece(Dressing, FVector::ZeroVector);
	Scenery.SetPiece(TEXT("WestTurf"), FVector::ZeroVector)->SetCastShadow(false);
	West.Hillside();
	West.Rest();
	West.Mine();
	West.Air();
	Scenery.Room.GetWorld()->SpawnActor<AVaultWestGate>();
}

AVaultWestGate::AVaultWestGate()
{
	PrimaryActorTick.bCanEverTick = true;
	// The gate opens behind the ending page.
	PrimaryActorTick.bTickEvenWhenPaused = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Threshold")));
	auto Hang = [this](const TCHAR* Name) {
		auto* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Part->SetupAttachment(GetRootComponent());
		Part->SetStaticMesh(LoadObject<UStaticMesh>(
		    nullptr, *FString::Printf(TEXT("/Game/Village/West%s.West%s"), Name, Name)));
		Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Part;
	};
	South = Hang(TEXT("LeafSouth"));
	North = Hang(TEXT("LeafNorth"));
	Bar = Hang(TEXT("Bar"));
	Board = Hang(TEXT("Notice"));
	Words = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Words"));
	Words->SetupAttachment(Board);
	Words->SetRelativeLocation({2.4, 0, -21});
	Words->SetHorizontalAlignment(EHTA_Center);
	Words->SetVerticalAlignment(EVRTA_TextCenter);
	Words->SetWorldSize(18);
	Words->SetTextRenderColor(FColor(20, 11, 6));
	Words->SetText(FText::FromString(TEXT("ROAD SHUT")));
	Barrier = CreateDefaultSubobject<UBoxComponent>(TEXT("Barrier"));
	Barrier->SetupAttachment(GetRootComponent());
	Barrier->SetBoxExtent({20, (NorthPier - SouthPier) / 2 + 10, 230});
	Barrier->SetRelativeLocation({-4415, (NorthPier + SouthPier) / 2, 490});
	Barrier->SetCollisionProfileName(TEXT("BlockAll"));
}

void AVaultWestGate::BeginPlay()
{
	Super::BeginPlay();
	Notice = GetWorld()->SpawnActor<AVaultInscription>(FVector(-4386, -58, 385), FRotator::ZeroRotator);
	Notice->Carve(TEXT("notice"),
	              TEXT("This road stays shut until the Namesake comes home. Nobody goes near the old mine "
	                   "while we have no names to call the lost back with."),
	              {12, 108, 40}, nullptr);
	// The painted board is part of the gate.
	auto* Plaque = CastChecked<UPrimitiveComponent>(Notice->GetRootComponent());
	Plaque->SetVisibility(false);
	Plaque->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	SetOpen(false);
}

void AVaultWestGate::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (const bool bHome = Hero && Hero->HasCompleted(VaultNamesake::Id); bHome != bOpen)
		SetOpen(bHome);
	if (bOpen && !Hero->HasDiscovered(VaultMineAdventure::Entrance) && Sees(*Hero, MineDoor))
		Hero->Discover(VaultMineAdventure::Entrance);
}

void AVaultWestGate::SetOpen(bool bNow)
{
	bOpen = bNow;
	const double Swing = bOpen ? 172 : 0;
	South->SetRelativeLocationAndRotation({GateX, SouthPier, 301}, FRotator(0, -Swing, 0));
	North->SetRelativeLocationAndRotation({GateX, NorthPier, 301}, FRotator(0, Swing, 0));
	// Laid along the foot of the wall, with the board turned to face it.
	if (bOpen)
	{
		Bar->SetRelativeLocationAndRotation({-4380, 390, 306}, FRotator(0, 2, 0));
		Board->SetRelativeLocationAndRotation({-4385, 310, 339}, FRotator(-14, 180, 0));
	}
	else
	{
		Bar->SetRelativeLocationAndRotation({-4383, (NorthPier + SouthPier) / 2, 406}, FRotator::ZeroRotator);
		Board->SetRelativeLocationAndRotation({-4376, (NorthPier + SouthPier) / 2, 397},
		                                      FRotator::ZeroRotator);
	}
	Words->SetVisibility(!bOpen);
	Barrier->SetCollisionEnabled(bOpen ? ECollisionEnabled::NoCollision : ECollisionEnabled::QueryAndPhysics);
	Notice->SetActorEnableCollision(!bOpen);
}
