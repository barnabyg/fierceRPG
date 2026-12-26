#include "VaultSpeaker.h"
#include "VaultCharacter.h"
#include "VaultInstalled.h"
#include "Animation/AnimSequence.h"
#include "Components/AudioComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Sound/SoundWave.h"
#include "UObject/ConstructorHelpers.h"

void AVaultPosedSpeaker::Present(const FVaultPresentation& Settings)
{
	PoseSettings = Settings;
	PrimaryActorTick.bCanEverTick = true;
}

void AVaultPosedSpeaker::Dress(const TCHAR* Folder, const FVaultPresentation& Settings)
{
	Present(Settings);
	BodyPose = CreateDefaultSubobject<UPoseableMeshComponent>(TEXT("Outfit"));
	BodyPose->SetupAttachment(RootComponent);
	BodyPose->SetRelativeRotation(FRotator(0, -90, 0));
	auto Fit = [Folder](USkinnedMeshComponent& Part, const TCHAR* Name) {
		ConstructorHelpers::FObjectFinder<USkeletalMesh> Asset(
		    *FString::Printf(TEXT("/Game/%s/%s/%s.%s"), Folder, Name, Name, Name));
		Part.SetSkinnedAssetAndUpdate(Asset.Object);
		Part.SetCollisionEnabled(ECollisionEnabled::NoCollision);
	};
	Fit(*BodyPose, TEXT("Outfit"));
	for (const TCHAR* Name : {TEXT("Head"), TEXT("Hands")})
	{
		auto* Part = CreateDefaultSubobject<USkeletalMeshComponent>(Name);
		Part->SetupAttachment(BodyPose);
		Fit(*Part, Name);
		Part->SetLeaderPoseComponent(BodyPose);
	}
}

namespace
{
// Blender's seated mesh faces component +Y. Positive rotation about X lifts the chin.
FQuat Lift(double Degrees)
{
	return FQuat(FVector::ForwardVector, FMath::DegreesToRadians(Degrees));
}

FQuat TurnTowards(double Degrees)
{
	return FQuat(FVector::UpVector, FMath::DegreesToRadians(Degrees));
}

FRotator FocusOnPlayer(const FVaultPresentation& Settings, const FVector& Offset, bool Listening,
                       const FRotator& LookAround, double PromptFocus)
{
	FRotator Focus = Settings.Rest;
	const FRotator Aim = Offset.Rotation();
	// A working speaker can notice a passer-by without leaving the task completely.
	const double Near = Listening ? 1. : PromptFocus * (1. - FMath::SmoothStep(235., 340., Offset.Size()));
	const double Weight = Near * (1. - FMath::SmoothStep(74., 105., FMath::Abs(Aim.Yaw)));
	const double Range = Settings.MotionRange;
	Focus.Pitch = FMath::Lerp(
	    Focus.Pitch, FMath::Clamp(Aim.Pitch - Settings.BindPitch, -16. * Range, 25. * Range), Weight);
	Focus.Yaw = FMath::Lerp(Focus.Yaw, FMath::Clamp(Aim.Yaw, -61. * Range, 61. * Range), Weight);
	// Keep a little movement at the talk prompt while still meeting the player's gaze.
	return Focus + LookAround * (1. - .65 * Weight);
}

// Ease into a gesture, hold it briefly, then take a little longer to settle.
float Gesture(float Time, float Rise, float Release, float End)
{
	return FMath::SmoothStep(0.f, Rise, Time) - FMath::SmoothStep(Release, End, Time);
}

float Blink(float Time)
{
	// A short close, brief contact and slower release. Leave uneven gaps between blinks.
	const float Phase = FMath::Fmod(Time, 13.7f);
	float Amount = 0;
	for (float Start : {1.2f, 5.9f, 9.1f, 11.35f})
	{
		const float T = Phase - Start;
		Amount += FMath::SmoothStep(0.f, .085f, T) - FMath::SmoothStep(.14f, .3f, T);
	}
	return Amount;
}
} // namespace

