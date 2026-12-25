#include "VaultDeparture.h"
#include "VaultBelfry.h"
#include "VaultGameMode.h"
#include "VaultNamesake.h"
#include "VaultDeep.h"
#include "VaultPickup.h"
#include "VaultStableId.h"
#include "VaultCharacter.h"
#include "Sound/SoundWave.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/PostProcessVolume.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

AVaultHomeGate::AVaultHomeGate()
{
	// Past the full swing of both leaves. The player can still turn back in the doorway.
	auto* Passage = CreateDefaultSubobject<UBoxComponent>(TEXT("Passage"));
	Passage->SetupAttachment(GetRootComponent());
	Passage->SetRelativeLocation({180, 0, 160});
	Passage->InitBoxExtent({20, 160, 165});
	Passage->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Passage->SetCollisionResponseToAllChannels(ECR_Ignore);
	Passage->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}
namespace
{
bool CarriesRelic(const APawn* User)
{
	const auto* Pack = User ? User->FindComponentByClass<UVaultInventory>() : nullptr;
	return Pack && Pack->Has(TEXT("Namesake"));
}
bool HasReturnedRelic(const APawn* User)
{
	const auto* Hero = Cast<AVaultCharacter>(User);
	return Hero && Hero->HasCompleted(VaultNamesake::Id);
}
} // namespace
AVaultWell::AVaultWell()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(TEXT("/Game/Village/Well.Well"));
	auto* Well = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Well"));
	SetRootComponent(Well);
	Well->SetStaticMesh(Mesh.Object);
	Well->SetCollisionProfileName(TEXT("BlockAll"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Pail(TEXT("/Game/Village/WellBucket.WellBucket"));
	Bucket = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Bucket"));
	Bucket->SetupAttachment(Well);
	Bucket->SetStaticMesh(Pail.Object);
	Bucket->SetRelativeLocation({-12, 0, 158});
	// Preserve the well prompt on the moving pail without blocking the player.
	Bucket->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Bucket->SetCollisionResponseToAllChannels(ECR_Ignore);
	Bucket->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	// On the coping beside the near post, facing outwards.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Namesake(TEXT("/Game/Supplies/Namesake.Namesake"));
	Relic = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Relic"));
	Relic->SetupAttachment(Well);
	Relic->SetStaticMesh(Namesake.Object);
	Relic->SetRelativeLocationAndRotation(FVector(-43, -61, 79.6), FRotator(0, 54.8, 0));
	// Like the pail, it shows the well's prompt without blocking the player.
	Relic->SetCollisionResponseToAllChannels(ECR_Ignore);
	Relic->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Restore(false);
	PrimaryActorTick.bCanEverTick = true;
}

void AVaultWell::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// A light breeze stirs the line. The pail's centre hangs 69 cm below the spindle.
	const double Time = GetWorld()->GetTimeSeconds();
	const double Swing = (1.6 + .9 * FMath::Sin(.58 * Time)) * FMath::Sin(3.77 * Time);
	Bucket->SetRelativeRotation(FRotator(Swing, 0, 0));
}

void AVaultWell::Restore(bool bReturned)
{
	Relic->SetVisibility(bReturned);
	Relic->SetCollisionEnabled(bReturned ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
}

FVaultOffer AVaultWell::Offer() const
{
	const auto* Player = GetWorld()->GetFirstPlayerController();
	if (Player && HasReturnedRelic(Player->GetPawn()))
		return {TEXT("The Namesake rests on the rim"), false};
	if (Player && CarriesRelic(Player->GetPawn()))
		return {TEXT("Return the Namesake"), true};
	return {TEXT("Bring the Namesake"), false};
}

FVaultOffer AVaultHomeGate::Offer() const
{
	const auto* Player = GetWorld()->GetFirstPlayerController();
	const APawn* User = Player ? Player->GetPawn() : nullptr;
	if (!CarriesRelic(User) && !HasReturnedRelic(User))
		return {TEXT("Need the Namesake relic from the shrine"), false};
	FVaultOffer Action = AVaultDoor::Offer();
	if (Action.bAvailable && Snapshot().Progress == 0)
		Action.Label = TEXT("Open gate to Hollowmere");
	return Action;
}

void AVaultHomeGate::NotifyActorBeginOverlap(AActor* Other)
{
	Super::NotifyActorBeginOverlap(Other);
	auto* Hero = Cast<AVaultCharacter>(Other);
	if (!Hero || (!CarriesRelic(Hero) && !HasReturnedRelic(Hero)) ||
	    Hero->GetActorLocation().X <= GetActorLocation().X)
		return;
	// The passage comes out on the road facing the square. Arriving there saves the game.
	const FRotator Home(0, 180, 0);
	Hero->GetCharacterMovement()->StopMovementImmediately();
	Hero->SetActorLocationAndRotation({-1570, 0, 400}, Home, false, nullptr, ETeleportType::TeleportPhysics);
	Hero->GetController()->SetControlRotation(Home);
}

void AVaultWell::Use(APawn& User)
{
	auto* Hero = Cast<AVaultCharacter>(&User);
	if (!Hero || !Offer().bAvailable || !Hero->OpenMenu(*this))
		return;
	bAsking = VaultBelfry::IsCrossingUnfinished(*Hero);
	Selected = 0;
	if (!bAsking)
		End(*Hero);
}

void AVaultWell::Select(int32 Delta)
{
	if (bAsking)
		Selected = FMath::Clamp(Selected + Delta, 0, 1);
}

void AVaultWell::Confirm()
{
	if (!bAsking || Selected == 0)
		Cancel();
	else
	{
		bAsking = false;
		End(*CastChecked<AVaultCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn()));
	}
}

