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
	enum class EList
	{
		Notice,
		Counter,
		Buy,
		Sell
	};
	EList List = EList::Counter;
	EVaultMerchant Merchant = EVaultMerchant::Halvar;
	TArray<FName> Catalogue;
	TConstArrayView<FName> Offers() const;
	int32 Available(FName Id) const;
	bool IsLesson() const;
	TMap<FName, int32> OpeningStock;
	FVaultStockSnapshot Stock;
	class AVaultCharacter& Visitor() const;
	TWeakObjectPtr<class UVaultInventory> Customer;
	int32 Selected = 0;
};
