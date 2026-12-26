#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultHouseLamp.generated.h"

class AVaultCharacter;

UENUM()
enum class EVaultHouseLamp : uint8
{
	Stand,
	Hearth
};

// A lamp that the player can light. Shades can be hurt only in its light, and bones stay down in it. Nothing
// about a lamp is saved. Once everything that would put it out has been beaten, it burns for good.
UCLASS()
class AVaultHouseLamp : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	// How far from the lamp its light counts.
	static constexpr double Reach = 430;
	AVaultHouseLamp();
	static AVaultHouseLamp& Place(UWorld& World, FVector Foot, EVaultHouseLamp Kind, const FBox& Room,
	                              TArray<FName> Keepers);
	// Whether any lamp lights this point on the floor.
	static bool IsLitAt(const UWorld& World, const FVector& Point);
	// The nearest lamp that burns in a room, or null.
	static AVaultHouseLamp* Nearest(const UWorld& World, const FBox& Room, const FVector& Point);
	bool IsLit() const
	{
		return bLit;
	}
	bool Lights(const FVector& Point) const;
	const FBox& Room() const
	{
		return Space;
	}
	void SetLit(bool bNow);
	// After a save is loaded, once the foes are back.
	void Restore();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	// Why nobody may light it now. Empty when they may.
	TFunction<FString(const AVaultCharacter&)> Refusal;
	// It never stays lit by itself. The story decides.
	bool bKeeps = true;

private:
	void Tick(float DeltaSeconds) override;
	FBox Space = FBox(ForceInit);
	TArray<FName> Guards;
	bool bLit = false;
	float Glow = 0, Power = 0;
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> Body;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Flame;
	UPROPERTY()
	TObjectPtr<class UBoxComponent> Solid;
	UPROPERTY()
	TObjectPtr<class UPointLightComponent> Light;
	UPROPERTY()
	TObjectPtr<class USoundBase> Strike;
	UPROPERTY()
	TObjectPtr<USoundBase> Puff;
};
