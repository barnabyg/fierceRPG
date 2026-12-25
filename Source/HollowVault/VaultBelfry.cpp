#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultBellWarden.h"
#include "VaultNamesake.h"
#include "VaultStableId.h"
#include "VaultStonework.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWave.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

namespace
{
constexpr float PealInterval = .9f;

FVaultOffer GateOffer(const AVaultCharacter& Hero)
{
	const bool Roll = Hero.FindComponentByClass<UVaultInventory>()->Has(TEXT("PassengerRoll"));
	const bool Lesson = Hero.HasDiscovered(VaultBelfry::Lesson);
	if (Hero.HasCompleted(VaultNamesake::Id) || (Roll && Lesson))
		return {TEXT("Enter the Mourning Belfry"), true};
	if (!Roll && !Lesson)
		return {TEXT("Bring the ferry roll and learn Edda's burial rite"), false};
	if (!Roll)
		return {TEXT("Find the passenger roll in the Ferry Grave"), false};
	return {TEXT("Learn the burial rite from Edda in the Counterweight Shaft"), false};
}
} // namespace
bool VaultBelfry::IsCrossingUnfinished(const AVaultCharacter& Hero)
{
	return !Hero.HasDiscovered(Rite) && !Hero.HasCompleted(VaultNamesake::Id) &&
	       (Hero.HasDiscovered(Tally) || Hero.HasDiscovered(Lesson) ||
	        Hero.FindComponentByClass<UVaultInventory>()->Has(TEXT("PassengerRoll")));
}
bool VaultBelfry::HasBothLeads(const AVaultCharacter& Hero)
{
	return !Hero.HasCompleted(VaultNamesake::Id) && GateOffer(Hero).bAvailable;
}
FVaultOffer AVaultBelfryDoor::Offer() const
{
	if (!AVaultDoor::Offer().bAvailable)
		return {};
	const auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	// Edda's stair also leads here, so the door always opens from inside.
	if (Hero && Hero->GetActorLocation().X > GetActorLocation().X)
		return {TEXT("Open the door to the Tollhouse"), true};
	return Hero ? GateOffer(*Hero) : FVaultOffer{};
}