void AVaultWell::End(AVaultCharacter& Hero)
{
	// Finish everything before the one save, so that it holds the whole ending.
	Hero.CompleteAdventure(VaultNamesake::Id);
	Hero.FindComponentByClass<UVaultInventory>()->Consume(TEXT("Namesake"));
	Hero.AwardExperience(TEXT("Namesake.Returned"), 50);
	Restore(true);
	if (auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>())
		Mode->Autosave.Finish(Hero);
}

FVaultPage AVaultWell::Page() const
{
	if (bAsking)
	{
		FVaultPage Question;
		Question.Title = TEXT("Hollowmere's well");
		Question.Body = TEXT("The twelve names from the last ferry are still missing. Once you return the "
		                     "Namesake, they can never be restored. You can carry on playing afterwards.");
		Question.Rows = {TEXT("Not yet"), TEXT("Return the Namesake")};
		Question.Selected = Selected;
		Question.Help = {{TEXT("Up / Down"), TEXT("Choose")},
		                 {TEXT("E / Enter"), TEXT("Confirm")},
		                 {TEXT("Esc"), TEXT("Not yet")}};
		return Question;
	}
	FVaultPage Ending;
	Ending.Title = TEXT("Adventure complete");
	Ending.Body = TEXT("You set the Namesake on the rim of Hollowmere's well. For the first time since the "
	                   "vault was sealed, the families in the valley can read the names of their lost.");
	const auto* Player = GetWorld()->GetFirstPlayerController();
	const auto* Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
	if (Hero && Hero->HasDiscovered(VaultBelfry::Rite))
		Ending.Body = TEXT("Beside the well in Hollowmere, Runa turns the Namesake in her hands. She finds "
		                   "Ivar among the twelve from the last ferry, and speaks her brother's name aloud. "
		                   "No fare is missing now.");
	if (const auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>(); Mode && Mode->Autosave.HasFailed())
		Ending.Body += TEXT(" The game could not be saved.");
	Ending.Kind = EVaultPage::Ending;
	Ending.Help = {{TEXT("E / Esc"), TEXT("Continue")}};
	return Ending;
}

void AVaultWell::Cancel()
{
	bAsking = false;
	CastChecked<AVaultCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn())->CloseMenu();
}

