#include "VaultInventory.h"
#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultNamesake.h"
#include "VaultSmithy.h"
#include "Engine/StaticMesh.h"

namespace
{
FString ItemCategory(const FVaultItem& Item)
{
	if (!Item.Pages.IsEmpty())
		return TEXT("Writings");
	if (Item.IsProvision())
		return TEXT("Provisions");
	if (Item.Protection > 0 || !Item.HeldMesh.IsEmpty())
		return TEXT("Equipment");
	return TEXT("Curios");
}
} // namespace

UVaultInventory::UVaultInventory()
{
	PrimaryComponentTick.bCanEverTick = true;
}
void UVaultInventory::TickComponent(float Delta, ELevelTick TickType, FActorComponentTickFunction* Tick)
{
	Super::TickComponent(Delta, TickType, Tick);
	Progress = FMath::Clamp(Progress + (bDraw ? Delta : -Delta) / .64f, 0.f, 1.f);
}
const FVaultItem* UVaultInventory::ItemForInstance(FName Instance) const
{
	const auto* Stack =
	    Owned.FindByPredicate([Instance](const FVaultStack& Entry) { return Entry.Instance == Instance; });
	return Stack ? FindItem(Stack->Item) : nullptr;
}
void UVaultInventory::Equip(FName Instance)
{
	if (Equipped == Instance)
		return;
	const auto* Item = ItemForInstance(Instance);
	Model = Item && !Item->bOffHand && !Item->HeldMesh.IsEmpty()
	            ? LoadObject<UStaticMesh>(nullptr, *Item->HeldMesh)
	            : nullptr;
	Equipped = Model ? Instance : NAME_None;
	bDraw = false;
	Progress = 0;
}
void UVaultInventory::EquipOffHand(FName Instance)
{
	const auto* Item = ItemForInstance(Instance);
	ShieldModel = Item && Item->bOffHand ? LoadObject<UStaticMesh>(nullptr, *Item->HeldMesh) : nullptr;
	OffHand = ShieldModel ? Instance : NAME_None;
}
void UVaultInventory::Restore(const FVaultPackSnapshot& Pack)
{
	// An item that has left the game since the save goes from the pack, and out of the hands and off the
	// body.
	Owned = Pack.Owned.FilterByPredicate([](const FVaultStack& Stack) { return FindItem(Stack.Item); });
	Marks = Pack.Marks;
	const FName Chosen =
	    Pack.Owned.IsValidIndex(Pack.Selected) ? Pack.Owned[Pack.Selected].Instance : NAME_None;
	Selected =
	    Owned.IndexOfByPredicate([Chosen](const FVaultStack& Stack) { return Stack.Instance == Chosen; });
	if (Selected == INDEX_NONE)
		Selected = FMath::Clamp(Pack.Selected, 0, FMath::Max(0, Owned.Num() - 1));
	CategoryFilter.Reset();
	Leaf = INDEX_NONE;
	// Equip ignores the instance already in hand, which may be one that has just gone.
	Equip(NAME_None);
	Equip(Pack.Equipped);
	EquipOffHand(Pack.OffHand);
	Body = ItemForInstance(Pack.Body) ? Pack.Body : NAME_None;
	bDraw = Pack.bDraw && Model != nullptr;
	Progress = bDraw ? 1.f : 0.f;
}
void UVaultInventory::ToggleDraw()
{
	if (Equipped.IsNone())
	{
		for (const auto& Stack : Owned)
		{
			const auto* Item = FindItem(Stack.Item);
			if (Item->bOffHand || Item->HeldMesh.IsEmpty())
				continue;
			Equip(Stack.Instance);
			if (Model)
				break;
		}
	}
	if (Model)
		bDraw = !bDraw;
}

