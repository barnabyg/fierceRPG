#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultMenu.h"
#include "VaultSpeaker.h"
#include "VaultRoughStory.generated.h"

class AVaultCharacter;

// How far the story of the rough mine has gone. It follows from the character's discoveries and pack.
struct FVaultRoughFacts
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

	static FVaultRoughFacts Of(const AVaultCharacter& Hero);
	bool IsCarryingOrder() const
	{
		return bTookOrder && !bRead && !bBurned;
	}
	bool operator==(const FVaultRoughFacts&) const = default;
};

namespace VaultRoughMine
{
// The objectives of the rough adventure.
FString Road(const AVaultCharacter& Hero);
FString Pause(const AVaultCharacter& Hero);
} // namespace VaultRoughMine

// Tells the rough story: who is there, what they say, the knocking and the ending.
UCLASS()
class AVaultRoughStory : public AActor, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultRoughStory();
	UPROPERTY()
	TObjectPtr<AVaultSpeaker> Aud;
	UPROPERTY()
	TObjectPtr<AVaultSpeaker> KneelingHakon;
	// He fights until he falls. Then the speaker takes his place.
	UPROPERTY()
	TObjectPtr<AActor> FightingHakon;
	// Whether the nine can be heard from where the character is.
	bool IsKnocking() const;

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
	void Retell();
	void RetellBelow();
	void RetellHome();
	// Say this instead of the usual greeting. The other lines stay.
	void Say(int32 Person, FVaultLine Line);
	void Settle(AVaultCharacter& Hero);
	void Knock();
	AVaultCharacter* Hero() const;

	FVaultRoughFacts Facts;
	double NextKnock = 0;
	int32 Beat = 0;
	// The living, and what they say in the finished game.
	UPROPERTY()
	TArray<TObjectPtr<AVaultSpeaker>> Living;
	TArray<FVaultConversation> Usual;
	UPROPERTY()
	TObjectPtr<class USoundBase> Rap;
	UPROPERTY()
	TObjectPtr<USoundBase> Scrape;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
};
