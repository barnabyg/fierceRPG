#include "VaultFareCounter.h"
#include "VaultCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "VaultSmithy.h"

AVaultFareCounter::AVaultFareCounter()
{
	auto* Counter = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Trade counter"));
	SetRootComponent(Counter);
	Counter->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}

void AVaultFareCounter::SetUp(EVaultMerchant Seller)
{
	Merchant = Seller;
	auto* Counter = CastChecked<UStaticMeshComponent>(GetRootComponent());
	if (Merchant == EVaultMerchant::Bryn)
	{
		Counter->SetStaticMesh(
		    LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Village/Smithy/Materials.Materials")));
		// One guaranteed lesson ingot, then four of each material for ordinary trade.
		Catalogue = {TEXT("IronIngot"), TEXT("Leather")};
		Stock.Quantities = {{TEXT("IronIngot"), 5}, {TEXT("Leather"), 4}};
	}
	else
	{
		Counter->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/TradePan.TradePan")));
		Catalogue = {TEXT("Potion"), TEXT("RootDraught"), TEXT("Dagger")};
		for (const FName Item : Catalogue)
			Stock.Quantities.Add(Item, 1);
	}
	OpeningStock = Stock.Quantities;
}

void AVaultFareCounter::Restore(const FVaultStockSnapshot& Saved)
{
	// Goods added to the counter since the save start at their opening quantity.
	Stock = {OpeningStock, Saved.Purchased};
	Stock.Quantities.Append(Saved.Quantities);
}

void AVaultFareCounter::Restock()
{
	for (const auto& [Item, Opening] : OpeningStock)
	{
		int32& Quantity = Stock.Quantities.FindOrAdd(Item);
		Quantity = FMath::Max(Quantity, Opening);
	}
}

bool AVaultFareCounter::IsLesson() const
{
	return Merchant == EVaultMerchant::Bryn && !Visitor().HasDiscovered(VaultSmithy::Complete);
}

TConstArrayView<FName> AVaultFareCounter::Offers() const
{
	static const FName Lesson[] = {TEXT("IronIngot")};
	if (IsLesson())
		return Lesson;
	return Catalogue;
}

int32 AVaultFareCounter::Available(FName Id) const
{
	const int32 Count = Stock.Quantities.FindRef(Id);
	if (IsLesson())
		return Visitor().HasDiscovered(VaultSmithy::BoughtIngot) ? 0 : FMath::Min(Count, 1);
	return Count;
}

AVaultCharacter& AVaultFareCounter::Visitor() const
{
	return *CastChecked<AVaultCharacter>(Customer->GetOwner());
}
FVaultOffer AVaultFareCounter::Offer() const
{
	return {Merchant == EVaultMerchant::Bryn ? TEXT("Buy materials") : TEXT("Trade with Halvar"), true};
}
void AVaultFareCounter::Use(APawn& User)
{
	auto* Hero = Cast<AVaultCharacter>(&User);
	auto* Pack = User.FindComponentByClass<UVaultInventory>();
	if (Hero && Pack && Hero->OpenMenu(*this))
	{
		Customer = Pack;
		List = EList::Counter;
		if (Merchant == EVaultMerchant::Bryn)
			List = Hero->HasDiscovered(VaultSmithy::Lesson) ? EList::Buy : EList::Notice;
		Selected = 0;
	}
}
FVaultPage AVaultFareCounter::Page() const
{
	FVaultPage View;
	if (List == EList::Notice)
	{
		View.Kind = EVaultPage::Notice;
		View.Title = TEXT("Bryn's counter");
		View.Body = VaultSmithy::Instruction(Visitor());
		View.Help = {{TEXT("E / Esc"), TEXT("Leave")}};
		return View;
	}
	View.Title = TEXT("Halvar's provisions");
	View.Body = FString::Printf(TEXT("Purse   %d %s."), Customer->Balance(),
	                            Customer->Balance() == 1 ? TEXT("mark") : TEXT("marks"));
	const int32 Reserved = Customer->ReservedMarks();
	if (Reserved)
		View.Body += FString::Printf(TEXT(" %d marks reserved for the iron ingot."), Reserved);
	if (List == EList::Counter)
		View.Rows = {TEXT("Buy"), TEXT("Sell")};
	else if (List == EList::Buy)
	{
		View.Title = Merchant == EVaultMerchant::Bryn ? TEXT("Buy from Bryn") : TEXT("Buy from Halvar");
		for (const FName Id : Offers())
		{
			const auto& Item = *UVaultInventory::FindItem(Id);
			View.Rows.Add(FString::Printf(TEXT("%s   x%d"), *Item.Label, Available(Id)));
		}
		const FName Id = Offers()[Selected];
		const auto& Item = *UVaultInventory::FindItem(Id);
		const int32 Count = Available(Id);
		View.Body += FString::Printf(TEXT("\n%d marks each   /   %d in stock."), Item.BaseValue, Count);
		if (Count == 0)
			View.Body += IsLesson() ? TEXT("\nUse the anvil beside the forge.") : TEXT("\nSold out.");
		else if (const TCHAR* Reason = Customer->PurchaseRestriction(Item))
			View.Body += FString(TEXT("\n")) + Reason;
	}
	else
	{
		View.Title = TEXT("Sell to Halvar");
		const auto Stacks = Customer->Stacks();
		for (int32 I = 0; I < Stacks.Num(); ++I)
			View.Rows.Add(Customer->RowLabel(I));
		if (Stacks.IsValidIndex(Selected))
		{
			const FName Id = Stacks[Selected].Item;
			const int32 Count = Stock.Quantities.FindRef(Id);
			View.Body += FString::Printf(TEXT("\nHalvar has %d in stock."), Count);
			if (const TCHAR* Reason = Customer->SaleRestriction(Selected))
				View.Body += FString(TEXT(" ")) + Reason;
			else
			{
				const int32 OfferPrice = UVaultInventory::FindItem(Id)->SalePrice();
				View.Body += FString::Printf(TEXT(" Offers %d %s each."), OfferPrice,
				                             OfferPrice == 1 ? TEXT("mark") : TEXT("marks"));
			}
		}
		else
			View.Body += TEXT(" Your pack is empty.");
	}
	View.Selected = Selected;
	View.Help = {{TEXT("Up / Down"), TEXT("Choose")},
	             {TEXT("E"), List == EList::Counter ? TEXT("Open")
	                         : List == EList::Buy   ? TEXT("Buy one")
	                                                : TEXT("Sell one")},
	             {TEXT("Esc"),
	              List == EList::Counter || Merchant == EVaultMerchant::Bryn ? TEXT("Leave") : TEXT("Back")}};
	return View;
}
void AVaultFareCounter::Select(int32 Delta)
{
	const int32 Rows = List == EList::Buy    ? Offers().Num()
	                   : List == EList::Sell ? Customer->Stacks().Num()
	                                         : 2;
	Selected = FMath::Clamp(Selected + Delta, 0, FMath::Max(0, Rows - 1));
}
void AVaultFareCounter::Confirm()
{
	if (List == EList::Notice)
	{
		Cancel();
		return;
	}
	if (List == EList::Counter)
	{
		List = Selected == 0 ? EList::Buy : EList::Sell;
		Selected = 0;
		return;
	}
	if (List == EList::Buy)
	{
		const FName Id = Offers()[Selected];
		int32* Quantity = Stock.Quantities.Find(Id);
		if (!Quantity || Available(Id) <= 0 || Stock.Purchased == MAX_int32)
			return;
		const FName Instance(Merchant == EVaultMerchant::Bryn ? TEXT("Bryn.Purchase")
		                                                      : TEXT("Halvar.Purchase"),
		                     Stock.Purchased + 1);
		if (Customer->BuyUnit(Id, Instance))
		{
			--*Quantity;
			++Stock.Purchased;
			if (IsLesson())
				Visitor().Discover(VaultSmithy::BoughtIngot);
		}
	}
	else if (Customer->Stacks().IsValidIndex(Selected))
	{
		const FName Id = Customer->Stacks()[Selected].Item;
		if (Stock.Quantities.FindRef(Id) < MAX_int32 && Customer->SellUnit(Selected))
		{
			++Stock.Quantities.FindOrAdd(Id);
			Select(0);
		}
	}
}
void AVaultFareCounter::Cancel()
{
	if (List != EList::Counter && Merchant == EVaultMerchant::Halvar)
	{
		Selected = List == EList::Sell ? 1 : 0;
		List = EList::Counter;
		return;
	}
	if (Customer.IsValid())
		Visitor().CloseMenu();
	Customer.Reset();
}
