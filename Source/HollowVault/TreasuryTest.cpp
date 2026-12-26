#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "VaultInventory.h"
#include "VaultSave.h"
#include "VaultCharacter.h"
#include "VaultBelfry.h"
#include "VaultWalk.h"
#include "VaultTake.h"
#include "VaultFrameTimes.h"
#include "Misc/CoreDelegates.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "VaultTestInput.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

namespace
{
// Observe every rendered game frame, including gaps between latent commands.
struct FRouteTimes : FVaultFrameTimes
{
	void Record()
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		if (!Player || !Player->GetPawn())
			return;
		const double X = Player->GetPawn()->GetActorLocation().X;
		Sample(Player->IsPaused() ? 0
		       : X < 1400         ? 1
		       : X < 1800         ? 2
		       : X < 2400         ? 3
		       : X < 3200         ? 4
		       : X < 8600         ? 5
		       : X < 8900         ? 6
		                          : 7);
	}
};
class FLeaveVault final : public IAutomationLatentCommand
{
public:
	FLeaveVault(FAutomationTestBase& InTest, double InRelicX, bool Restored = false, bool Asked = false)
	    : Test(InTest), RelicX(InRelicX), bRestored(Restored), bAsked(Asked)
	{
	}
	bool Update() override
	{
		if (Test.HasAnyErrors())
			return true;
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn())
		{
			Test.AddError(TEXT("No playable HUD"));
			return true;
		}
		Take.Sample(Player);
		if (World->GetTimeSeconds() < Next)
			return false;
		Next = World->GetTimeSeconds() + .15;
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Tap = [&](FKey Button) {
			Key(Button, true);
			Key(Button, false);
		};
		const auto Page = HUD->MenuPage();
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);

		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureTreasury")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		const auto Prompt = HUD->InteractionPrompt();
		if (Stage != 21)
			Test.AddInfo(
			    FString::Printf(TEXT("Stage %d eye %s prompt '%s'"), Stage, *Eye.ToString(), *Prompt));
		switch (Stage++)
		{
		case -1:
			Take.Begin(TEXT("Namesake"), 8);
			Capture(TEXT("Treasury.png"));
			Next += .65;
			break;
		case 0:
			Key(EKeys::W, true);
			Next += 2.52;
			break;
		case 1:
			Key(EKeys::W, false);
			break;
		case 2:
			Test.TestTrue(TEXT("Exit explains missing relic"),
			              Prompt.Contains(TEXT("Need the Namesake relic")));
			Tap(EKeys::E);
			Key(EKeys::W, true);
			Next += .8;
			break;
		case 3:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Locked leaves block the passage"), FMath::Abs(Eye.X - (RelicX + 121)) < 15);
			Test.TestTrue(TEXT("Still free to search"),
			              Page.Title.IsEmpty() && Prompt.Contains(TEXT("Need")));
			Key(EKeys::S, true);
			Next += .28;
			break;
		case 4:
			Key(EKeys::S, false);
			break;
		case 5:
			Player->SetControlRotation((FVector(RelicX, -148, 129) - Eye).Rotation());
			Next += .8;
			break;
		case 6:
			Test.TestTrue(TEXT("Relic is within reach"), Prompt.Contains(TEXT("Take Namesake relic")));
			Capture(TEXT("Namesake.png"));
			break;
		case 7:
			Tap(EKeys::E);
			break;
		case 8:
			Test.TestTrue(TEXT("Pickup gone"), Prompt.IsEmpty());
			Tap(EKeys::E);
			break;
		case 9:
			Tap(EKeys::Tab);
			break;
		case 10:
			if (Page.Pack && Page.Pack->Item == TEXT("Namesake relic") && !bRelicCaptured &&
			    FParse::Param(FCommandLine::Get(), TEXT("CaptureTreasury")))
			{
				Capture(TEXT("RelicPack.png"));
				bRelicCaptured = true;
				--Stage;
				break;
			}
			if (Page.Pack && Page.Pack->Item != TEXT("Namesake relic") && Page.Selected + 1 < Page.Rows.Num())
			{
				Tap(EKeys::Right);
				--Stage;
				break;
			}
			Test.TestTrue(TEXT("The Namesake has an appraisal and a quest designation"),
			              Page.Pack && Page.Pack->Item == TEXT("Namesake relic") &&
			                  Page.Pack->Category.Contains(TEXT("Quest item")) &&
			                  Page.Pack->Appraisal == TEXT("60 marks each"));
			Test.TestTrue(TEXT("Relic carries the remembered engraving"),
			              Page.Body.Contains(bRestored ? TEXT("Ivar") : TEXT("mother's hand")));
			Test.TestTrue(TEXT("Exactly one relic after repeated use"),
			              Page.Rows.FilterByPredicate([](const FString& Row) {
				              return Row.StartsWith(TEXT("Namesake relic"));
			              }) == TArray<FString>{TEXT("Namesake relic   x1")});
			Tap(EKeys::Escape);
			Player->SetControlRotation(FRotator::ZeroRotator);
			Key(EKeys::S, true);
			Next += 1;
			break;
		case 11:
			Key(EKeys::S, false);
			Next += .3;
			break;
		case 12:
			Test.TestTrue(TEXT("Read the gate from the aisle before reaching the prompt"), Prompt.IsEmpty());
			Take.Begin(TEXT("Treasury"), 4);
			Capture(TEXT("Procession.png"));
			Key(EKeys::W, true);
			Next += 1;
			break;
		case 13:
			Key(EKeys::W, false);
			break;
		case 14:
			Test.TestEqual(TEXT("The gate shows where it leads"), Prompt,
			               FString(TEXT("[E] Open gate to Hollowmere")));
			Capture(TEXT("DoubleGate.png"));
			Next += .65;
			break;
		case 15:
			Tap(EKeys::E);
			break;
		case 16:
			Test.TestTrue(TEXT("No overlapping commands"), Prompt.IsEmpty() && Page.Title.IsEmpty());
			Tap(EKeys::E);
			Next += 1.15;
			break;
		case 17:
			Test.TestEqual(TEXT("Both leaves open"), Prompt, FString(TEXT("[E] Close door")));
			Capture(TEXT("Passage.png"));
			Key(EKeys::W, true);
			Next += .69;
			break;
		case 18:
			Key(EKeys::W, false);
			Player->SetControlRotation(FRotator(0, 180, 0));
			break;
		case 19:
			Test.TestTrue(TEXT("Walk through the gate"), Eye.X > RelicX + 175);
			Test.TestEqual(TEXT("Can close from behind"), Prompt, FString(TEXT("[E] Close door")));
			EndEye = Eye;
			Tap(EKeys::E);
			Next += 2;
			break;
		case 20:
			Test.TestTrue(TEXT("An occupied gate reopens without pushing"),
			              Eye.Equals(EndEye, 2) && Prompt == TEXT("[E] Close door"));
			Player->SetControlRotation(FRotator::ZeroRotator);
			Key(EKeys::W, true);
			Deadline = World->TimeSeconds + 15;
			break;
		case 21:
			if (Eye.X > -2690 && World->TimeSeconds < Deadline)
			{
				Next = 0;
				--Stage;
				break;
			}
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("Passage returns to the square without finishing"),
			              Eye.X < -2680 && Eye.Z > 440 && Page.Title.IsEmpty());
			Test.TestEqual(TEXT("The return objective points to the well"), HUD->ArrivalObjective(),
			               FString(TEXT("Return the Namesake at the well.")));
			break;
		case 22:
			Player->SetControlRotation((FVector(-2650, 180, 369) - Eye).Rotation());
			Next += .8;
			break;
		case 23:
			Test.TestEqual(TEXT("Offer the choice at the well"), Prompt,
			               FString(TEXT("[E] Return the Namesake")));
			Capture(TEXT("Homecoming.png"));
			break;
		case 24:
			if (bAsked && Question < 6)
			{
				Ask(*Player, Page, Prompt);
				Capture(TEXT("WellChoice.png"));
				--Stage;
				break;
			}
			Tap(bAsked ? EKeys::Enter : EKeys::E);
			break;
		case 25:
			Test.TestTrue(TEXT("Ending names the recovered relic and offers to go on"),
			              Page.Title == TEXT("Adventure complete") && Page.Body.Contains(TEXT("Namesake")) &&
			                  Page.Body.Contains(TEXT("well")) &&
			                  Page.Help.Contains(FVaultBinding{TEXT("E / Esc"), TEXT("Continue")}));
			Test.TestTrue(TEXT("Departure matches the burial rite"),
			              Page.Body.Contains(bRestored ? TEXT("Ivar") : TEXT("families in the valley")));
			Tap(EKeys::Tab);
			Key(EKeys::W, true);
			EndEye = Eye;
			Next += .7;
			if (FParse::Param(FCommandLine::Get(), TEXT("RecordAdventure")))
			{
				UAudioMixerBlueprintLibrary::StopRecordingOutput(World, EAudioRecordingExportType::WavFile,
				                                                 TEXT("Adventure"), TEXT(""));
				Next += 2; // Allow the asynchronous WAV writer to finish before test exit.
			}
			break;
		case 26:
			Key(EKeys::W, false);
			Test.TestTrue(TEXT("The pack and movement leave the ending in place"),
			              Page.Title == TEXT("Adventure complete") && Prompt.IsEmpty() &&
			                  Eye.Equals(EndEye, 1));
			Capture(TEXT("Departure.png"));
			break;
		case 27:
			// The page closes with either key.
			Tap(bAsked ? EKeys::Escape : EKeys::E);
			break;
		case 28:
			Test.TestTrue(
			    TEXT("The player still stands by the well, without the relic"),
			    Page.Title.IsEmpty() && Eye.Equals(EndEye, 1) &&
			        Prompt == TEXT("The Namesake rests on the rim") &&
			        !Player->GetPawn()->FindComponentByClass<UVaultInventory>()->Has(TEXT("Namesake")));
			Tap(EKeys::E);
			Player->SetControlRotation((FVector(-2693, 194, 402) - Eye).Rotation());
			Next += .5;
			break;
		case 29:
			Test.TestTrue(TEXT("The well has nothing more to ask, and the relic says where it is"),
			              Page.Title.IsEmpty() && Prompt == TEXT("The Namesake rests on the rim"));
			Capture(TEXT("AfterReturn.png"));
			Next += .5;
			break;
		case 30:
			Key(EKeys::S, true);
			Next += .8;
			break;
		default:
			Key(EKeys::S, false);
			Test.TestTrue(TEXT("The player can walk on"), Eye.Y < EndEye.Y - 50);
			return true;
		}
		return false;
	}

