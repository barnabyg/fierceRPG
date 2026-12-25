#include "VaultGameMode.h"
#include "VaultDeep.h"
#include "Sound/SoundWave.h"
#include "VaultCharacter.h"
#include "VaultFareCounter.h"
#include "VaultKeeper.h"
#include "VaultVitality.h"
#include "VaultMetaHuman.h"
#include "VaultHUD.h"
#include "VaultDoor.h"
#include "VaultPuzzle.h"
#include "VaultCamp.h"
#include "VaultPickup.h"
#include "VaultSentinel.h"
#include "VaultRoughMine.h"
#include "VaultStableId.h"
#include "VaultVillageArt.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/PostProcessVolume.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
FVaultHinge OakDoor()
{
	return {LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/OakLeaf.OakLeaf")),
	        {20, 220, 276},
	        LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/OakSwing.OakSwing")),
	        LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/OakLatch.OakLatch")),
	        LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/OakFrame.OakFrame"))};
}
// The stairs to the Barrow. The double gate from the treasury comes out here too. The IDs are permanent.
FVaultWay SunArchWay()
{
	return {// Where the home gate comes out, clear of the arch.
	        {TEXT("Hollowmere.Square"), {-1570, 0, 300}, 180, TEXT("the Hollowmere square")},
	        // On the village side, because the stairs begin beyond the arch.
	        {TEXT("Hollowmere.SunArch"), {-1350, 0, 300}, 0, TEXT("the sun arch")},
	        // The arch stands between these lines.
	        -1550,
	        -1100};
}
// The gate to the western road. The IDs are permanent.
FVaultWay WestGateWay()
{
	return {// Inside the village and clear of the gate, whether it is shut or open.
	        {TEXT("Hollowmere.WestGate"), {-4230, -30, 300}, 0, TEXT("the west gate")},
	        // The level rest half way up. Nobody can save here before the gate has opened.
	        {TEXT("Hollowmere.WestRoad"), {-5600, -549, 874}, 180, TEXT("the western road")},
	        // The gate and the first slope lie between these lines.
	        -4300,
	        -5450};
}
} // namespace

AVaultGameMode::AVaultGameMode()
{
	HUDClass = AVaultHUD::StaticClass();
	DefaultPawnClass = AVaultCharacter::StaticClass();
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	Block = Cube.Object;
	for (const TCHAR* Shape : {TEXT("Cylinder"), TEXT("Cone")})
	{
		ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(
		    *FString::Printf(TEXT("/Engine/BasicShapes/%s.%s"), Shape, Shape));
		Kit.Add(FName(Shape), Mesh.Object);
	}
	for (const TCHAR* Name : {TEXT("Bay0"), TEXT("Bay1"), TEXT("Portal"), TEXT("Rib"), TEXT("CampRibNear"),
	                          TEXT("CampRibFar"), TEXT("Gate"), TEXT("EndWall")})
	{
		ConstructorHelpers::FObjectFinder<UStaticMesh> Piece(
		    *FString::Printf(TEXT("/Game/Vault/%s.%s"), Name, Name));
		Kit.Add(FName(Name), Piece.Object);
	}
}

void AVaultGameMode::RestockMerchants()
{
	for (TActorIterator<AVaultFareCounter> Counter(GetWorld()); Counter; ++Counter)
		Counter->Restock();
}

void AVaultGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	if (FParse::Param(FCommandLine::Get(), TEXT("ArmouryRoom")))
	{
		BuildRoutes();
		auto* Exposure = GetWorld()->SpawnActor<APostProcessVolume>();
		Exposure->bUnbound = true;
		Exposure->Settings.bOverride_AutoExposureBias = true;
		Exposure->Settings.AutoExposureBias = -1.7f;
		Exposure->Settings.bOverride_MotionBlurAmount = true;
		Exposure->Settings.MotionBlurAmount = 0;
		auto* Sword = GetWorld()->SpawnActor<AVaultPickup>(FVector(3900, 1130, 83), FRotator::ZeroRotator);
		Sword->Configure({TEXT("Practice.Sun"), TEXT("Sword"), 1});
		UVaultStableId::Assign(*Sword, TEXT("Practice.Armoury.Sword"));
		auto* Dagger = GetWorld()->SpawnActor<AVaultPickup>(FVector(5240, 1940, 81), FRotator::ZeroRotator);
		Dagger->Configure({TEXT("Practice.Dagger"), TEXT("Dagger"), 1});
		UVaultStableId::Assign(*Dagger, TEXT("Practice.Armoury.Dagger"));
		const FVector Entrance(4000, 1070, 0);
		Dungeons = {{{{TEXT("Practice.Armoury.Entrance"), Entrance, 0, TEXT("the armoury entrance")},
		              {TEXT("Practice.Armoury.Floor"), {5505, 1760, 0}, 0, TEXT("the sparring floor")}}}};
		auto* SparringPartner =
		    GetWorld()->SpawnActor<AVaultSentinel>(FVector(5640, 1760, 96), FRotator(0, 180, 0));
		SparringPartner->Life->RewardXP = 0;
		UVaultStableId::Assign(*SparringPartner, TEXT("Practice.Armoury.SparringPartner"));
		// Raking light picks out the axe bevel and the shield as it drops.
		auto* PracticeLight = NewObject<UPointLightComponent>(SparringPartner);
		PracticeLight->SetMobility(EComponentMobility::Movable);
		PracticeLight->SetWorldLocation({5480, 1665, 221});
		PracticeLight->SetIntensity(1350);
		PracticeLight->SetLightColor({1.f, .78f, .51f});
		PracticeLight->SetAttenuationRadius(480);
		PracticeLight->RegisterComponent();
		Start = GetWorld()->SpawnActor<APlayerStart>(Entrance + FVector(0, 0, 100), FRotator(0, 90, 0));
		return;
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("TreasuryRoom")))
	{
		BuildTreasury(4400, true);
		Start = GetWorld()->SpawnActor<APlayerStart>(FVector(4550, 0, 100), FRotator::ZeroRotator);
		return;
	}
	else if (FParse::Param(FCommandLine::Get(), TEXT("InteractionRoom")))
		BuildInteractionRoom();
	else if (FParse::Param(FCommandLine::Get(), TEXT("DialogueRoom")))
	{
		BuildTraversalRoom();
		auto* Exposure = GetWorld()->SpawnActor<APostProcessVolume>();
		Exposure->bUnbound = true;
		Exposure->Settings.bOverride_AutoExposureBias = true;
		Exposure->Settings.AutoExposureBias = -1.5f;
		GetWorld()->SpawnActor<AVaultRuna>(FVector(160, 0, 0), FRotator(0, 180, 0));
		auto* Tor = GetWorld()->SpawnActor<AVaultTor>(FVector(0, 150, 0), FRotator(0, -90, 0));
		Tor->Conversation = {
		    TEXT("Tor"),
		    {{TEXT("Greeting"),
		      FVaultLine{TEXT("You came over the ridge? The thaw took the bridge last night."),
		                 {{TEXT("How can I get home?"), TEXT("River")}}}},
		     {TEXT("River"),
		      FVaultLine{TEXT("Follow the river down to the ferry. My sister will take you across."), {}}}}};
	}
	else if (FParse::Param(FCommandLine::Get(), TEXT("TraversalRoom")))
		BuildTraversalRoom();
	else
	{
		bool Focused = false;
		for (const TCHAR* Flag :
		     {TEXT("CombatRoom"), TEXT("ResourceRoom"), TEXT("ChapelRoom"), TEXT("HoundRoom"),
		      TEXT("SampleBook"), TEXT("OpenVault"), TEXT("FrostKeeper")})
			Focused |= FParse::Param(FCommandLine::Get(), Flag);
		const bool bConnected = !FParse::Param(FCommandLine::Get(), TEXT("OpenVault"));
		BuildAntechamber(bConnected);
		if (bConnected)
		{
			BuildHollowmere(!Focused);
			VillageWays = {SunArchWay(), WestGateWay()};
		}
		if (!Focused)
		{
			Autosave.UseDisk();
			if (VaultRoughMine::IsOn())
				VaultRoughMine::Build(*this,
				                      {{*GetWorld()->SpawnActor<AActor>(), Block,
				                        Kit.FindChecked(TEXT("Cylinder")), Kit.FindChecked(TEXT("Cone"))}});
			Start = GetWorld()->SpawnActor<APlayerStart>(FVector(-4000, 0, 400), FRotator::ZeroRotator);
			return;
		}
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("CombatRoom")))
	{
		auto* Effigy = GetWorld()->SpawnActor<AVaultEffigy>(FVector(168, 0, 0), FRotator::ZeroRotator);
		UVaultStableId::Assign(*Effigy, TEXT("Practice.Combat.EchoStone"));
	}
	FVector StartPosition(0, 0, 100);
	if (FParse::Param(FCommandLine::Get(), TEXT("HoundRoom")))
	{
		auto* Blade = GetWorld()->SpawnActor<AVaultPickup>(FVector(3200, 0, 1), FRotator::ZeroRotator);
		Blade->Configure({TEXT("Practice.HoundBlade"), TEXT("Sword"), 1});
		UVaultStableId::Assign(*Blade, TEXT("Practice.Hound.Sword"));
		StartPosition.X = 3100;
	}
	else if (FParse::Param(FCommandLine::Get(), TEXT("ChapelRoom")))
	{
		const FVector Entrance(5500, 1750, 0);
		StartPosition = Entrance + FVector(0, 0, 100);
		Dungeons[0].Checkpoints[0] = {TEXT("Practice.Chapel.Entrance"), Entrance, 0,
		                              TEXT("the chapel entrance")};
	}
	Start = GetWorld()->SpawnActor<APlayerStart>(StartPosition, FRotator::ZeroRotator);
}

