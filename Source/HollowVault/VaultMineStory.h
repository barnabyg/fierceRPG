#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultMenu.h"
#include "VaultSpeaker.h"
#include "VaultMetaHuman.h"
#include "VaultMineStory.generated.h"

class AVaultCharacter;

// How far the story of the mine has gone. It follows from the character's discoveries and pack.
struct FVaultMineFacts
{
	bool bLead = false;
	bool bTookOrder = false;
	bool bHakonFell = false;
	// They have talked to him since he fell. Nobody takes the order before that.
	bool bHeardHakon = false;
	bool bRead = false;
	bool bBurned = false;
	bool bHasSecond = false;
	bool bGaveSecond = false;
	// What the player told Bryn after burning the order.
	bool bSaidNobody = false;
	bool bComplete = false;

	static FVaultMineFacts Of(const AVaultCharacter& Hero);
	bool IsCarryingOrder() const
	{
		return bTookOrder && !bRead && !bBurned;
	}
	bool operator==(const FVaultMineFacts&) const = default;
};

namespace VaultMine
{
// The objectives of the adventure.
FString Road(const AVaultCharacter& Hero);
FString Pause(const AVaultCharacter& Hero);
// What the player has done, for the journal.
TArray<FString> Steps(const AVaultCharacter& Hero);
} // namespace VaultMine

// Runa's mother. VaultMineStory gives her all her lines.
UCLASS()
class AVaultAud : public AVaultMetaHuman
{
	GENERATED_BODY()
public:
	AVaultAud();
};

// Tells the story: who is there, what they say, the knocking and the ending.
UCLASS()
class AVaultMineStory : public AActor, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultMineStory();
	UPROPERTY()
	TObjectPtr<AVaultSpeaker> Aud;
	UPROPERTY()
	TObjectPtr<class AVaultHakon> Hakon;
	// Whether the nine can be heard from where the character is.
	bool IsKnocking() const;
	// Give everyone the words that fit the story now. Later stories add theirs from OnRetold.
	void Retell();
	FSimpleMulticastDelegate OnRetold;

	// The ending page.
	FVaultPage Page() const override;
	void Select(int32) override
	{
	}
	void Confirm() override
	{
		Cancel();
	}
	void Cancel() override;

private:
	void BeginPlay() override;
	void Tick(float DeltaSeconds) override;
	void RetellBelow();
	void RetellHome();
	// Say this instead of the usual greeting. The other lines stay.
	void Say(int32 Person, FVaultLine Line);
	// A line from VaultMineWords, read aloud where its recording is installed.
	FVaultLine Tell(FName Recording, TArray<FVaultReply> Replies = {}, FName Discovery = NAME_None) const;
	void Settle(AVaultCharacter& Hero);
	void Knock();
	void AfterBlow(int32 Remaining, int32 Stagger);
	AVaultCharacter* Hero() const;

	FVaultMineFacts Facts;
	double NextKnock = 0;
	int32 Beat = 0;
	// The living, and what they say in the finished game.
	UPROPERTY()
	TArray<TObjectPtr<AVaultSpeaker>> Living;
	TArray<FVaultConversation> Usual;
	UPROPERTY()
	TMap<FName, FVaultSpeech> Recordings;
	UPROPERTY()
	TObjectPtr<class USoundBase> Rap;
	UPROPERTY()
	TObjectPtr<USoundBase> Scrape;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
};
