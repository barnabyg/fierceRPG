#if WITH_DEV_AUTOMATION_TESTS
#include "Animation/AnimSequence.h"
#include "Components/AudioComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "Sound/SoundWave.h"
#include "UnrealClient.h"
#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultMetaHuman.h"
#include "VaultSmithy.h"
#include "VaultTestInput.h"

namespace
{
// Without graphics a face rests. These checks need it to move.
USkeletalMeshComponent* MovingFace(AActor& Speaker)
{
	auto* Face = Cast<USkeletalMeshComponent>(Speaker.GetDefaultSubobjectByName(TEXT("Face")));
	if (Face)
		Face->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
	return Face;
}

// Hear Runa in the two-speaker room. Interrupt her greeting, answer over it and let it finish. Go back
// to it without hearing it again. Then hear the changed words after a discovery. Last, let each speaker take
// her place and start every line.
class FHearRuna final : public IAutomationLatentCommand
{
public:
	explicit FHearRuna(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		if (!Player)
		{
			Test.AddError(TEXT("Missing player"));
			return true;
		}
		const double Now = World->GetTimeSeconds();
		if (Face.IsValid())
			Watch();
		if (Now < Next)
			return false;
		Next = Now + .3;
		auto Tap = [Player](FKey Button) {
			SendVaultKey(Player, Button, true);
			SendVaultKey(Player, Button, false);
		};
		switch (Stage++)
		{
		case 0:
			Player->SetControlRotation(FRotator(-23, 0, 0));
			Next = Now + .75;
			break;
		case 1: {
			Speaker = *TActorIterator<AVaultRuna>(World);
			const auto Line = Speaker->Conversation.Lines.FindChecked(TEXT("Greeting")).Speech;
			if (!Line.Voice)
			{
				// Git leaves the recording and the character out.
				Test.AddInfo(TEXT("No recorded greeting installed"));
				return true;
			}
			if (!Collect())
				return true;
			Length = Line.Voice->GetDuration();
			Test.AddInfo(FString::Printf(TEXT("Recorded greeting lasts %.2f s"), Length));
			Face = MovingFace(*Speaker);
			Time();
			Tap(EKeys::E);
			Next = Now + 3;
			break;
		}
		case 2:
			Test.TestTrue(TEXT("Greeting is spoken"), Speaker->IsSpeaking());
			Test.TestTrue(TEXT("Jaw opens and closes with the words"), Widest > .1 && Swings > 4);
			Tap(EKeys::Escape);
			// Leave one reply silent for the next visit.
			Swap(Speaker->Conversation.Lines.FindChecked(TEXT("Mural")).Speech, Spare);
			break;
		case 3:
			CheckQuiet(TEXT("Leaving"));
			Tap(EKeys::E);
			Next = Now + 1;
			break;
		case 4:
			Test.TestTrue(TEXT("A new visit speaks again from the start"),
			              Speaker->IsSpeaking() && Pose()->LipTime < 1.1);
			Tap(EKeys::E);
			break;
		case 5:
			CheckQuiet(TEXT("A reply without a recording"));
			Tap(EKeys::Escape);
			break;
		case 6:
			Tap(EKeys::E);
			Widest = Blink = 0;
			bRecord = FParse::Param(FCommandLine::Get(), TEXT("CaptureVoice"));
			Next = Now + Length - .3;
			break;
		case 7:
			Test.TestTrue(TEXT("The whole greeting plays while its page stays open"), Speaker->IsSpeaking());
			Test.TestTrue(TEXT("Runa still blinks as she speaks"), Widest > .1 && Blink > .9);
			Next = Now + 1;
			break;
		case 8:
			CheckQuiet(TEXT("The end of the greeting"));
			CheckTiming();
			Tap(EKeys::Escape);
			Swap(Speaker->Conversation.Lines.FindChecked(TEXT("Mural")).Speech, Spare);
			bRecord = false;
			break;
		case 9:
			// The greeting and its two replies, before and after reading Mara's tally.
			Tap(EKeys::E);
			break;
		case 10:
			Tap(EKeys::E);
			break;
		case 11:
			CheckSaying(TEXT("Mural"), false);
			Tap(EKeys::E);
			break;
		case 12:
			CheckQuiet(TEXT("Going back to a greeting already heard"));
			Tap(EKeys::Down);
			Tap(EKeys::E);
			break;
		case 13:
			CheckSaying(TEXT("Relic"), false);
			Tap(EKeys::Escape);
			CastChecked<AVaultCharacter>(Player->GetPawn())->Discover(VaultBelfry::Tally);
			break;
		case 14:
			Tap(EKeys::E);
			break;
		case 15:
			CheckSaying(TEXT("Greeting"), false);
			Tap(EKeys::Down);
			Tap(EKeys::E);
			break;
		case 16:
			CheckSaying(TEXT("Relic"), true);
			Tap(EKeys::Escape);
			Stage = EachLine;
			break;
		case EachLine:
			// Read each recording from whichever page opens first, where one key press starts it.
			for (auto& [Name, Words] : Speaker->Conversation.Lines)
				Words.Speech = Words.KnownSpeech = Speeches[Reading];
			Tap(EKeys::E);
			Widest = 0;
			Swings = 0;
			Next = Now + 2.5;
			break;
		case EachLine + 1:
			Test.TestTrue(FString::Printf(TEXT("%s moves the mouth"), *Speeches[Reading].Voice->GetName()),
			              Speaker->IsSpeaking() && Widest > .1 && Swings > 3);
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureVoice")))
				FScreenshotRequest::RequestScreenshot(FPaths::ScreenShotDir() / TEXT("Voices") /
				                                              Speeches[Reading].Voice->GetName() +
				                                          TEXT(".png"),
				                                      false, false);
			Next = Now + .1;
			break;
		case EachLine + 2:
			Tap(EKeys::Escape);
			break;
		case EachLine + 3:
			CheckQuiet(TEXT("Leaving"));
			++Total;
			Stage = EachLine;
			if (++Reading < Speeches.Num())
				break;
			CheckTiming();
			if (Others.IsEmpty())
			{
				Test.AddInfo(FString::Printf(TEXT("Heard %d recordings"), Total));
				return true;
			}
			Stage = NextSpeaker;
			break;
		case NextSpeaker: {
			const auto Place = Speaker->GetActorTransform();
			Speaker->Destroy();
			Speaker = World->SpawnActor<AVaultMetaHuman>(Others.Pop(), Place);
			Reading = 0;
			if (!Test.TestTrue(TEXT("Speaker is installed"), Speaker.IsValid() && Speaker->IsAssembled()) ||
			    !Collect())
				return true;
			Face = MovingFace(*Speaker);
			Time();
			Next = Now + .75;
			Stage = EachLine;
			break;
		}
		}
		return false;
	}

private:
	UVaultFacePose* Pose() const
	{
		return CastChecked<UVaultFacePose>(Face->GetAnimInstance());
	}
	void Watch()
	{
		const float Jaw = Face->GetAnimInstance()->GetCurveValue(TEXT("CTRL_expressions_jawOpen"));
		Blink = FMath::Max(Blink, Face->GetAnimInstance()->GetCurveValue(TEXT("CTRL_expressions_eyeBlinkL")));
		Widest = FMath::Max(Widest, Jaw);
		// Count each change of direction that is large enough to see.
		if (FMath::Abs(Jaw - Turned) > .04f && (Jaw > Turned) != bOpening)
		{
			bOpening = !bOpening;
			++Swings;
		}
		if ((Jaw > Turned) == bOpening)
			Turned = Jaw;
		if (bRecord && Ticks++ % 2 == 0)
			FScreenshotRequest::RequestScreenshot(
			    FPaths::ScreenShotDir() / FString::Printf(TEXT("RunaVoice/Runa%04d.png"), Ticks / 2), false,
			    false);
	}
	bool Collect()
	{
		Speeches.Reset();
		for (const auto& [Name, Words] : Speaker->Conversation.Lines)
		{
			Speeches.Add(Words.Speech);
			if (!Words.KnownText.IsEmpty())
				Speeches.Add(Words.KnownSpeech);
		}
		for (const auto& Speech : Speeches)
			if (!Test.TestTrue(
			        Speaker->Conversation.Speaker +
			            TEXT(" has a voice and mouth movement of the same length for every line"),
			        Speech.Voice && Speech.Lips &&
			            FMath::IsNearlyEqual(Speech.Voice->GetDuration(), Speech.Lips->GetPlayLength(), .1f)))
				return false;
		return Speeches.Num() > 0;
	}
	// Audible runs report their own position. The silent suite never does.
	void Time()
	{
		*Heard = {};
		CastChecked<UAudioComponent>(Speaker->GetDefaultSubobjectByName(TEXT("Voice")))
		    ->OnAudioPlaybackPercentNative.AddLambda(
		        [Heard = Heard, Speaker = Speaker, Mouth = Face](const UAudioComponent*,
		                                                         const USoundWave* Wave, float Percent) {
			        if (!Speaker.IsValid() || !Speaker->IsSpeaking() || !Mouth.IsValid())
				        return;
			        const auto* Mime = CastChecked<UVaultFacePose>(Mouth->GetAnimInstance());
			        // A replay first hears one last report from the sound it replaced.
			        if (Mime->LipTime < .1)
				        return;
			        const double Lead = Mime->LipTime - Percent * Wave->GetDuration();
			        Heard->Early = FMath::Min(Heard->Early, Lead);
			        Heard->Late = FMath::Max(Heard->Late, Lead);
			        ++Heard->Reports;
		        });
	}
	void CheckTiming()
	{
		if (!Heard->Reports)
			return;
		Test.AddInfo(FString::Printf(TEXT("%s: sound ran from %.0f ms early to %.0f ms late over %d reports"),
		                             *Speaker->Conversation.Speaker, -Heard->Early * 1000, Heard->Late * 1000,
		                             Heard->Reports));
		// ITU-R BT.1359 puts the limits of notice at 45 ms early and 125 ms late.
		Test.TestTrue(TEXT("Lips keep time with the sound"), Heard->Early > -.045 && Heard->Late < .125);
	}
	void CheckSaying(const TCHAR* Name, bool bKnown)
	{
		const auto& Line = Speaker->Conversation.Lines.FindChecked(Name);
		const auto& Speech = bKnown ? Line.KnownSpeech : Line.Speech;
		Test.TestTrue(FString::Printf(TEXT("%s is spoken in the words on the page"), Name),
		              Speaker->IsSpeaking() && Pose()->Lips == Speech.Lips);
	}
	void CheckQuiet(const TCHAR* Cause)
	{
		Test.TestFalse(FString(Cause) + TEXT(" ends the speech"), Speaker->IsSpeaking());
		Test.TestTrue(FString(Cause) + TEXT(" closes the mouth"),
		              Face->GetAnimInstance()->GetCurveValue(TEXT("CTRL_expressions_jawOpen")) < .01f);
	}

	static constexpr int EachLine = 20;
	static constexpr int NextSpeaker = 30;
	TArray<TSubclassOf<AVaultMetaHuman>> Others{AVaultTor::StaticClass(), AVaultEdda::StaticClass(),
	                                            AVaultMara::StaticClass(), AVaultHalvar::StaticClass(),
	                                            AVaultBryn::StaticClass()};
	TArray<FVaultSpeech> Speeches;
	FVaultSpeech Spare;
	int Reading = 0, Total = 0;
	struct FHeard
	{
		double Early = 0;
		double Late = 0;
		int Reports = 0;
	};
	TSharedRef<FHeard> Heard = MakeShared<FHeard>();
	FAutomationTestBase& Test;
	TWeakObjectPtr<AVaultMetaHuman> Speaker;
	TWeakObjectPtr<USkeletalMeshComponent> Face;
	float Length = 0, Widest = 0, Blink = 0, Turned = 0;
	int Swings = 0, Stage = 0, Ticks = 0;
	bool bOpening = false, bRecord = false;
	double Next = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVoiceTest, "HollowVault.Voice",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FVoiceTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FHearRuna(*this));
	return true;
}
#endif