void AVaultGameMode::StartPlay()
{
	Super::StartPlay();
	// The first frame comes later, so a resumed character is never seen at the start.
	const auto* Player = GetWorld()->GetFirstPlayerController();
	if (auto* Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr)
		Title.Begin(*Hero);
}

void AVaultGameMode::EndPlay(const EEndPlayReason::Type Reason)
{
	Autosave.Flush();
	Super::EndPlay(Reason);
}

AActor* AVaultGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	return Start;
}

void AVaultGameMode::BuildTraversalRoom()
{
	AActor* Room = GetWorld()->SpawnActor<AActor>();
	auto Box = [this, Room](FVector Centre, FVector Size) {
		auto* Mesh = NewObject<UStaticMeshComponent>(Room);
		Mesh->SetStaticMesh(Block);
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		Mesh->SetWorldLocation(Centre);
		Mesh->SetWorldScale3D(Size / 100.);
		Mesh->SetVisibility(true);
		Mesh->RegisterComponent();
	};
	Box({300, 0, -10}, {1600, 1000, 20});
	Box({300, 0, 410}, {1600, 1000, 20});
	for (int Side : {-1, 1})
	{
		Box({300, Side * 510., 200}, {1600, 20, 400});
		Box({300 + Side * 810., 0, 200}, {20, 1000, 400});
	}
	// A 120 cm passage over the centre line, with an open landing beyond.
	Box({500, 0, 180}, {300, 360, 120});
	for (int Side : {-1, 1})
		Box({500, Side * 170., 60}, {300, 20, 120});
	for (int Step = 1; Step <= 5; ++Step)
	{
		Box({100. + Step * 75., -335, Step * 10.}, {75, 220, Step * 20.});
		if (Step < 5)
			Box({850. - Step * 75., -335, Step * 10.}, {75, 220, Step * 20.});
	}

	auto Light = [Room](FVector Position, FLinearColor Colour) {
		auto* Lamp = NewObject<UPointLightComponent>(Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation(Position);
		Lamp->SetIntensity(4500);
		Lamp->SetAttenuationRadius(1100);
		Lamp->SetLightColor(Colour);
		Lamp->RegisterComponent();
	};
	Light({50, -160, 320}, {1, .67f, .38f});
	Light({840, 120, 300}, {.4f, .65f, 1});
}
void AVaultGameMode::BuildInteractionRoom()
{
	auto* World = GetWorld();
	auto* Room = World->SpawnActor<AActor>();
	auto Box = [this, Room](FVector Centre, FVector Size) {
		auto* Mesh = NewObject<UStaticMeshComponent>(Room);
		Mesh->SetStaticMesh(Block);
		Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		Mesh->SetWorldLocation(Centre);
		Mesh->SetWorldScale3D(Size / 100.);
		Mesh->RegisterComponent();
	};
	Box({250, 0, -10}, {900, 400, 20});
	Box({250, 0, 310}, {900, 400, 20});
	for (int Side : {-1, 1})
	{
		Box({250, Side * 210., 150}, {900, 20, 300});
		Box({250 + Side * 460., 0, 150}, {20, 400, 300});
	}
	for (double X : {300., 430.})
	{
		for (int Side : {-1, 1})
			Box({X, Side * 145., 120}, {28, 110, 240});
		Box({X, 0, 270}, {28, 400, 60});
		auto* Door = World->SpawnActor<AVaultDoor>(FVector(X, 0, 0), FRotator::ZeroRotator);
		if (X == 430.)
		{
			Door->SetActorScale3D(FVector(.8));
			Door->ConfigureHinge(OakDoor(), TEXT("Locked - use the wall switch"));
			UVaultStableId::Assign(*Door, TEXT("Practice.Interaction.OakDoor"));
			Dungeons = {{{{TEXT("Practice.Interaction.Switch"), {375, 0, 0}, 0, TEXT("the switch")},
			              {TEXT("Practice.Interaction.Doorway"), {575, 45, 0}, 0, TEXT("the doorway")}}}};
			auto* Switch = World->SpawnActor<AVaultSwitch>(FVector(375, 184, 150), FRotator::ZeroRotator);
			Switch->SetActorScale3D({.65, .32, .56});
			Switch->Configure(Block, Door);
		}
		else
		{
			Door->SetActorLocation({X, 0, 120});
			Door->SetActorScale3D({.16, 1.8, 2.4});
			Door->Configure(Block, 240);
			UVaultStableId::Assign(*Door, TEXT("Practice.Interaction.LiftingDoor"));
		}
	}
	// A partial screen masks the left edge of the first door.
	Box({230, -85, 120}, {14, 110, 240});
	for (double X : {120., 365., 560.})
	{
		auto* Lamp = NewObject<UPointLightComponent>(Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation({X, 40, 245});
		Lamp->SetIntensity(1700);
		Lamp->SetAttenuationRadius(550);
		Lamp->SetLightColor(X < 300 ? FLinearColor(1, .64f, .35f) : FLinearColor(.48f, .73f, 1));
		Lamp->RegisterComponent();
	}
}

void AVaultGameMode::BuildAntechamber(bool WithVillage)
{
	AActor* Room = GetWorld()->SpawnActor<AActor>();
	auto Place = [this, Room](FName Name, double X, bool bVisualOnly = false) {
		auto* Mesh = NewObject<UStaticMeshComponent>(Room);
		Mesh->SetMobility(EComponentMobility::Static);
		Mesh->SetStaticMesh(Kit.FindChecked(Name));
		Mesh->SetCollisionProfileName(bVisualOnly ? TEXT("NoCollision") : TEXT("BlockAll"));
		Mesh->SetWorldLocation(FVector(X, 0, 0));
		Mesh->RegisterComponent();
		return Mesh;
	};
	// Each threshold is shared by the spaces on either side.
	auto Hall = [&Place](double StartX, int Bays) {
		for (int Index = 0; Index < Bays; ++Index)
		{
			double X = StartX + 350 * Index;
			Place((Index % 2) == 0 ? TEXT("Bay0") : TEXT("Bay1"), X);
			if (!Index)
				continue;
			auto* Rib = Place(TEXT("Rib"), X);
			if (X == 550 || X == 900)
			{
				// Preserve the original triangles for movement and interaction traces.
				Rib->SetVisibility(false);
				Place(X == 550 ? TEXT("CampRibNear") : TEXT("CampRibFar"), X, true);
			}
		}
	};
	Hall(-150, 1);
	Place(WithVillage ? TEXT("Portal") : TEXT("EndWall"), -150);
	Place(TEXT("Portal"), 200);
	Hall(200, 4);
	auto PlaceTable = [Room](FVector Position) {
		auto* Table = NewObject<UStaticMeshComponent>(Room);
		Table->SetMobility(EComponentMobility::Static);
		Table->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/Trestle.Trestle")));
		Table->SetCollisionProfileName(TEXT("BlockAll"));
		Table->SetWorldLocation(Position);
		Table->RegisterComponent();
	};
	const FVector CampTable = AVaultCamp::TablePosition;
	PlaceTable(CampTable);
	auto Supply = [this](FName Id, FVaultStack Stack, FVector Position) {
		auto* Pickup = GetWorld()->SpawnActor<AVaultPickup>(Position, FRotator::ZeroRotator);
		Pickup->Configure(Stack);
		UVaultStableId::Assign(*Pickup, Id);
	};
	if (FParse::Param(FCommandLine::Get(), TEXT("CombatRoom")))
	{
		const FVector PracticeTable(70, -120, 0);
		PlaceTable(PracticeTable);
		PlaceTable({70, 120, 0});
		Supply(TEXT("Practice.Combat.Shield"), {TEXT("Practice.Shield"), TEXT("Shield"), 1}, {70, 120, 78});
		Supply(TEXT("Practice.Combat.Sword"), {TEXT("Practice.Sun"), TEXT("Sword"), 1},
		       PracticeTable + FVector(0, 17, 78));
		Supply(TEXT("Practice.Combat.Dagger"), {TEXT("Practice.Dagger"), TEXT("Dagger"), 1},
		       PracticeTable + FVector(0, -17, 78));
	}
	Supply(TEXT("Barrow.Camp.Journal"), {TEXT("Camp.Book"), TEXT("Journal"), 1},
	       CampTable + FVector(-38, 15, 78));
	Supply(TEXT("Barrow.Camp.Flask"), {TEXT("Camp.Flask"), TEXT("Potion"), 1},
	       CampTable + FVector(19, 15, 78));
	if (FParse::Param(FCommandLine::Get(), TEXT("SampleBook")) ||
	    FParse::Param(FCommandLine::Get(), TEXT("ResourceRoom")) ||
	    FParse::Param(FCommandLine::Get(), TEXT("FrostKeeper")))
		Supply(TEXT("Practice.Camp.Sword"), {TEXT("Practice.CampBlade"), TEXT("Sword"), 1},
		       CampTable + FVector(0, -19, 78));

	GetWorld()->SpawnActor<AVaultRuna>(FVector(795, -345, 0), FRotator(0, 112, 0));

	if (FParse::Param(FCommandLine::Get(), TEXT("SampleBook")))
		Supply(TEXT("Practice.Camp.Ledger"), {TEXT("Camp.Ledger"), TEXT("Ledger"), 1},
		       CampTable + FVector(55, 15, 78));
	Place(TEXT("Portal"), 1600);
	const bool bGalleryFixture = FParse::Param(FCommandLine::Get(), TEXT("OpenVault"));
	if (!bGalleryFixture)
	{
		auto* Door = GetWorld()->SpawnActor<AVaultDoor>(FVector(1600, 0, 0), FRotator::ZeroRotator);
		Door->ConfigureHinge(OakDoor());
		UVaultStableId::Assign(*Door, TEXT("Barrow.Camp.Door"));
	}
	if (bGalleryFixture)
	{
		Hall(1600, 2);
		Place(TEXT("EndWall"), 2300);
	}
	else
	{
		Hall(1600, 4);
		Place(TEXT("Portal"), 3000);
		auto* Mural = GetWorld()->SpawnActor<AVaultPuzzle>(FVector(3000, 0, 0), FRotator::ZeroRotator);
		Mural->Build();
		UVaultStableId::Assign(*Mural, TEXT("Barrow.Mural.Puzzle"));
		BuildRoutes();
		Supply(TEXT("Barrow.Cistern.Dagger"), {TEXT("Cistern.Blade"), TEXT("Dagger"), 1}, {3260, -95, 78});
		Supply(TEXT("Barrow.Cistern.FerryFitting"), {TEXT("Cistern.FerryFitting"), TEXT("FerryFitting"), 1},
		       {3289, -80, 78});
		Place(TEXT("Portal"), 7400);
		Hall(7400, 4);
		Place(TEXT("Portal"), 8800);
		auto* Gate = GetWorld()->SpawnActor<AVaultDoor>(FVector(8800, 0, 0), FRotator::ZeroRotator);
		Gate->Configure(Kit.FindChecked(TEXT("Gate")), 290, TEXT("Bound to the keeper"));
		UVaultStableId::Assign(*Gate, TEXT("Barrow.Burial.Gate"));
		const TCHAR* Encounter = FParse::Param(FCommandLine::Get(), TEXT("FrostKeeper"))
		                             ? TEXT("/Game/Keeper/BP_Frost.BP_Frost_C")
		                             : TEXT("/Game/Keeper/BP_Barrow.BP_Barrow_C");
		UClass* KeeperClass = LoadClass<AVaultKeeper>(nullptr, Encounter);
		if (!KeeperClass)
		{
			UE_LOG(LogTemp, Fatal, TEXT("Missing encounter Blueprint %s"), Encounter);
			return;
		}
		FTransform Placement = KeeperClass->GetDefaultObject<AVaultKeeper>()->AdventurePlacement;
		// Encounter blueprints store their placement relative to the original burial hall.
		Placement.AddToTranslation(FVector(4400, 0, 0));
		auto* Keeper = GetWorld()->SpawnActor<AVaultKeeper>(KeeperClass, Placement);
		Keeper->Gate = Gate;
		UVaultStableId::Assign(*Keeper, TEXT("Barrow.Burial.Keeper"));
		DressBurial(*Room);
		BuildTreasury(8800);
	}
	auto Light = [Room](FVector Position, FLinearColor Colour, float Power, float Radius) {
		auto* Lamp = NewObject<UPointLightComponent>(Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation(Position);
		Lamp->SetIntensity(Power);
		Lamp->SetAttenuationRadius(Radius);
		Lamp->SetLightColor(Colour);
		Lamp->RegisterComponent();
		return Lamp;
	};
	auto* Exposure = GetWorld()->SpawnActor<APostProcessVolume>();
	Exposure->bUnbound = true;
	Exposure->Settings.bOverride_AutoExposureBias = true;
	Exposure->Settings.AutoExposureBias = -1.7f;
	Exposure->Settings.bOverride_MotionBlurAmount = true;
	Exposure->Settings.MotionBlurAmount = 0;
	for (double X : {420., 900., 1380.})
		Light({X, -521, 238}, {.34f, .51f, .72f}, 440, 660);
	// Skim the chipped edges from opposite ends of the right aisle.
	Light({416, 358, 206}, {.39f, .56f, .74f}, 485, 530);
	auto* Bay = Light({1070, 290, 320}, {.34f, .54f, .78f}, 990, 580);
	Bay->SetVolumetricScatteringIntensity(2.8f);
	// Cool spill from the shaft lifts the dark bases without a second hard shadow.
	auto* Spill = Light({710, 315, 115}, {.35f, .55f, .75f}, 390, 505);
	Spill->SetCastShadows(false);
	Spill->SetSpecularScale(0);
	Spill->SetVolumetricScatteringIntensity(0);
	for (double X : {435., 1110.})
		Light({X, 522, 185}, {.34f, .51f, .72f}, 245, 570)->SetCastShadows(false);
	Light({-30, -35, 240}, {.45f, .61f, 1}, 890, 680);
	GetWorld()->SpawnActor<AVaultCamp>();
	Light({680, 190, 475}, {.45f, .65f, 1}, 6100, 1300);
	Light({1350, 55, 320}, {1, .63f, .31f}, 1850, 850);
	Light({2050, -90, 330}, {.4f, .64f, 1}, 5000, 920);
	if (!bGalleryFixture)
	{
		Light({2220, 80, 285}, {1, .58f, .24f}, 4200, 700);
		Light({2670, -120, 530}, {.42f, .85f, 1}, 7300, 910);
		Light({2740, 200, 170}, {1, .44f, .15f}, 1750, 620);
		Light({3150, 0, 220}, {.36f, .78f, 1}, 3500, 600);
		auto Carving = [Room](UStaticMesh* Asset, FVector Position, double Yaw) {
			auto* Mesh = NewObject<UStaticMeshComponent>(Room);
			Mesh->SetMobility(EComponentMobility::Static);
			Mesh->SetStaticMesh(Asset);
			Mesh->SetCollisionProfileName(TEXT("BlockAll"));
			Mesh->SetWorldLocationAndRotation(Position, FRotator(0, Yaw, 0));
			Mesh->RegisterComponent();
		};
		Carving(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Keeper/Eclipse.Eclipse")), {8670, 0, 491}, 0);
		auto* Bier = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Keeper/Bier.Bier"));
		for (double Side : {-1., 1.})
		{
			for (double X : {7610., 7940., 8270., 8600.})
			{
				Carving(Bier, {X, Side * 365, 0}, Side > 0 ? 180 : 0);
				Light({X, Side * 280, 213}, {1, .34f, .09f}, 620, 365);
			}
		}
		Light({8030, -75, 490}, {.17f, .64f, .85f}, 7500, 1080);
		Light({8540, 90, 440}, {1, .47f, .16f}, 3800, 690);
		Light({8540, -45, 185}, {.3f, .53f, 1}, 1150, 540);
	}
}
