#include "VaultGameMode.h"
#include "VaultCharacter.h"
#include "VaultDoor.h"
#include "VaultHouseAdventure.h"
#include "VaultMineAdventure.h"
#include "VaultNamesake.h"
#include "VaultSmithy.h"
#include "VaultStableId.h"
#include "Components/BoxComponent.h"
#include "GameFramework/PlayerController.h"
#include "VaultStonework.h"
#include "VaultVillageArt.h"

namespace
{
struct FHollowmere : FVaultStonework
{
	void Square() const
	{
		const FVector Fire(-2300, -280, 300);
		Piece(Cylinder, Fire + FVector(0, 0, 16), {100, 100, 34}, Iron)->SetVisibility(false);
		auto* HearthMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Camp/Hearth.Hearth"));
		auto* Ring = NewObject<UStaticMeshComponent>(&Room);
		Ring->SetStaticMesh(HearthMesh);
		Ring->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Ring->SetWorldLocation(Fire);
		Ring->RegisterComponent();
		auto* Billet = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Camp/Billet.Billet"));
		for (int I = 0; I < 7; ++I)
		{
			auto* Log = NewObject<UStaticMeshComponent>(&Room);
			Log->SetStaticMesh(Billet);
			Log->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Log->SetWorldLocationAndRotation(Fire + FVector(0, 0, 14 + I * 2.), FRotator(84, I * 69., 0));
			Log->RegisterComponent();
		}
		auto* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
		auto* Flame = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Camp/M_Flame.M_Flame"));
		for (double Yaw : {0., 90.})
		{
			auto* Sheet = Piece(Plane, Fire + FVector(0, 0, 57), {96, 118, 100}, Flame, {0, Yaw, 90});
			Sheet->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Sheet->SetCastShadow(false);
		}
		Light(Fire + FVector(0, 0, 90), {1, .35f, .08f}, 4200, 820);
	}
};
} // namespace

AVaultSunArch::AVaultSunArch()
{
	// Beyond the sill by a full capsule diameter. Cover the stairs throughout the lift.
	auto* Passage = CreateDefaultSubobject<UBoxComponent>(TEXT("Passage"));
	Passage->SetupAttachment(GetRootComponent());
	Passage->SetRelativeLocation({100, 0, 0});
	Passage->InitBoxExtent({20, 125, 330});
	Passage->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Passage->SetCollisionResponseToAllChannels(ECR_Ignore);
	Passage->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void AVaultSunArch::NotifyActorBeginOverlap(AActor* Other)
{
	Super::NotifyActorBeginOverlap(Other);
	if (auto* Hero = Cast<AVaultCharacter>(Other); Hero && Hero->GetActorLocation().X > GetActorLocation().X)
		Hero->Discover(VaultSmithy::Passed);
}

FVaultOffer AVaultSunArch::Offer() const
{
	if (!AVaultDoor::Offer().bAvailable)
		return {};
	const auto* Player = GetWorld()->GetFirstPlayerController();
	const auto* Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
	if (!Hero)
		return {};
	// Nobody who has brought the Namesake home needs the lesson, even if they have sold the sword.
	if (Hero->HasCompleted(VaultNamesake::Id))
		return {TEXT("Open sun arch"), true};
	if (!Hero->HasDiscovered(VaultSmithy::Complete))
		return {VaultSmithy::Instruction(*Hero), false};
	const auto* Pack = Hero->FindComponentByClass<UVaultInventory>();
	for (const auto& Stack : Pack->Stacks())
		if (Stack.Instance == VaultSmithy::FirstSword && Stack.Item == TEXT("IronSword"))
			return {TEXT("Open sun arch"), true};
	return {TEXT("Bring the iron sword you forged with Bryn."), false};
}

void AVaultGameMode::BuildHollowmere(bool RequireLesson)
{
	Adventures = {VaultNamesake::Adventure(), VaultMineAdventure::Adventure(),
	              VaultHouseAdventure::Adventure()};
	auto* Village = GetWorld()->SpawnActor<AActor>();
	const FHollowmere Town{
	    {*Village, Block, Kit.FindChecked(TEXT("Cylinder")), Kit.FindChecked(TEXT("Cone"))}};
	Town.Square();
	DressHollowmere(Town);
	BuildShop();
	auto* Arch = NewObject<UStaticMeshComponent>(Village);
	Arch->SetStaticMesh(Kit.FindChecked(TEXT("Portal")));
	Arch->SetCollisionProfileName(TEXT("BlockAll"));
	Arch->SetWorldLocation({-1200, 0, 300});
	Arch->RegisterComponent();
	if (RequireLesson)
	{
		auto* Gate =
		    GetWorld()->SpawnActor<AVaultSunArch>(Arch->GetComponentLocation(), FRotator::ZeroRotator);
		Gate->Configure(Kit.FindChecked(TEXT("Gate")), 290);
		UVaultStableId::Assign(*Gate, TEXT("Hollowmere.Square.SunArch"));
	}
}