void AVaultGameMode::BuildTreasury(double EntranceX, bool Standalone)
{
	auto* Room = GetWorld()->SpawnActor<AActor>();
	auto Place = [Room, EntranceX](UStaticMesh* Asset, double X, double Y = 0, double Yaw = 0) {
		auto* Mesh = NewObject<UStaticMeshComponent>(Room);
		Mesh->SetMobility(EComponentMobility::Static);
		Mesh->SetStaticMesh(Asset);
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		Mesh->SetWorldLocationAndRotation(FVector(EntranceX + X, Y, 0), FRotator(0, Yaw, 0));
		Mesh->RegisterComponent();
		return Mesh;
	};
	if (Standalone)
	{
		Place(Kit.FindChecked(TEXT("EndWall")), 0);
		BuildHollowmere(false);
		Place(Kit.FindChecked(TEXT("EndWall")), -150 - EntranceX);
		auto* Exposure = GetWorld()->SpawnActor<APostProcessVolume>();
		Exposure->bUnbound = true;
		Exposure->Settings.bOverride_AutoExposureBias = true;
		Exposure->Settings.AutoExposureBias = -1.7f;
		Exposure->Settings.bOverride_MotionBlurAmount = true;
		Exposure->Settings.MotionBlurAmount = 0;
	}
	DressTreasury(*Room, EntranceX);
	Place(Kit.FindChecked(TEXT("Bay0")), 0);
	Place(Kit.FindChecked(TEXT("Bay1")), 350);
	Place(Kit.FindChecked(TEXT("Bay0")), 700);
	Place(Kit.FindChecked(TEXT("Rib")), 350);
	Place(Kit.FindChecked(TEXT("Rib")), 700);
	Place(Kit.FindChecked(TEXT("Portal")), 1050);
	Place(Kit.FindChecked(TEXT("Bay0")), 1050);
	Place(Kit.FindChecked(TEXT("Bay1")), 1400);
	Place(Kit.FindChecked(TEXT("EndWall")), 1750);
	auto* Gate =
	    GetWorld()->SpawnActor<AVaultHomeGate>(FVector(EntranceX + 1050, 0, 0), FRotator::ZeroRotator);
	Gate->ConfigureHinge({LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/SunLeft.SunLeft")),
	                      {26, 110, 276},
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/SunSwing.SunSwing")),
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/SunLatch.SunLatch")),
	                      LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/SunFrame.SunFrame")),
	                      LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/SunRight.SunRight"))});
	UVaultStableId::Assign(*Gate, TEXT("Barrow.Treasury.HomeGate"));

	Place(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/SunSeat.SunSeat")), 875, -148, -62);
	auto* Relic =
	    GetWorld()->SpawnActor<AVaultPickup>(FVector(EntranceX + 875, -148, 106.5), FRotator(0, -62, 0));
	Relic->Configure({TEXT("Treasury.Namesake"), TEXT("Namesake"), 1});
	UVaultStableId::Assign(*Relic, TEXT("Barrow.Treasury.Namesake"));
	auto* Standard = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/Standard.Standard"));
	auto* Clasp = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/StandardClasp.StandardClasp"));
	auto Mend = [Room, Clasp](UStaticMeshComponent* Panel, double Edge, double Height) {
		// Follow the flare from 44 to 49 cm on either rim of the enamel field.
		const double Radius = 44 + 5 * (Height - 190) / 112;
		auto* Repair = NewObject<UStaticMeshComponent>(Room);
		Repair->SetMobility(EComponentMobility::Static);
		Repair->SetStaticMesh(Clasp);
		Repair->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Repair->SetupAttachment(Panel);
		Repair->SetRelativeLocationAndRotation(FVector(0, Edge * Radius, Height),
		                                       FRotator(0, Edge < 0 ? 180 : 0, 0));
		Repair->RegisterComponent();
	};
	auto Light = [Room, EntranceX](FVector Offset, FLinearColor Colour, float Power, float Radius) {
		auto* Lamp = NewObject<UPointLightComponent>(Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation(FVector(EntranceX, 0, 0) + Offset);
		Lamp->SetIntensity(Power);
		Lamp->SetAttenuationRadius(Radius);
		Lamp->SetLightColor(Colour);
		Lamp->RegisterComponent();
	};
	for (double Side : {-1., 1.})
	{
		Light({550, Side * 480, 296}, {.23f, .47f, .74f}, 1250, 630);
		for (double X : {310., 650.})
		{
			auto* Panel = Place(Standard, X, Side * 253, Side * 13);
			// More knocks along the entrance aisle. The seat-side standard is intact.
			if (X == 310)
				Mend(Panel, -Side, Side < 0 ? 209 : 241);
			else if (Side > 0)
				Mend(Panel, Side, 217);
			Light({X - 62, Side * 202, 203}, {1, .39f, .12f}, 740, 360);
		}
	}
	Light({265, 35, 405}, {.31f, .48f, 1}, 4100, 980);
	Light({825, 90, 420}, {.32f, .55f, 1}, 4500, 970);
	Light({875, -62, 235}, {1, .49f, .16f}, 1100, 375);
	Light({927, 23, 202}, {1, .69f, .34f}, 360, 300);
	Light({1380, -82, 302}, {.69f, .85f, 1}, 6800, 435);
	Light({1550, 0, 416}, {1, .83f, .51f}, 42000, 360);
}
