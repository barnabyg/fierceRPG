#include "VaultGameMode.h"
#include "Components/SpotLightComponent.h"
#include "VaultDoor.h"
#include "VaultFareCounter.h"
#include "VaultStonework.h"
#include "Sound/SoundWave.h"

#include "Presentation/Halvar.h"
#include "VaultBelfry.h"
#include "VaultMetaHuman.h"
#include "VaultMineAdventure.h"
#include "VaultNamesake.h"
#include "VaultSmithy.h"
#include "VaultStableId.h"

AVaultHalvar::AVaultHalvar()
{
	auto Pose = Standing();
	Pose.Rest = {-15, -26, 0};
	Pose.Phase = 5.9f;
	Pose.ReplyYaw = 4;
	// Lean in over the counter.
	Pose.Lens.X = 116;
	if (!Assemble(TEXT("Halvar"), Pose))
		Dress(TEXT("Halvar"), VaultPresentation::ForHalvar());
	Conversation.Speaker = TEXT("Halvar");
	Conversation.Lines.Add(
	    TEXT("Greeting"),
	    FVaultLine{TEXT("Welcome to Hollowmere! If you'd like to buy or sell anything, just put your marks "
	                    "or your salvage on the bronze pan. Before you go down to help Runa, have a word "
	                    "with Bryn, our blacksmith by the well."),
	               {}});
	Conversation.CarriedItemGreeting = TEXT("Namesake");
	Conversation.Lines.Add(Conversation.CarriedItemGreeting,
	                       FVaultLine{TEXT("You've brought the Namesake home! Take it over to the well, just "
	                                       "outside my shop. Everyone will want to see it."),
	                                  {}});
	Conversation.RevisitAfter = VaultSmithy::Lesson;
	const FName Home(TEXT("Home")), West(TEXT("West"));
	Conversation.OutcomeGreetings = {FVaultOutcome{VaultSmithy::BoughtIngot},
	                                 FVaultOutcome{VaultSmithy::Complete},
	                                 FVaultOutcome{Home, VaultNamesake::Id}};
	Conversation.Lines.Add(
	    Home,
	    FVaultLine{TEXT("I went out to the well and read the Namesake all the way round, and I found some of "
	                    "my own family on it. Bryn and I were so pleased to have it home that we've both put "
	                    "out fresh goods."),
	               {{TEXT("Is there more I can do?"), West}},
	               NAME_None,
	               VaultBelfry::Rite,
	               TEXT("There are twelve more names on the rim now, for the people from the last ferry. I "
	                    "went out and counted them, and then I counted them again to be sure that nobody was "
	                    "missing. Bryn and I were so pleased that we've both put out fresh goods.")});
	Conversation.Lines.Add(
	    West,
	    FVaultLine{TEXT("You should talk to Bryn at the forge. There's an old road that leads west out of "
	                    "the village, and Bryn knows where it goes."),
	               {},
	               NAME_None,
	               VaultMineAdventure::Lead,
	               TEXT("So Bryn has told you about the mine. I'm afraid I don't know any more than that. "
	                    "It's been shut for years, and nobody here likes to talk about the reason.")});
	Conversation.Lines.Add(VaultSmithy::Complete,
	                       FVaultLine{TEXT("So Bryn is sending you down to Runa. Follow the path through the "
	                                       "sun arch, and you'll find her by her fire."),
	                                  {}});
	Conversation.Lines.Add(VaultSmithy::BoughtIngot,
	                       FVaultLine{TEXT("I see you've bought your iron. Take it to Bryn's anvil, over by "
	                                       "the well, and you can make your sword there."),
	                                  {}});
	Conversation.Lines.Add(TEXT("Revisit"),
	                       FVaultLine{TEXT("If it's an iron ingot you need, Bryn sells those at the counter "
	                                       "by the well. I only deal in provisions here, and I buy salvage."),
	                                  {}});
	Record(TEXT("Greeting"), TEXT("HalvarGreeting"));
	Record(TEXT("Revisit"), TEXT("HalvarLesson"));
	Record(VaultSmithy::BoughtIngot, TEXT("HalvarIngot"));
	Record(VaultSmithy::Complete, TEXT("HalvarReady"));
	Record(Conversation.CarriedItemGreeting, TEXT("HalvarNamesake"));
	Record(Home, TEXT("HalvarHome"), TEXT("HalvarHomeKnown"));
	Record(West, TEXT("HalvarWest"), TEXT("HalvarWestKnown"));
}