FVaultSpeech AVaultPosedSpeaker::Recorded(const TCHAR* Name)
{
	const FString Package = FString(TEXT("/Game/MetaHumans/Voice")) / Name;
	return {Installed<USoundWave>(Package), Installed<UAnimSequence>(Package + TEXT("_Lips"))};
}
void AVaultPosedSpeaker::SpeakFrom(USceneComponent& Mouth, FName Socket)
{
	Voice = CreateDefaultSubobject<UAudioComponent>(TEXT("Voice"));
	Voice->SetupAttachment(&Mouth, Socket);
	Voice->bAutoActivate = false;
	Voice->bOverrideAttenuation = true;
	Voice->AttenuationOverrides.bSpatialize = true;
	Voice->AttenuationOverrides.AttenuationShapeExtents = FVector(200, 0, 0);
	Voice->AttenuationOverrides.FalloffDistance = 900;
}
void AVaultPosedSpeaker::Talk(float DeltaSeconds, const UVaultDialogue* Dialogue)
{
	if (!Voice)
		return;
	SaidFor += DeltaSeconds;
	if (bSpeaking && SaidFor >= Saying.Voice->GetDuration())
		bSpeaking = false;
	// Follow the conversation itself, so that every way of leaving it also ends the speech.
	const bool Listening = Dialogue && Dialogue->ActiveSpeaker() == this;
	const int32 Begun = Listening ? Dialogue->LinesBegun() : 0;
	if (Begun == LinesHeard)
		return;
	LinesHeard = Begun;
	if (Listening && Dialogue->Speech().Voice)
	{
		Saying = Dialogue->Speech();
		SaidFor = 0;
		bSpeaking = true;
		Voice->SetSound(Saying.Voice);
		Voice->Play();
	}
	else if (bSpeaking)
	{
		bSpeaking = false;
		Voice->FadeOut(.12f, 0);
	}
}

