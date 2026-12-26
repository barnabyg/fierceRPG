#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultMenu.h"
#include "VaultPresentation.h"
#include "VaultSpeaker.generated.h"

USTRUCT(BlueprintType)
struct FVaultReply
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FString Label;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName Next;
};

// A recording and the mouth movement solved from it.
USTRUCT(BlueprintType)
struct FVaultSpeech
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Conversation")
	TObjectPtr<class USoundWave> Voice = nullptr;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	TObjectPtr<class UAnimSequence> Lips = nullptr;
};

USTRUCT(BlueprintType)
struct FVaultLine
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Conversation", meta = (MultiLine = true))
	FString Text;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	TArray<FVaultReply> Replies;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName Discovery = NAME_None;
	// After this discovery, show KnownText instead. Use it to drop directions already followed. A line with a
	// Discovery of its own is always told in full the first time, even to a player who has this one.
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName KnownAfter = NAME_None;
	UPROPERTY(EditAnywhere, Category = "Conversation", meta = (MultiLine = true))
	FString KnownText;
	// Text and KnownText read aloud. Either may be silent.
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FVaultSpeech Speech;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FVaultSpeech KnownSpeech;
};

// A line that replaces the greeting once the player has made the discovery of the same name, or has completed
// the adventure if one is given.
USTRUCT(BlueprintType)
struct FVaultOutcome
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName Line;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName Completed = NAME_None;
};

USTRUCT(BlueprintType)
struct FVaultConversation
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FString Speaker;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	TMap<FName, FVaultLine> Lines;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName RevisitAfter = NAME_None;
	// The last outcome in this list that has happened takes priority over the usual revisit.
	UPROPERTY(EditAnywhere, Category = "Conversation")
	TArray<FVaultOutcome> OutcomeGreetings;
	// Carrying this item gives its matching line priority over all discoveries.
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FName CarriedItemGreeting = NAME_None;
	// Let an outcome outrank the carried item instead.
	UPROPERTY(EditAnywhere, Category = "Conversation")
	bool bOutcomeOutranksItem = false;
};

class AVaultSpeaker;

UCLASS()
class UVaultDialogue : public UActorComponent, public IVaultMenu
{
	GENERATED_BODY()
public:
	void BeginConversation(AVaultSpeaker& Speaker);
	AVaultSpeaker* ActiveSpeaker() const;
	double LastReplyTime() const
	{
		return ReplyTime;
	}
	// This rises each time someone begins a line, even the same one again. It is never zero by then.
	int32 LinesBegun() const
	{
		return Begun;
	}
	// The recording of the words on the page. It is empty on going back to a greeting already heard in this
	// conversation.
	const FVaultSpeech& Speech() const;
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;

private:
	TWeakObjectPtr<AVaultSpeaker> Participant;
	FVaultConversation Conversation;
	FName Current;
	// The line this conversation opened with. Replies lead back to it or to the greeting.
	FName Opening;
	TSet<FName> GreetingsHeard;
	bool bHeard = false;
	double ReplyTime = -1;
	int32 Begun = 0;
	// Whether discoveries have replaced the line's Text with its KnownText. Settled as the line begins.
	bool bKnown = false;
	const FVaultLine& Line() const;
	void BeginLine(FName Name);
	int32 Selected = 0;
};

UCLASS(Abstract, Blueprintable)
class AVaultSpeaker : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultSpeaker();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	UPROPERTY(EditAnywhere, Category = "Conversation")
	FVaultConversation Conversation;
};

UCLASS(Abstract)
class AVaultPosedSpeaker : public AVaultSpeaker
{
	GENERATED_BODY()
public:
	void Tick(float DeltaSeconds) override;
	const FVaultPresentation& Presentation() const
	{
		return PoseSettings;
	}
	bool IsSpeaking() const
	{
		return bSpeaking;
	}
	// What Rebuild.ps1 -Part Voice made under this name. Both parts are empty where it is not installed.
	static FVaultSpeech Recorded(const TCHAR* Name);

protected:
	void Dress(const TCHAR* Folder, const FVaultPresentation& Settings);
	void Present(const FVaultPresentation& Settings);
	// Speak from here in every conversation, wherever a line has a recording.
	void SpeakFrom(USceneComponent& Mouth, FName Socket = NAME_None);
	// The last recording begun and how long ago, even once it has ended.
	UPROPERTY()
	FVaultSpeech Saying;
	double SaidFor = 0;
	// Return true to pose another rig. Head turns about the body and Eyes about the head, in degrees.
	virtual bool Express(const FQuat& Head, FVector2D Eyes, float Closed)
	{
		return false;
	}

private:
	void Talk(float DeltaSeconds, const UVaultDialogue* Dialogue);
	UPROPERTY()
	TObjectPtr<class UAudioComponent> Voice;
	int32 LinesHeard = 0;
	bool bSpeaking = false;
	FVaultPresentation PoseSettings;
	float Attention = 0;
	float ListeningTime = 0;
	FRotator Gaze = FRotator::ZeroRotator;
	FRotator Turn = FRotator::ZeroRotator;
	UPROPERTY()
	TObjectPtr<class UPoseableMeshComponent> BodyPose;
};