const FVaultItem* UVaultInventory::FindItem(FName Id)
{
	return GetDefault<UVaultInventory>()->Items.FindByPredicate(
	    [Id](const FVaultItem& Item) { return Item.Id == Id; });
}
TConstArrayView<FVaultItem> UVaultInventory::AllItems()
{
	return GetDefault<UVaultInventory>()->Items;
}
bool UVaultInventory::Collect(const FVaultStack& Stack)
{
	const auto* Item = FindItem(Stack.Item);
	if (Stack.Instance.IsNone() || Stack.Quantity <= 0 || !Item ||
	    Owned.ContainsByPredicate([&](const FVaultStack& Entry) {
		    return Entry.Instance == Stack.Instance || Entry.AdditionalInstances.Contains(Stack.Instance);
	    }))
		return false;
	if (Item->bStackable)
	{
		if (auto* Existing =
		        Owned.FindByPredicate([&](const FVaultStack& Entry) { return Entry.Item == Stack.Item; }))
		{
			if (Stack.Quantity > MAX_int32 - Existing->Quantity)
				return false;
			Existing->AdditionalInstances.Add(Stack.Instance);
			Existing->Quantity += Stack.Quantity;
			return true;
		}
	}
	Owned.Add(Stack);
	return true;
}
int32 UVaultInventory::ReservedMarks() const
{
	return CastChecked<AVaultCharacter>(GetOwner())->HasDiscovered(VaultSmithy::BoughtIngot)
	           ? 0
	           : FindItem(TEXT("IronIngot"))->BaseValue;
}
const TCHAR* UVaultInventory::PurchaseRestriction(const FVaultItem& Item) const
{
	if (Item.BaseValue <= 0)
		return TEXT("This item is not for sale.");
	if (Marks < Item.BaseValue)
		return TEXT("Need more marks.");
	if (Item.Id != TEXT("IronIngot") && Marks - Item.BaseValue < ReservedMarks())
		return TEXT("That would spend your reserve.");
	return nullptr;
}
bool UVaultInventory::BuyUnit(FName Id, FName Instance)
{
	const auto* Item = FindItem(Id);
	if (!Item || PurchaseRestriction(*Item) || !Collect({Instance, Id, 1}))
		return false;
	Marks -= Item->BaseValue;
	return true;
}
const TCHAR* UVaultInventory::SaleRestriction(int32 Index) const
{
	if (!Owned.IsValidIndex(Index))
		return TEXT("Your pack is empty.");
	const auto& Stack = Owned[Index];
	const auto& Item = *FindItem(Stack.Item);
	if (Item.Id == TEXT("IronIngot") &&
	    !CastChecked<AVaultCharacter>(GetOwner())->HasDiscovered(VaultSmithy::Complete))
		return TEXT("Keep this ingot for your lesson at the anvil.");
	if (Stack.Instance == VaultSmithy::FirstSword &&
	    !CastChecked<AVaultCharacter>(GetOwner())->HasDiscovered(VaultSmithy::Passed))
		return TEXT("Keep your first sword until you pass the sun arch.");
	if (Item.bQuestItem)
		return TEXT("Quest item. Keep it for your journey.");
	if (Stack.Instance == Body)
		return TEXT("Worn. Remove your armour in the pack to sell it.");
	if (IsInHand(Stack.Instance))
		return TEXT("Equipped. Change equipment in your pack to sell this item.");
	if (Item.SalePrice() <= 0)
		return TEXT("Halvar makes no offer for this item.");
	if (Marks > MAX_int32 - Item.SalePrice())
		return TEXT("Your purse is full.");
	return nullptr;
}
bool UVaultInventory::SellUnit(int32 Index)
{
	if (SaleRestriction(Index))
		return false;
	Marks += FindItem(Owned[Index].Item)->SalePrice();
	ConsumeAt(Index);
	return true;
}
FString UVaultInventory::RowLabel(int32 Index) const
{
	const auto& Stack = Owned[Index];
	return FString::Printf(TEXT("%s   x%d%s"), *FindItem(Stack.Item)->Label, Stack.Quantity,
	                       Stack.Instance == Body     ? TEXT("   Worn")
	                       : IsInHand(Stack.Instance) ? TEXT("   Equipped")
	                                                  : TEXT(""));
}
bool UVaultInventory::Has(FName Item) const
{
	return Owned.ContainsByPredicate([Item](const FVaultStack& Stack) { return Stack.Item == Item; });
}
int32 UVaultInventory::MaterialCount(FName Item) const
{
	const auto* Stack =
	    Owned.FindByPredicate([Item](const FVaultStack& Entry) { return Entry.Item == Item; });
	return Stack ? Stack->Quantity : 0;
}
bool UVaultInventory::Craft(const FVaultRecipe& Recipe, bool bFirstSword)
{
	const auto* Output = FindItem(Recipe.Output);
	if (!Output || Output->bStackable || Recipe.Required <= 0 ||
	    MaterialCount(Recipe.Material) < Recipe.Required)
		return false;
	if (bFirstSword && (Output->HeldMesh.IsEmpty() || Output->bOffHand ||
	                    !LoadObject<UStaticMesh>(nullptr, *Output->HeldMesh)))
		return false;

	// Grant first. Collect can reject an instance, while the stack above covers the full cost.
	const FName Instance = bFirstSword ? VaultSmithy::FirstSword : FName(*FGuid::NewGuid().ToString());
	if (!Collect({Instance, Recipe.Output, 1}))
		return false;
	for (int32 Unit = 0; Unit < Recipe.Required; ++Unit)
		Consume(Recipe.Material);
	if (bFirstSword)
		Equip(Instance);
	return true;
}
bool UVaultInventory::Consume(FName Item)
{
	const int32 Index =
	    Owned.IndexOfByPredicate([Item](const FVaultStack& Stack) { return Stack.Item == Item; });
	if (Index == INDEX_NONE)
		return false;
	ConsumeAt(Index);
	return true;
}
void UVaultInventory::ConsumeAt(int32 Index)
{
	if (--Owned[Index].Quantity == 0)
	{
		if (Index == Selected)
			Leaf = INDEX_NONE;
		const FName Removed = Owned[Index].Instance;
		Owned.RemoveAt(Index);
		if (Removed == Body)
			Body = NAME_None;
		if (Removed == Equipped)
			Equip(NAME_None);
		if (Removed == OffHand)
			EquipOffHand(NAME_None);
		if (Selected > Index || Selected == Owned.Num())
			Selected = FMath::Max(0, Selected - 1);
		if (!CategoryFilter.IsEmpty())
		{
			const auto Visible = VisibleStacks();
			if (Visible.IsEmpty())
				CategoryFilter.Reset();
			else if (!Visible.Contains(Selected))
				Selected = Visible[0];
		}
	}
}
TArray<int32> UVaultInventory::VisibleStacks() const
{
	TArray<int32> Visible;
	for (int32 I = 0; I < Owned.Num(); ++I)
		if (CategoryFilter.IsEmpty() || CategoryFilter == ItemCategory(*FindItem(Owned[I].Item)))
			Visible.Add(I);
	return Visible;
}
TArray<FString> UVaultInventory::Filters() const
{
	TArray<FString> Found = {FString()};
	for (const auto& Stack : Owned)
		Found.AddUnique(ItemCategory(*FindItem(Stack.Item)));
	return Found;
}
void UVaultInventory::OpenSection(int32 Section)
{
	const auto Found = Filters();
	if (Leaf != INDEX_NONE || Owned.IsEmpty() || !Found.IsValidIndex(Section))
		return;
	CategoryFilter = Found[Section];
	const auto Visible = VisibleStacks();
	if (!Visible.Contains(Selected))
		Selected = Visible[0];
}
void UVaultInventory::Opened()
{
	Leaf = INDEX_NONE;
	CategoryFilter.Reset();
}
FVaultPage UVaultInventory::Page() const
{
	FVaultPage View;
	View.Title = TEXT("Inventory");
	View.Kind = EVaultPage::Pack;
	View.Help = {{TEXT("Tab / Esc"), TEXT("Close")}};
	auto& Details = View.Pack.Emplace();
	auto Shows = [](const FVaultItem* Item, FString& Label, FString& Portrait) {
		Label = Item ? Item->Label : TEXT("Empty");
		Portrait = Item ? Item->Portrait : FString();
	};
	Shows(EquippedWeapon(), Details.MainHand, Details.MainHandPortrait);
	Shows(ItemForInstance(OffHand), Details.OffHand, Details.OffHandPortrait);
	Shows(ItemForInstance(Body), Details.Body, Details.BodyPortrait);
	Details.TotalStacks = Owned.Num();
	const auto* Hero = CastChecked<AVaultCharacter>(GetOwner());
	Details.Progress = Hero->Experience().Description();
	Details.Purse = FString::Printf(TEXT("%d %s"), Marks, Marks == 1 ? TEXT("mark") : TEXT("marks"));
	if (const FString Points = Hero->PointsWaiting(); !Points.IsEmpty())
		Details.Waiting = FString::Printf(TEXT("To spend: %s. Press C."), *Points);
	const auto Found = Filters();
	for (const FString& Filter : Found)
		View.Sections.Add(Filter.IsEmpty() ? TEXT("All items") : Filter);
	View.Section = Found.IndexOfByKey(CategoryFilter);
	if (Owned.IsEmpty())
	{
		View.Body = TEXT("Your pack is empty.");
		if (!Hero->HasCompleted(VaultNamesake::Id))
			Details.Advice = TEXT("Visit the smith by the well.");
		return View;
	}
	const auto& Item = *FindItem(Owned[Selected].Item);
	if (Item.Pages.IsValidIndex(Leaf))
	{
		View.Pack.Reset();
		View.Sections.Reset();
		View.Title = Item.Label;
		View.Body = Item.Pages[Leaf];
		View.Folio = FString::Printf(TEXT("%d   /   %d"), Leaf + 1, Item.Pages.Num());
		View.Kind = EVaultPage::Reading;
		View.Help = {{TEXT("Esc / Tab"), TEXT("Back to pack")}};
		if (Item.Pages.Num() > 1)
			View.Help.Insert(FVaultBinding{TEXT("Left / Right"), TEXT("Turn page")}, 0);
		return View;
	}
	const auto Visible = VisibleStacks();
	View.Selected = Visible.IndexOfByKey(Selected);
	for (int32 Index : Visible)
	{
		const auto& Stack = Owned[Index];
		const auto& Shown = *FindItem(Stack.Item);
		View.Rows.Add(RowLabel(Index));
		Details.Tiles.Add({Shown.Label, Shown.Portrait, Stack.Quantity, IsInUse(Stack.Instance), FString()});
	}
	Describe(Owned[Selected], View);
	View.Help = {{TEXT("WASD"), TEXT("Look through")}, {TEXT("Z / X"), TEXT("Category")}};
	if (!Details.Action.IsEmpty())
		View.Help.Add({TEXT("E / Enter"), Details.Action});
	View.Help.Add({TEXT("Tab / Esc"), TEXT("Close")});
	return View;
}

