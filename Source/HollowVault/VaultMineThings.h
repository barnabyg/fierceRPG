#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultMenu.h"
#include "VaultSnapshot.h"
#include "VaultMineThings.generated.h"

class AVaultCharacter;

// What an object in the mine offers and does. Nothing about it is saved. It asks the character
// what has happened.
struct FVaultMineUse
{
	FString Prompt;
	// Shown after use, if there are any words.
	FString Title, Words;
	TFunction<void(AVaultCharacter&)> Act;
	// Why it cannot be used now. Empty when it can.
	TFunction<FString(const AVaultCharacter&)> Refusal;
	// Whether it is there at all.
	TFunction<bool(const AVaultCharacter&)> Present;
};

UCLASS()
class AVaultMineThing : public AActor, public IVaultInteraction, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultMineThing();
	static AVaultMineThing& Place(UWorld& World, FVector Position, FVaultMineUse Use);
	// Parts are placed about the thing's position.
	UStaticMeshComponent& Part(UStaticMesh* Shape, FVector Offset, FVector Scale,
	                           UMaterialInterface* Material = nullptr, FRotator Rotation = {});
	void Box(FVector Offset, FVector Size, UMaterialInterface* Material);
	// Stops people and can be aimed at, beneath art that does neither.
	void Guard(FVector Offset, FVector Size);
	// Something to aim at over existing art. It draws nothing and stops nobody.
	void Target(FVector Offset, FVector Size);

	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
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
	void Tick(float DeltaSeconds) override;
	AVaultCharacter* Hero() const;
	FVaultMineUse Purpose;
};

// Hangs jammed over the Fall until its lever frees it. Then it runs between the Fall and the Winding Hall,
// and comes when it is called from either end.
UCLASS()
class AVaultMineCage : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	// How far the deck stands above the Fall when it is jammed and at the Winding Hall.
	static constexpr float Jammed = 240, Top = 840;
	static constexpr double Half = 120, Tall = 240;
	AVaultMineCage();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	void Release();
	void Call(bool bUp);
	bool IsReleased() const
	{
		return State.bReleased;
	}
	// Standing still at one end.
	bool IsAt(bool bUp) const
	{
		return State.bReleased && State.Height == (bUp ? Top : 0.f);
	}
	FVaultLiftState Snapshot() const
	{
		return State;
	}
	void Restore(const FVaultLiftState& Saved);

private:
	void BeginPlay() override;
	void Tick(float DeltaSeconds) override;
	void SettleParts();
	bool IsAboard(const APawn* User) const;
	bool WouldCrush(float NextHeight) const;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Rope;
	UPROPERTY()
	TObjectPtr<class USoundBase> Winding;
	FVector Foot = FVector::ZeroVector;
	FVaultLiftState State{Jammed, false, false};
};
