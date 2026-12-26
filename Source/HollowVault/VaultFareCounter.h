#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultMenu.h"
#include "VaultSnapshot.h"
#include "VaultFareCounter.generated.h"

enum class EVaultMerchant
{
	Halvar,
	Bryn
};

UCLASS()
class AVaultFareCounter : public AActor, public IVaultInteraction, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultFareCounter();
	void SetUp(EVaultMerchant Seller);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	// Turn between buying and selling.
	void Adjust(int32 Delta) override;
	void OpenSection(int32 Section) override;
	void Confirm() override;
	void Cancel() override;

	const FVaultStockSnapshot& Snapshot() const
	{
		return Stock;
	}
	void Restore(const FVaultStockSnapshot& Saved);
	// Bring each of the merchant's own goods back up to its opening quantity. What the player sold stays, and
	// the count of purchases goes on.
	void Restock();

private:
	// The two sides of a trade, in the order of the page's sections.
	enum ESide
	{
		Buying,
		Selling,
		Sides
	};
	int32 Side = Buying;
	// The chosen row on each side.
	int32 Selected[Sides] = {};
	// Bryn sells nothing before her lesson.
	bool bNotice = false;
	bool Buys() const
	{
		return Merchant == EVaultMerchant::Halvar;
	}
	void ShowGoods(FVaultPage& View) const;
	void ShowPack(FVaultPage& View) const;
	EVaultMerchant Merchant = EVaultMerchant::Halvar;
	TArray<FName> Catalogue;
	TConstArrayView<FName> Offers() const;
	int32 Available(FName Id) const;
	bool IsLesson() const;
	TMap<FName, int32> OpeningStock;
	FVaultStockSnapshot Stock;
	class AVaultCharacter& Visitor() const;
	TWeakObjectPtr<class UVaultInventory> Customer;
};