void AVaultGameMode::BuildShop()
{
	const FVector Sill(-2700, -720, 300);
	const FRotator FacingSquare(0, 90, 0);
	auto* Door = GetWorld()->SpawnActor<AVaultDoor>(Sill, FacingSquare);
	Door->ConfigureHinge({LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/CottageLeaf.CottageLeaf")),
	                      {10, 144, 228},
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/CottageSwing.CottageSwing")),
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/CottageLatch.CottageLatch")),
	                      LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/CottageFrame.CottageFrame"))});
	UVaultStableId::Assign(*Door, TEXT("Hollowmere.Shop.Door"));

	auto* Store = GetWorld()->SpawnActor<AActor>();
	const FVaultStonework Shop{*Store, Block, Kit.FindChecked(TEXT("Cylinder")),
	                           Kit.FindChecked(TEXT("Cone"))};
	auto* Building = NewObject<UStaticMeshComponent>(Store);
	Building->SetMobility(EComponentMobility::Static);
	Building->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/Provisions.Provisions")));
	Building->SetCollisionProfileName(TEXT("BlockAll"));
	Building->SetWorldLocationAndRotation({-2700, -1080, 300}, FacingSquare);
	Building->RegisterComponent();
	Shop.Sign({-2700, -641, 572}, TEXT("PROVISIONS"), 39);
	Shop.Light({-2700, -519, 514}, {1, .62f, .32f}, 7500, 525);
	// A broad pool from the existing right casement, directed into the room.
	auto* Daylight = NewObject<USpotLightComponent>(Store);
	Daylight->SetMobility(EComponentMobility::Movable);
	Daylight->SetWorldLocationAndRotation(FVector(-2423, -766, 494), FRotator(-18, -114, 0));
	Daylight->SetLightColor({.78f, .89f, 1.f});
	Daylight->SetIntensity(53000);
	Daylight->SetAttenuationRadius(790);
	Daylight->SetSourceRadius(38);
	Daylight->SetInnerConeAngle(20);
	Daylight->SetOuterConeAngle(54);
	Daylight->RegisterComponent();

	// Bring the counter light closer to Halvar, from the right casement side.
	Shop.Light({-2640, -1240, 483}, {1, .91f, .8f}, 7350, 265);
	// Keep a little reflected warmth on the balance and the left shelving.
	Shop.Light({-2880, -1035, 515}, {1, .54f, .26f}, 2650, 590);
	// Grazing bounce across the left rim and the jars beneath, clear of the pan.
	Shop.Light({-2890, -1265, 450}, {1, .86f, .69f}, 4750, 180);
	// Local light just outside each flame, clear of the opaque candle mesh.
	for (double X : {-2844., -2556.})
	{
		auto* Flame = NewObject<UPointLightComponent>(Store);
		Flame->SetMobility(EComponentMobility::Movable);
		Flame->SetWorldLocation({X, -1175, 500});
		Flame->SetLightColor({1, .46f, .16f});
		Flame->SetIntensity(1050);
		Flame->SetSourceRadius(5);
		Flame->SetAttenuationRadius(265);
		Flame->RegisterComponent();
	}
	// Stop the unshadowed shelf bounce at the front and rear plaster.
	auto* Bounce = Shop.Light({-2424, -1080, 468}, {1, .85f, .68f}, 3700, 340);
	Bounce->SetCastShadows(false);
	auto* Counter =
	    GetWorld()->SpawnActor<AVaultFareCounter>(FVector(-2700, -1240, 394), FRotator::ZeroRotator);
	Counter->SetUp(EVaultMerchant::Halvar);
	UVaultStableId::Assign(*Counter, TEXT("Hollowmere.Shop.Counter"));
	// The project's own Halvar sits on the raised boards. The licensed figure stands on the shop
	// floor close to the counter, which hides the boards crossing his shins.
	const FVector Place =
	    GetDefault<AVaultHalvar>()->IsAssembled() ? FVector(-2700, -1302, 300) : FVector(-2700, -1340, 334);
	GetWorld()->SpawnActor<AVaultHalvar>(Place, FacingSquare);
}
