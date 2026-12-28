#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultMenu.h"
#include "VaultSpeaker.h"
#include "VaultHouseStory.generated.h"

class AVaultCharacter;

// How far the story of the house has gone. It follows from the character's discoveries and pack.
struct FVaultHouseFacts
{
	bool bReady = false;
	bool bLead = false;
	bool bMetEira = false;
	bool bHasCandle = false;
	bool bOrmFell = false;
	bool bHeardOrm = false;
	bool bLit = false;
	bool bKept = false;
	bool bHasLetter = false;
	bool bGaveLetter = false;
	bool bComplete = false;

	static FVaultHouseFacts Of(const AVaultCharacter& Hero);
	bool IsAnswered() const
	{
		return bLit || bKept;
	}
	bool operator==(const FVaultHouseFacts&) const = default;
};

namespace VaultHouse
{
// The objectives of the adventure.
FString Road(const AVaultCharacter& Hero);
FString Pause(const AVaultCharacter& Hero);
// What the player has done, for the journal.
TArray<FString> Steps(const AVaultCharacter& Hero);
} // namespace VaultHouse

// Tells the story: who is there, what they say, the lit window and the ending.
UCLASS()
class AVaultHouseStory : public AActor, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultHouseStory();
	UPROPERTY()
	TObjectPtr<class AVaultOrm> Orm;
	// At her window, and beside her father once her candle has been lit in the study.
	UPROPERTY()
	TObjectPtr<class AVaultEira> Eira;
	UPROPERTY()
	TObjectPtr<AVaultEira> Reunited;
	UPROPERTY()
	TObjectPtr<class AVaultDoor> StudyDoor;
	// Everything that shines while she keeps her window lit, indoors and out.
	void AddGlow(USceneComponent& Part);
	// Her candle, burning in the study.
	void AddLastLight(USceneComponent& Part);
	bool IsWindowLit() const
	{
		return !Facts.bLit;
	}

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
	void Settle(AVaultCharacter& Hero);
	void Arrange(const AVaultCharacter& Hero);
	void RetellHouse();
	// The mine's story gives Halvar his words first. These follow them.
	void RetellHalvar();
	void AfterBlow(int32 Remaining, int32 Stagger);
	FVaultLine Tell(FName Recording, TArray<FVaultReply> Replies = {}, FName Discovery = NAME_None) const;
	AVaultCharacter* Hero() const;
	FVaultHouseFacts Facts;
	bool bTogether = false;
	UPROPERTY()
	TObjectPtr<AVaultSpeaker> Halvar;
	UPROPERTY()
	TObjectPtr<class AVaultMineStory> Mine;
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Glows;
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> LastLights;
	UPROPERTY()
	TMap<FName, FVaultSpeech> Recordings;
};