namespace
{
// Compares a number with that of the gear in use, if there is any.
void Compare(TArray<FVaultMeasure>& Measures, const TCHAR* Label, float Value, TOptional<float> Now,
             const TCHAR* Unit = TEXT(""), bool bLessIsBetter = false, int32 Decimals = 0)
{
	auto Text = [Unit, Decimals](float Amount) {
		return FString::Printf(TEXT("%.*f%s"), Decimals, Amount, Unit);
	};
	auto& Measure = Measures.Add_GetRef({Label, Text(Value)});
	const float Change = Now ? Value - *Now : 0;
	if (FMath::Abs(Change) < .005f)
		return;
	Measure.Change = (Change > 0 ? TEXT("+") : TEXT("-")) + Text(FMath::Abs(Change));
	Measure.bBetter = (Change > 0) != bLessIsBetter;
}
} // namespace

void UVaultInventory::Describe(const FVaultStack& Stack, FVaultPage& View) const
{
	const auto& Item = *FindItem(Stack.Item);
	const auto* Hero = CastChecked<AVaultCharacter>(GetOwner());
	auto& Details = *View.Pack;
	Details.Item = Item.Label;
	Details.Appraisal = FString::Printf(TEXT("%d marks each"), Item.BaseValue);
	Details.Category = ItemCategory(Item);
	if (Item.bQuestItem)
		Details.Category += TEXT("   /   Quest item");
	Details.Portrait = Item.Portrait;
	View.Body = Item.Description;
	if (Item.Id == TEXT("Namesake") && Hero->HasDiscovered(VaultBelfry::Rite))
		View.Body = TEXT("Twelve new names run around the silver rim, below the names of the others the "
		                 "valley has lost. Runa's brother Ivar is the last of them.");
	if (!Item.Pages.IsEmpty())
	{
		Details.Measures.Add({TEXT("Pages"), FString::FromInt(Item.Pages.Num())});
		Details.Action = TEXT("Read");
	}
	else if (Item.IsProvision())
	{
		const TCHAR* Restores = Item.bFood ? TEXT("Each one restores") : TEXT("Each dose restores");
		TArray<FString> Full;
		bool bHelps = false;
		auto Restore = [&](int32 Amount, const TCHAR* Resource, bool bFull) {
			if (Amount <= 0)
				return;
			Details.Measures.Add({Restores, FString::Printf(TEXT("%d %s"), Amount, Resource)});
			Full.Add(Resource);
			bHelps |= !bFull;
		};
		Restore(Item.Healing, TEXT("health"), Hero->Health() >= Hero->Attributes().MaxHealth());
		Restore(Item.StaminaRestore, TEXT("stamina"), Hero->Stamina() >= Hero->Attributes().MaxStamina());
		if (bHelps)
			Details.Action = Item.bFood ? TEXT("Eat") : TEXT("Drink");
		else
			View.Body += FString::Printf(TEXT(" Your %s %s full."), *FString::Join(Full, TEXT(" and ")),
			                             Full.Num() > 1 ? TEXT("are") : TEXT("is"));
	}
	else if (Item.Protection > 0)
	{
		const bool bWorn = Stack.Instance == Body;
		const auto* Armour = ItemForInstance(Body);
		Compare(Details.Measures, TEXT("Off each hit"), Item.Protection, WornProtection(), TEXT(" damage"));
		if (Armour && Armour->Id != Item.Id)
			Details.Against = Armour->Label;
		View.Body += TEXT(" Every hit that you do not block still does at least 1 damage.");
		Details.Action = bWorn ? TEXT("Remove") : TEXT("Wear");
	}
	else if (Item.bOffHand)
		DescribeGuard(Stack, View);
	else if (!Item.HeldMesh.IsEmpty())
		DescribeWeapon(Stack, View);
}
FVaultStudy UVaultInventory::Study(const FVaultStack& Stack) const
{
	FVaultPage View;
	View.Pack.Emplace();
	Describe(Stack, View);
	return *View.Pack;
}
void UVaultInventory::DescribeGuard(const FVaultStack& Stack, FVaultPage& View) const
{
	const auto& Item = *FindItem(Stack.Item);
	auto& Details = *View.Pack;
	const FVaultBuild Build = CastChecked<AVaultCharacter>(GetOwner())->Build();
	const bool bHeld = Stack.Instance == OffHand;
	const auto* Guard = bHeld ? nullptr : EquippedGuard();
	auto Now = [Guard](float Value) { return Guard ? TOptional<float>(Value) : TOptional<float>(); };
	Compare(Details.Measures, TEXT("Guard time"), Build.GuardMs(Item), Now(Guard ? Build.GuardMs(*Guard) : 0),
	        TEXT(" ms"));
	Compare(Details.Measures, TEXT("Each block costs"), Item.BlockCost, Now(Guard ? Guard->BlockCost : 0),
	        TEXT(" stamina"), true);
	Details.Measures.Add(
	    {TEXT("Before the next"), FString::Printf(TEXT("%d ms"), FVaultItem::GuardRecoveryMs)});
	if (Guard && Guard->Id != Item.Id)
		Details.Against = Guard->Label;
	View.Body += TEXT(" With a weapon drawn, right click just before a blow lands.");
	Details.Action = bHeld ? TEXT("Unequip") : TEXT("Equip");
}
void UVaultInventory::DescribeWeapon(const FVaultStack& Stack, FVaultPage& View) const
{
	const auto& Item = *FindItem(Stack.Item);
	auto& Details = *View.Pack;
	const auto* Hero = CastChecked<AVaultCharacter>(GetOwner());
	const auto Attributes = Hero->Attributes();
	const FVaultBuild Build = Hero->Build();
	const auto* Held = EquippedWeapon();
	const auto* Other = Held && Held->Id != Item.Id ? Held : nullptr;
	auto Add = [&](const TCHAR* Label, TFunctionRef<float(const FVaultItem&)> Value,
	               const TCHAR* Unit = TEXT(""), bool bLessIsBetter = false, int32 Decimals = 0) {
		Compare(Details.Measures, Label, Value(Item),
		        Other ? TOptional<float>(Value(*Other)) : TOptional<float>(), Unit, bLessIsBetter, Decimals);
	};
	Add(TEXT("Quick damage"), [&](const FVaultItem& It) { return Attributes.QuickDamage(It); });
	Add(TEXT("Power damage"), [&](const FVaultItem& It) { return Attributes.PowerDamage(It); });
	Add(TEXT("Reach"), [](const FVaultItem& It) { return It.ActionReach / 100; }, TEXT(" m"), false, 2);
	Add(
	    TEXT("Quick strike costs"), [](const FVaultItem& It) { return It.QuickCost; }, TEXT(" stamina"),
	    true);
	Add(TEXT("Stagger"), [](const FVaultItem& It) { return It.Stagger; });
	Add(TEXT("Guard time"), [&](const FVaultItem& It) { return Build.GuardMs(It); }, TEXT(" ms"));
	Add(TEXT("Each block costs"), [](const FVaultItem& It) { return It.BlockCost; }, TEXT(" stamina"), true);
	if (Other)
		Details.Against = Other->Label;
	if (Equipped != Stack.Instance)
	{
		Details.Action = TEXT("Equip");
		return;
	}
	View.Body += bDraw ? (Progress == 1 ? TEXT(" Drawn.") : TEXT(" Drawing."))
	                   : (Progress == 0 ? TEXT(" Stowed.") : TEXT(" Stowing."));
	View.Body +=
	    bDraw ? TEXT(" Press R outside the pack to stow it.") : TEXT(" Press R outside the pack to draw it.");
}
void UVaultInventory::Select(int32 Delta)
{
	if (Leaf != INDEX_NONE)
	{
		Adjust(Delta);
		return;
	}
	if (Owned.IsEmpty())
		return;
	// Keep to the same column, or end on the last item where the last row is short.
	constexpr int32 Columns = FVaultPackDetails::Columns;
	const auto Visible = VisibleStacks();
	const int32 At = Visible.IndexOfByKey(Selected), Last = Visible.Num() - 1;
	const int32 Row = FMath::Clamp(At / Columns + Delta, 0, Last / Columns);
	Pick(FMath::Min(Row * Columns + At % Columns, Last));
}
void UVaultInventory::Adjust(int32 Delta)
{
	if (Leaf != INDEX_NONE)
		Leaf = FMath::Clamp(Leaf + Delta, 0, FindItem(Owned[Selected].Item)->Pages.Num() - 1);
	else if (!Owned.IsEmpty())
	{
		const auto Visible = VisibleStacks();
		Pick(FMath::Clamp(Visible.IndexOfByKey(Selected) + Delta, 0, Visible.Num() - 1));
	}
}
void UVaultInventory::Pick(int32 Row)
{
	const auto Visible = VisibleStacks();
	if (Leaf == INDEX_NONE && Visible.IsValidIndex(Row))
		Selected = Visible[Row];
}
void UVaultInventory::Confirm()
{
	if (!Owned.IsValidIndex(Selected) || Leaf != INDEX_NONE)
		return;
	const auto& Item = *FindItem(Owned[Selected].Item);
	if (!Item.Pages.IsEmpty())
	{
		Leaf = 0;
		return;
	}
	if (Item.IsProvision())
	{
		auto* Hero = CastChecked<AVaultCharacter>(GetOwner());
		// Food can restore both, and is worth eating if either is short.
		const bool bHealed = Hero->Heal(Item.Healing);
		const bool bRested = Hero->RestoreStamina(Item.StaminaRestore);
		if (bHealed || bRested)
			ConsumeAt(Selected);
	}
	else if (Item.Protection > 0)
		Body = Body == Owned[Selected].Instance ? NAME_None : Owned[Selected].Instance;
	else if (Item.bOffHand)
		EquipOffHand(OffHand == Owned[Selected].Instance ? NAME_None : Owned[Selected].Instance);
	else if (!Item.HeldMesh.IsEmpty())
		Equip(Owned[Selected].Instance);
}
void UVaultInventory::Cancel()
{
	if (Leaf != INDEX_NONE)
	{
		Leaf = INDEX_NONE;
		return;
	}
	CategoryFilter.Reset();
	CastChecked<AVaultCharacter>(GetOwner())->CloseMenu();
}