void VaultBelfry::Build(const FVaultStonework& Room)
{
	auto* Gate =
	    Room.Room.GetWorld()->SpawnActor<AVaultBelfryDoor>(FVector(4510, -1750, 130), FRotator::ZeroRotator);
	Gate->Configure(Room.Cube, 275);
	UVaultStableId::Assign(*Gate, TEXT("Barrow.Belfry.Door"));
	Gate->SetActorScale3D({.20, 2.60, 2.60});
	CastChecked<UStaticMeshComponent>(Gate->GetRootComponent())->SetMaterial(0, Room.Timber);

	Room.Sign({4497, -1750, 306}, TEXT("MOURNING BELFRY"), 20, 180);
	// A low vestibule opens onto the bell floor. Two pairs of piers support the yoke above the aisle.
	Room.Box({4500, -1880, -35}, {4700, -1620, 0}, Room.Floor);
	Room.Box({4520, -1900, -35}, {4700, -1880, 355}, Room.Stone);
	Room.Box({4520, -1620, -35}, {4700, -1600, 355}, Room.Stone);
	Room.Box({4520, -1900, 355}, {4700, -1600, 375}, Room.Timber);
	Room.Box({4700, -2290, -35}, {6250, -990, 0}, Room.Floor);
	Room.Box({4680, -2290, -35}, {4700, -1880, 550}, Room.Stone);
	Room.Box({4680, -1620, -35}, {4700, -990, 550}, Room.Stone);
	Room.Box({4680, -1880, 355}, {4700, -1620, 550}, Room.Stone);
	Room.Box({4700, -2310, -35}, {4992, -2290, 550}, Room.Stone);
	Room.Box({4992, -2310, -35}, {5112, -2290, 300}, Room.Stone);
	Room.Box({4992, -2310, 510}, {5112, -2290, 550}, Room.Stone);
	Room.Box({5112, -2310, -35}, {6270, -2290, 550}, Room.Stone);
	// Fifteen 20 cm risers bring Edda's doorway down the south-west corner.
	Room.Box({4992, -2290, 0}, {5112, -2150, 300}, Room.Floor);
	for (int Tread = 0; Tread < 6; ++Tread)
	{
		const double X = 4992. - 26 * Tread;
		Room.Box({X - 26, -2290, 0}, {X, -2150, 280. - 20 * Tread}, Room.Floor);
	}
	Room.Box({4700, -2290, 0}, {4839, -2150, 160}, Room.Floor);
	for (int Tread = 0; Tread < 7; ++Tread)
	{
		const double Y = -2150. + 30 * Tread;
		Room.Box({4700, Y, 0}, {4839, Y + 30, 140. - 20 * Tread}, Room.Floor);
	}
	// Rails stop a fall from the open sides. Each guard follows its own tread.
	Room.Guard({4992, -2162, 300}, {5108, -2154, 392});
	Room.Guard({5100, -2290, 300}, {5108, -2154, 392});
	for (int Tread = 0; Tread < 6; ++Tread)
	{
		const double X = 4992. - 26 * Tread, Z = 280. - 20 * Tread;
		Room.Guard({X - 26, -2162, Z}, {X, -2154, Z + 92});
	}
	for (int Tread = 0; Tread < 6; ++Tread)
	{
		const double Y = -2150. + 30 * Tread, Z = 140. - 20 * Tread;
		Room.Guard({4827, Y, Z}, {4835, Y + 30, Z + 92});
	}
	Room.Light({5000, -2210, 480}, {1, .71f, .39f}, 1900, 480);
	Room.Box({6250, -2290, -35}, {6270, -990, 550}, Room.Stone);
	Room.Box({4680, -990, -35}, {5010, -970, 550}, Room.Stone);
	Room.Box({5190, -990, -35}, {6270, -970, 550}, Room.Stone);
	Room.Box({5010, -990, 310}, {5190, -970, 550}, Room.Stone);
	Room.Box({4680, -2310, 550}, {6270, -970, 575}, Room.Timber);
	for (double X : {5100., 5550.})
		for (double Y : {-1940., -1480.})
		{
			Room.Box({X - 54, Y - 54, 0}, {X + 54, Y + 54, 42}, Room.Floor);
			Room.Box({X - 47, Y - 47, 42}, {X + 47, Y + 47, 550}, Room.Stone);
			auto* Collar =
			    Room.Piece(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Belfry/PierCollar.PierCollar")),
			               {X, Y, 0}, {100, 100, 100}, nullptr);
			Collar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}
	for (double X : {5100., 5550.})
	{
		Room.Box({X - 36, -2290, 515}, {X + 36, -990, 550}, Room.Timber);
		for (double Y : {-1940., -1480.})
			Room.Box({X - 51, Y - 61, 500}, {X + 51, Y + 61, 515}, Room.Bronze);
	}
	// Two shallow stone courses spread the load towards the beam on the stair side.
	for (int32 Course = 0; Course < 2; ++Course)
	{
		auto* Corbel = Room.Piece(Room.Cube, {5550, -1480, 423. + Course * 36.},
		                          {100., 134. + Course * 48., 36.}, Room.Stone);
		Corbel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	for (int32 Passenger = 0; Passenger < 12; ++Passenger)
	{
		const double Y = -2200. + Passenger * 98.;
		Room.Box({6235, Y - 22, 180}, {6250, Y + 22, 318}, Room.Stone);
		Room.Piece(Room.Cube, {6232, Y, 289}, {6, 15, 15}, Room.Bronze, FRotator(0, 0, 45));
	}
	Room.Light({4760, -1750, 260}, {.88f, .65f, .40f}, 3600, 740);
	Room.Light({5370, -1660, 380}, {.51f, .69f, .81f}, 4650, 1110);
	Room.Light({5890, -1745, 326}, {1, .68f, .36f}, 4100, 755);
	Room.Sign({5100, -992, 350}, TEXT("BRIDGE OF NAMES"), 16, -90);
	// Pass beneath the carved tablets on the bridge wall, then climb to the parapet gap.
	for (int Tread = 0; Tread < 5; ++Tread)
	{
		const double Y = -990. + 34. * Tread;
		Room.Box({5010, Y, -145}, {5190, Y + 34, -18. * (Tread + 1)}, Room.Floor);
	}
	Room.Box({5010, -820, -145}, {5190, -582, -90}, Room.Floor);
	for (int Tread = 0; Tread < 6; ++Tread)
	{
		const double Y = -582. + 27. * Tread;
		Room.Box({5010, Y, -145}, {5190, Y + 27, -90. + 25. * (Tread + 1)}, Room.Floor);
	}
	Room.Box({5010, -420, -145}, {5190, -294, 60}, Room.Floor);
	for (double X : {4990., 5190.})
	{
		Room.Box({X, -990, -60}, {X + 20, -660, 310}, Room.Stone);
		// Leave a way onto the recovery stair on the east side of the landing.
		Room.Box({X, -630, -60}, {X + 16, X == 5190. ? -420. : -306., 129}, Room.Stone);
	}
	Room.Box({4990, -990, 310}, {5210, -660, 330}, Room.Timber);
	Room.Light({5100, -1080, 246}, {.81f, .82f, .66f}, 1900, 480)->SetSpecularScale(.15f);
	auto* Bell = Room.Room.GetWorld()->SpawnActor<AVaultMourningBell>(FVector(6070, -1750, 145),
	                                                                  FRotator::ZeroRotator);
	Bell->Build(Room);
}

AVaultMourningBell::AVaultMourningBell()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	auto* Handle = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Bell pull"));
	SetRootComponent(Handle);
	Voice = CreateDefaultSubobject<UAudioComponent>(TEXT("Burial bell voice"));
	Voice->SetupAttachment(Handle);
	Voice->bAutoActivate = false;
	Handle->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultMourningBell::Build(const FVaultStonework& Room)
{
	auto* Handle = CastChecked<UStaticMeshComponent>(GetRootComponent());
	Handle->SetStaticMesh(Room.Cylinder);
	Handle->SetMaterial(0, Room.Bronze);
	Handle->SetWorldScale3D({.30, .30, .65});
	Room.Box({5970, -1840, 458}, {6160, -1660, 490}, Room.Timber);
	Warden = GetWorld()->SpawnActor<AVaultBellWarden>(FVector(5920, -1875, 109), FRotator::ZeroRotator);
	UVaultStableId::Assign(*Warden, TEXT("Barrow.Belfry.Warden"));
	Bell = Room.Piece(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Belfry/BurialBell.BurialBell")),
	                  {6070, -1750, 385}, {115, 115, 115}, nullptr);
	Bell->SetMobility(EComponentMobility::Movable);
	// Keep the original blocking volume at the pull as the visible cord follows the clapper.
	Room.Piece(Room.Cylinder, {6070, -1750, 230}, {5, 5, 124}, Room.Timber)->SetHiddenInGame(true);
	Cord = Room.Piece(Room.Cylinder, {6070, -1750, 230}, {5, 5, 124}, Room.Timber);
	Cord->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Cord->SetMobility(EComponentMobility::Movable);
	for (double Z : {116., 174.})
	{
		auto* Ferrule = Room.Piece(Room.Cylinder, {6070, -1750, Z}, {33, 33, 6}, Room.Iron);
		Ferrule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	Rope = GetWorld()->SpawnActor<AVaultTollRope>(FVector(4410, -1550, 138), FRotator::ZeroRotator);
	Rope->Build(Room);
	Stone = GetWorld()->SpawnActor<AVaultInscription>(FVector(5500, -254, 190), FRotator::ZeroRotator);
	Stone->Carve(TEXT("ferry stone"), {}, {134, 18, 67}, Room.Stone);
	auto* Names = NewObject<UTextRenderComponent>(&Room.Room);
	Names->SetWorldLocationAndRotation({5500, -244, 198}, FRotator(0, 90, 0));
	Names->SetWorldSize(5.5f);
	Names->SetHorizontalAlignment(EHTA_Center);
	Names->SetTextRenderColor(FColor(240, 212, 157));
	Names->SetText(
	    FText::FromString(TEXT("Signe  Bera  Njal  Una  Falk  Liv\nKetil  Orri  Asta  Bo  Ylva  Ivar")));
	Names->RegisterComponent();
	Letters = Names;
	Voice->SetSound(LoadObject<USoundWave>(nullptr, TEXT("/Game/Belfry/BurialPeal.BurialPeal")));
	Restore(false);
}

void AVaultMourningBell::Restore(bool bRestored)
{
	GetWorldTimerManager().ClearTimer(Peal);
	Voice->Stop();
	Strokes = 0;
	SetActorTickEnabled(false);
	Swing(bRestored ? -12. : 0.);
	Rope->Restore(bRestored);
	Stone->SetWords(bRestored
	                    ? TEXT("The stone for the last ferry now reads: Signe, Bera, Njal, Una, Falk, Liv, "
	                           "Ketil, Orri, Asta, Bo, Ylva and Ivar. All twelve are named.")
	                    : TEXT("The words 'Last ferry' are carved along the top, but below them the stone is "
	                           "blank. Every other stone on the Bridge of Names has names carved on it."));
	Letters->SetVisibility(bRestored);
}
FVaultOffer AVaultMourningBell::Offer() const
{
	const auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!Hero)
		return {};
	if (Hero->HasDiscovered(VaultBelfry::Rite))
		return {TEXT("The last crossing has been tolled"), false};
	if (Hero->HasCompleted(VaultNamesake::Id))
		return {TEXT("The Namesake rests at the well, too far to take the names"), false};
	if (!VaultBelfry::HasBothLeads(*Hero))
		return GateOffer(*Hero);
	if (!Warden.IsValid() || Warden->IsStanding())
		return {TEXT("The Bell Warden guards the burial bell"), false};
	return {TEXT("Read the roll and toll the burial bell"), true};
}
void AVaultMourningBell::Use(APawn& User)
{
	auto* Hero = Cast<AVaultCharacter>(&User);
	if (!Hero || !Offer().bAvailable)
		return;
	Hero->Discover(VaultBelfry::Rite);
	Restore(true);
	Swing(0);
	SetActorTickEnabled(true);
	// Twelve strokes for the roll, one for the crossing, as Edda taught.
	Strokes = 13;
	Toll();
	GetWorldTimerManager().SetTimer(Peal, this, &AVaultMourningBell::Toll, PealInterval, true);
}
void AVaultMourningBell::Toll()
{
	Voice->Play();
	Rope->Pluck();
	if (--Strokes == 0)
	{
		GetWorldTimerManager().ClearTimer(Peal);
		SetActorTickEnabled(false);
		Swing(-12.);
	}
}
void AVaultMourningBell::Tick(float Delta)
{
	Super::Tick(Delta);
	const double Phase = GetWorldTimerManager().GetTimerElapsed(Peal) / PealInterval;
	const double Arc = FMath::Cos(PI * Phase);
	// Start from rest, then alternate direction at the sound of each stroke.
	const double Amplitude = (Strokes % 2) != 0 ? 12. : -12.;
	Swing(Strokes == 12 ? 6. * (1. - Arc) : Amplitude * Arc);
}
void AVaultMourningBell::Swing(double Pitch)
{
	const FVector Pivot(6070, -1750, 458);
	const FRotator Tilt(Pitch, 0, 0);
	Bell->SetWorldLocationAndRotation(Pivot + Tilt.RotateVector({0, 0, -73}), Tilt);
	const FVector Grip(6070, -1750, 170);
	const FVector CordSpan = Pivot + Tilt.RotateVector({0, 0, -150}) - Grip;
	Cord->SetWorldTransform(FTransform(FQuat::FindBetweenNormals(FVector::UpVector, CordSpan.GetSafeNormal()),
	                                   Grip + CordSpan * .5, FVector(.05, .05, CordSpan.Size() / 100.)));
}

AVaultTollRope::AVaultTollRope()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Fare counter rope")));
	Knot = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Rope knot"));
	Knot->SetupAttachment(RootComponent);
	Knot->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void AVaultTollRope::Build(const FVaultStonework& Room)
{
	Room.Piece(Room.Cylinder, {4410, -1550, 285}, {5, 5, 250}, Room.Timber);
	Knot->SetStaticMesh(Room.Cylinder);
	Knot->SetMaterial(0, Room.Timber);
	Knot->SetWorldScale3D({.11, .11, .49});
	Restore(false);
}
void AVaultTollRope::Restore(bool bRestored)
{
	bTaut = bRestored;
	SetActorTickEnabled(false);
	Sway = 0;
	Knot->SetRelativeLocationAndRotation(bTaut ? FVector(0, 0, 0) : FVector(-10, 0, 0),
	                                     FRotator(bTaut ? 0 : 27., 0, 0));
}
void AVaultTollRope::Pluck()
{
	Sway = 0;
	SetActorTickEnabled(true);
}
void AVaultTollRope::Tick(float Delta)
{
	Super::Tick(Delta);
	Sway = FMath::Min(1.f, Sway + Delta);
	const float Travel = (1 - Sway) * FMath::Sin(12 * Sway);
	Knot->SetRelativeLocationAndRotation(FVector(-5 * Travel, 0, -8 * Travel), FRotator(12 * Travel, 0, 0));
	if (Sway >= 1)
		SetActorTickEnabled(false);
}
FVaultOffer AVaultTollRope::Offer() const
{
	return bTaut ? FVaultOffer{TEXT("Sound the restored bell rope"), true}
	             : FVaultOffer{TEXT("The bell rope hangs slack"), false};
}
void AVaultTollRope::Use(APawn& User)
{
	if (bTaut)
	{
		Pluck();
		auto* Sound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Belfry/BurialPeal.BurialPeal"));
		UGameplayStatics::PlaySoundAtLocation(this, Sound, GetActorLocation(), .75f);
	}
}
