#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultMenu.h"
#include "VaultFareCounter.generated.h"

enum class EVaultMerchant
{
	Halvar,
	Bryn
};

struct FVaultStockSnapshot
{
	TMap<FName, int32> Quantities;
	int32 Purchased = 0;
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
	void Restore(const FVaultStockSnapshot& Saved)
	{
		Stock = Saved;
	}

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
	FVaultStockSnapshot Stock;
	class AVaultCharacter& Visitor() const;
	TWeakObjectPtr<class UVaultInventory> Customer;
	int32 Selected = 0;
};