private:
	// Decline with Esc and with the first reply before returning the relic.
	void Ask(APlayerController& Player, const FVaultPage& Page, const FString& Prompt)
	{
		auto Tap = [&Player](FKey Button) {
			SendVaultKey(&Player, Button, true);
			SendVaultKey(&Player, Button, false);
		};
		const auto* Pack = Player.GetPawn()->FindComponentByClass<UVaultInventory>();
		if (Question % 2 == 0)
		{
			Test.TestTrue(TEXT("Declining keeps the relic, the roll and the well prompt"),
			              Page.Title.IsEmpty() && Prompt == TEXT("[E] Return the Namesake") &&
			                  Pack->Has(TEXT("Namesake")) && Pack->Has(TEXT("PassengerRoll")));
			Tap(EKeys::E);
		}
		else
		{
			Test.TestTrue(TEXT("The well says what can no longer be done"),
			              Page.Title == TEXT("Hollowmere's well") &&
			                  Page.Body.Contains(TEXT("can never be restored")) && Page.Rows.Num() == 2 &&
			                  Page.Selected == 0);
			Tap(Question == 1 ? EKeys::Escape : Question == 3 ? EKeys::E : EKeys::Down);
		}
		Question++;
	}
	FAutomationTestBase& Test;
	FVaultTake Take;
	double Deadline = 0;
	double RelicX;
	bool bRestored;
	const bool bAsked;
	int32 Question = 0;
	FVector EndEye = FVector::ZeroVector;
	int Stage = -1;
	bool bRelicCaptured = false;
	double Next = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTreasuryTest, "HollowVault.Treasury",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTreasuryTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FLeaveVault(*this, 5275));
	ADD_LATENT_AUTOMATION_COMMAND(FFunctionLatentCommand([this] {
		TestFalse(TEXT("A practice room writes no save, even at the well"),
		          FVaultSaveStore().ReadLatest().Id.IsValid());
		return true;
	}));
	return true;
}
// The roll alone is enough to make the well ask. Without any lead, the ordinary scenarios end at once.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWellChoiceTest, "HollowVault.WellChoice",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FWellChoiceTest::RunTest(const FString&)
{
	auto* World = GEngine->GetCurrentPlayWorld();
	auto* Player = World ? World->GetFirstPlayerController() : nullptr;
	auto* Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
	if (!TestNotNull(TEXT("Playable hero"), Hero))
		return false;
	auto Fresh = [World] {
		FActorSpawnParameters Options;
		Options.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		return World->SpawnActor<AVaultCharacter>(FVector(0, 0, -5000), FRotator::ZeroRotator, Options);
	};
	for (FName Lead : {VaultBelfry::Tally, VaultBelfry::Lesson})
	{
		auto* Visitor = Fresh();
		TestFalse(TEXT("No lead, no question"), VaultBelfry::IsCrossingUnfinished(*Visitor));
		Visitor->Discover(Lead);
		TestTrue(*FString::Printf(TEXT("%s is a lead"), *Lead.ToString()),
		         VaultBelfry::IsCrossingUnfinished(*Visitor));
		Visitor->Discover(VaultBelfry::Rite);
		TestFalse(TEXT("The rite settles it"), VaultBelfry::IsCrossingUnfinished(*Visitor));
		Visitor->Destroy();
	}
	TestTrue(TEXT("Carry the roll"), Hero->FindComponentByClass<UVaultInventory>()->Collect(
	                                     {TEXT("Ferry.Roll"), TEXT("PassengerRoll"), 1}));
	ADD_LATENT_AUTOMATION_COMMAND(FLeaveVault(*this, 5275, false, true));
	return true;
}
void VaultWalk::QueueDeparture(FAutomationTestBase& Test, bool bRestored)
{
	ADD_LATENT_AUTOMATION_COMMAND(FLeaveVault(Test, 9675, bRestored));
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAdventureTest, "HollowVault.Adventure",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FAdventureTest::RunTest(const FString&)
{
	const bool RecordAudio = FParse::Param(FCommandLine::Get(), TEXT("RecordAdventure"));
	if (RecordAudio)
		UAudioMixerBlueprintLibrary::StartRecordingOutput(GEngine->GetCurrentPlayWorld(), 210);
	auto Frames = MakeShared<FRouteTimes>();
	FDelegateHandle Handle;
	if (FParse::Param(FCommandLine::Get(), TEXT("ProfileVault")))
		Handle = FCoreDelegates::OnEndFrame.AddSP(Frames, &FRouteTimes::Record);
	VaultWalk::QueueGreeting(*this);
	VaultWalk::QueueRetryVictory(*this);
	VaultWalk::QueueDeparture(*this);
	ADD_LATENT_AUTOMATION_COMMAND(FFunctionLatentCommand([this, Frames, Handle]() {
		FCoreDelegates::OnEndFrame.Remove(Handle);
		Frames->Report(*this);
		return true;
	}));
	return true;
}
#endif