void AVaultPosedSpeaker::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	auto* Player = GetWorld()->GetFirstPlayerController();
	APawn* Hero = Player ? Player->GetPawn() : nullptr;
	const auto* Dialogue = Hero ? Hero->FindComponentByClass<UVaultDialogue>() : nullptr;
	Talk(DeltaSeconds, Dialogue);
	const bool Listening = Dialogue && Dialogue->ActiveSpeaker() == this;
	const auto& Settings = Presentation();
	const float Step = DeltaSeconds * Settings.Tempo;
	Attention = FMath::FInterpConstantTo(Attention, Listening ? 1.f : 0.f, Step, Listening ? 2.f : 1.3f);
	const float Alert = FMath::SmoothStep(0.f, 1.f, Attention);

	const float Time = GetWorld()->GetTimeSeconds() + Settings.Phase;
	const float Breath = FMath::Sin(Time * UE_HALF_PI * Settings.BreathRate);
	const float Range = Settings.MotionRange;

	// Look up to one side, then down to the other. Let the shoulders follow the eyes.
	const float Idle = FMath::Fmod(Time * Settings.Tempo, 12.4f);
	const float Across = Gesture(Idle - .6f, .24f, 1.35f, 2.f);
	const float Down = Gesture(Idle - 6.1f, .32f, 1.8f, 2.6f);
	const float Lean =
	    (1 - Alert) * (Gesture(Idle - .9f, .8f, 1.35f, 2.4f) - .8f * Gesture(Idle - 6.4f, .9f, 1.8f, 3.f));
	const FRotator LookAround =
	    FRotator(5 * Across - 7 * Down, 13 * Across - 9 * Down, 0) * (Range * (1 - Alert));

	// Follow the actual viewpoint, including the transition and any off-centre view.
	FRotator Focus = Settings.Rest + LookAround;
	if (Player && Hero)
	{
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		// Hold the greeting through a declined offer. Return to work after teaching.
		double PromptFocus = 1.;
		if (Settings.PromptFocus < 1)
		{
			const auto* Visitor = Cast<AVaultCharacter>(Hero);
			if (Visitor && Visitor->HasDiscovered(Conversation.RevisitAfter))
				PromptFocus = Settings.PromptFocus;
		}
		Focus = FocusOnPlayer(Settings, GetActorTransform().InverseTransformPosition(Eye) - Settings.Eyes,
		                      Listening, LookAround, PromptFocus);
	}
	// Keep eye contact on greeting. For a reply, glance aside before the
	// nod, then meet the player again while the chin is still rising.
	ListeningTime = Listening ? ListeningTime + Step : 0.f;
	const bool React = Settings.ReplyYaw != 0;
	float LineTime = React ? ListeningTime : Time * Settings.Tempo;
	float Nod = 0;
	float Aside = 0;
	if (Listening && Dialogue->LastReplyTime() >= 0)
	{
		const float SinceReply = (GetWorld()->GetTimeSeconds() - Dialogue->LastReplyTime()) * Settings.Tempo;
		if (React)
		{
			LineTime = SinceReply;
			Aside = Gesture(SinceReply, .11f, .32f, .52f);
			Nod = Gesture(SinceReply - .08f, .24f, .33f, .85f);
		}
		else
			Nod = Gesture(SinceReply, .21f, .26f, .68f);
	}
	// Let the eyes lead. The chin follows more slowly, with a slight lift on greeting.
	const float Glance = Alert * Range * Gesture(FMath::Fmod(LineTime, 6.7f) - 2.f, .12f, .54f, .68f);
	const FRotator Offset(-6 * Glance - 9 * Aside, 4 * Glance + Settings.ReplyYaw * Aside, 0);
	Gaze = FMath::RInterpTo(Gaze, React ? Focus + Offset : Focus, Step, 16.f);
	const FRotator Chin = Settings.HeadBias + FRotator(.52 * Focus.Pitch + Range * (4 * Alert - 6 * Nod),
	                                                   .62 * Focus.Yaw + .55 * Settings.ReplyYaw * Aside,
	                                                   Range * (2 * Alert + .7 * Breath + 2 * Lean));
	Turn = FMath::RInterpTo(Turn, Chin, Step, 6.f);

	const FQuat Head = TurnTowards(Turn.Yaw) * Lift(Turn.Pitch) *
	                   FQuat(FVector::RightVector, FMath::DegreesToRadians(Turn.Roll));
	// Unchanged presets apply their glance directly after tracking.
	const FRotator Eyes = React ? Gaze : Gaze + Offset;
	const double Pitch = FMath::Clamp(Eyes.Pitch - Turn.Pitch, -12., 14.);
	const double Yaw = FMath::Clamp(Eyes.Yaw - Turn.Yaw, -24., 24.);
	const float Closed = Blink(Time * Settings.BlinkRate);
	if (Express(Head, FVector2D(Yaw, Pitch), Closed))
		return;

	// Reset each local joint before adding to its newly posed parent.
	// The pelvis, feet and any hands weighted to fixed supports stay put.
	auto Pose = [this](FName Bone, FQuat Rotation, FVector Offset = FVector::ZeroVector) {
		BodyPose->ResetBoneTransformByName(Bone);
		FTransform Joint = BodyPose->GetBoneTransformByName(Bone, EBoneSpaces::ComponentSpace);
		Joint.AddToTranslation(Offset);
		Joint.SetRotation(Rotation * Joint.GetRotation());
		BodyPose->SetBoneTransformByName(Bone, Joint, EBoneSpaces::ComponentSpace);
	};
	const FQuat Chest =
	    FQuat(FVector::RightVector, FMath::DegreesToRadians(-1.65 * Lean * Settings.ChestRange)) *
	    Lift(Settings.ChestRange * (.76 * Breath + Settings.Slouch * (1 - Alert)));
	Pose(TEXT("chest"), Chest, FVector(0, .32 * Breath, .39 * Breath + .75 * Alert) * Settings.ChestRange);
	const FQuat Neck = FQuat::Slerp(Chest, Head, .33);
	Pose(TEXT("neck"), Neck * Chest.Inverse());
	Pose(TEXT("head"), Head * Neck.Inverse());

	auto Eye = [&](FName Iris, FName Upper, FName Lower, double Convergence) {
		const FQuat Axis = TurnTowards(Turn.Yaw);
		auto Relative = [&](FQuat Q) { return Axis * Q * Axis.Inverse(); };
		Pose(Iris, Relative(TurnTowards(Yaw + Convergence) * Lift(Pitch)));
		Pose(Upper, Relative(Lift(FMath::Lerp(.35 * Pitch - 2., -24., Closed))));
		Pose(Lower, Relative(Lift(13. * Closed)));
	};
	Eye(TEXT("eye_L"), TEXT("upper_L"), TEXT("lower_L"), 1.4);
	Eye(TEXT("eye_R"), TEXT("upper_R"), TEXT("lower_R"), -1.4);
}
