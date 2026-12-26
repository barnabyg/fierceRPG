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
		// Eight goods fill the list without scrolling.
		Catalogue = {TEXT("Potion"),  TEXT("StrongTonic"), TEXT("RootDraught"), TEXT("HeatherAle"),
		             TEXT("Oatcake"), TEXT("SmokedTrout"), TEXT("Dagger"),      TEXT("MailShirt")};
		for (const FName Item : Catalogue)
			Stock.Quantities.Add(Item, 1);
		Stock.Quantities[TEXT("Oatcake")] = 3;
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
		bNotice = Merchant == EVaultMerchant::Bryn && !Hero->HasDiscovered(VaultSmithy::Lesson);
		Side = Buying;
		Selected[Buying] = Selected[Selling] = 0;
	}
}
namespace
{
FString MarksText(int32 Count)
{
	return FString::Printf(TEXT("%d %s"), Count, Count == 1 ? TEXT("mark") : TEXT("marks"));
}
} // namespace

FVaultPage AVaultFareCounter::Page() const
{
	FVaultPage View;
	View.Title = Merchant == EVaultMerchant::Bryn ? TEXT("Bryn's counter") : TEXT("Halvar's provisions");
	if (bNotice)
	{
		View.Kind = EVaultPage::Notice;
		View.Body = VaultSmithy::Instruction(Visitor());
		View.Help = {{TEXT("E / Esc"), TEXT("Leave")}};
		return View;
	}
	View.Kind = EVaultPage::Trade;
	View.Sections = {TEXT("For sale")};
	if (Buys())
		View.Sections.Add(TEXT("Your pack"));
	View.Section = Side;
	View.Selected = Selected[Side];
	auto& Trade = View.Trade.Emplace();
	Trade.Purse = MarksText(Customer->Balance());
	if (const int32 Reserved = Customer->ReservedMarks())
		Trade.Reserve = MarksText(Reserved) + TEXT(" reserved for the iron ingot.");
	for (const FName Id : Offers())
	{
		const auto& Item = *UVaultInventory::FindItem(Id);
		Trade.Theirs.Add({Item.Label, Item.Portrait, Available(Id), false, MarksText(Item.BaseValue)});
	}
	const auto Stacks = Customer->Stacks();
	for (int32 Index = 0; Buys() && Index < Stacks.Num(); ++Index)
	{
		const auto& Item = *UVaultInventory::FindItem(Stacks[Index].Item);
		Trade.Yours.Add({Item.Label, Item.Portrait, Stacks[Index].Quantity,
		                 Customer->IsInUse(Stacks[Index].Instance),
		                 Customer->SaleRestriction(Index) ? FString() : MarksText(Item.SalePrice())});
	}
	if (Side == Buying)
		ShowGoods(View);
	else
		ShowPack(View);
	View.Help = {{TEXT("Up / Down"), TEXT("Choose")}};
	if (Buys())
		View.Help.Add({TEXT("Left / Right"), TEXT("Buy or sell")});
	if (Trade.Refusal.IsEmpty())
		View.Help.Add({TEXT("E / Enter"), Trade.Action});
	View.Help.Add({TEXT("Esc"), TEXT("Leave")});
	return View;
}
void AVaultFareCounter::ShowGoods(FVaultPage& View) const
{
	for (const FName Id : Offers())
		View.Rows.Add(
		    FString::Printf(TEXT("%s   x%d"), *UVaultInventory::FindItem(Id)->Label, Available(Id)));
	const FName Id = Offers()[Selected[Buying]];
	const auto& Item = *UVaultInventory::FindItem(Id);
	const int32 Count = Available(Id);
	auto& Trade = *View.Trade;
	static_cast<FVaultStudy&>(Trade) = Customer->Study({TEXT("Counter"), Id, 1});
	View.Body = Item.Description;
	Trade.Action = TEXT("Buy one");
	Trade.Price = MarksText(Item.BaseValue) + TEXT(" each");
	Trade.Stock = FString::Printf(TEXT("%d in stock"), Count);
	if (Count == 0)
		Trade.Refusal = IsLesson() ? TEXT("Use the anvil beside the forge.") : TEXT("Sold out.");
	else if (const TCHAR* Reason = Customer->PurchaseRestriction(Item))
		Trade.Refusal = Reason;
	else
		Trade.After = MarksText(Customer->Balance() - Item.BaseValue);
}
void AVaultFareCounter::ShowPack(FVaultPage& View) const
{
	auto& Trade = *View.Trade;
	const auto Stacks = Customer->Stacks();
	for (int32 Index = 0; Index < Stacks.Num(); ++Index)
		View.Rows.Add(Customer->RowLabel(Index));
	Trade.Action = TEXT("Sell one");
	if (const TCHAR* Reason = Customer->SaleRestriction(Selected[Selling]))
		Trade.Refusal = Reason;
	if (Stacks.IsEmpty())
		return;
	const auto& Stack = Stacks[Selected[Selling]];
	const auto& Item = *UVaultInventory::FindItem(Stack.Item);
	static_cast<FVaultStudy&>(Trade) = Customer->Study(Stack);
	View.Body = Item.Description;
	Trade.Stock = FString::Printf(TEXT("Halvar has %d in stock"), Stock.Quantities.FindRef(Stack.Item));
	if (Trade.Refusal.IsEmpty())
	{
		Trade.Price = FString::Printf(TEXT("Offers %s each"), *MarksText(Item.SalePrice()));
		Trade.After = MarksText(Customer->Balance() + Item.SalePrice());
	}
}
void AVaultFareCounter::Select(int32 Delta)
{
	const int32 Rows = Side == Buying ? Offers().Num() : Customer->Stacks().Num();
	Selected[Side] = FMath::Clamp(Selected[Side] + Delta, 0, FMath::Max(0, Rows - 1));
}
void AVaultFareCounter::Adjust(int32 Delta)
{
	OpenSection(Side + Delta);
}
void AVaultFareCounter::OpenSection(int32 Section)
{
	if (!bNotice && Buys() && Section >= 0 && Section < Sides)
		Side = Section;
}
void AVaultFareCounter::Confirm()
{
	if (bNotice)
	{
		Cancel();
		return;
	}
	const int32 Row = Selected[Side];
	if (Side == Buying)
	{
		const FName Id = Offers()[Row];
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
	else if (Customer->Stacks().IsValidIndex(Row))
	{
		const FName Id = Customer->Stacks()[Row].Item;
		if (Stock.Quantities.FindRef(Id) < MAX_int32 && Customer->SellUnit(Row))
		{
			++Stock.Quantities.FindOrAdd(Id);
			Select(0);
		}
	}
}
void AVaultFareCounter::Cancel()
{
	if (Customer.IsValid())
		Visitor().CloseMenu();
	Customer.Reset();
}
