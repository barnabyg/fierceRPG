#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VaultCharacterRecord.h"
#include "VaultMenu.h"
#include "VaultInventory.generated.h"

struct FVaultRecipe;

UENUM()
enum class EVaultGesture : uint8
{
	Cut,
	Thrust,
	// Both hands along a long shaft, or one with a shield.
	Lunge
};

USTRUCT()
struct FVaultItem
{
	GENERATED_BODY()
	UPROPERTY()
	FName Id;
	UPROPERTY()
	FString Label;
	UPROPERTY()
	int32 BaseValue = 0;
	UPROPERTY()
	bool bQuestItem = false;
	UPROPERTY()
	FString Description;
	UPROPERTY()
	FString Portrait;
	UPROPERTY()
	FString Mesh;
	UPROPERTY()
	FString HeldMesh;
	UPROPERTY()
	bool bOffHand = false;
	UPROPERTY()
	int32 QuickDamage = 20;
	UPROPERTY()
	int32 PowerDamage = 45;
	// Damage from each point of Strength. The total is rounded down. docs/combat.md shows the effect on every
	// foe.
	UPROPERTY()
	float QuickPerStrength = 3;
	UPROPERTY()
	float PowerPerStrength = 1;
	UPROPERTY()
	float QuickCost = 20;
	UPROPERTY()
	float PowerCost = 45;
	UPROPERTY()
	float BlockCost = 15;
	UPROPERTY()
	float ActionPitch = 1;
	UPROPERTY()
	float GestureScale = 1;
	UPROPERTY()
	float ActionReach = 215;
	UPROPERTY()
	EVaultGesture Gesture = EVaultGesture::Cut;
	UPROPERTY()
	float ChargeTime = .48f;
	UPROPERTY()
	float QuickImpact = .16f;
	UPROPERTY()
	float QuickRecovery = .28f;
	UPROPERTY()
	float PowerImpact = .25f;
	UPROPERTY()
	float PowerRecovery = .43f;
	UPROPERTY()
	int32 Stagger = 2;
	// A strike with this much stagger breaks a sentinel's raised shield. No weapon has enough to stop an
	// attack that a foe has begun to wind up, but a skill can add it.
	static constexpr int32 BreaksShield = 3, StopsAttack = 4;
	UPROPERTY()
	TArray<FString> Pages;
	UPROPERTY()
	int32 Protection = 0;
	UPROPERTY()
	int32 Healing = 0;
	UPROPERTY()
	int32 StaminaRestore = 0;
	// Eaten rather than drunk.
	UPROPERTY()
	bool bFood = false;
	UPROPERTY()
	bool bStackable = false;
	static constexpr int32 GuardRecoveryMs = 400;
	static constexpr double GuardRecoverySeconds = GuardRecoveryMs / 1000.;
	int32 GuardWindowMs() const
	{
		return bOffHand ? 450 : 300;
	}
	int32 SalePrice() const
	{
		return BaseValue / 2;
	}
	bool IsProvision() const
	{
		return Healing > 0 || StaminaRestore > 0;
	}
};

UCLASS(Config = Game)
class UVaultInventory : public UActorComponent, public IVaultMenu
{
	GENERATED_BODY()
public:
	UVaultInventory();
	void TickComponent(float Delta, ELevelTick TickType, FActorComponentTickFunction* Tick) override;
	void ToggleDraw();
	int32 Balance() const
	{
		return Marks;
	}
	// What strikes and what blocks once drawn, whether or not it is drawn now.
	const FVaultItem* EquippedWeapon() const
	{
		return ItemForInstance(Equipped);
	}
	const FVaultItem* EquippedGuard() const
	{
		const auto* Weapon = EquippedWeapon();
		return Weapon && !OffHand.IsNone() ? ItemForInstance(OffHand) : Weapon;
	}
	const FVaultItem* ReadyItem() const
	{
		return bDraw && Progress >= 1 ? EquippedWeapon() : nullptr;
	}
	float DrawAmount() const
	{
		return Progress;
	}
	UStaticMesh* HeldModel() const
	{
		return Model.Get();
	}
	int32 WornProtection() const
	{
		const auto* Armour = ItemForInstance(Body);
		return Armour ? Armour->Protection : 0;
	}
	const FVaultItem* ReadyGuard() const
	{
		return ReadyItem() ? EquippedGuard() : nullptr;
	}
	UStaticMesh* OffHandModel() const
	{
		return ShieldModel.Get();
	}
	static const FVaultItem* FindItem(FName Id);
	static TConstArrayView<FVaultItem> AllItems();
	FVaultPackSnapshot Snapshot() const
	{
		return {Owned, Equipped, OffHand, Body, bDraw, Selected, Marks};
	}
	void Restore(const FVaultPackSnapshot& Pack);
	bool Collect(const FVaultStack& Stack);
	bool Has(FName Item) const;
	int32 MaterialCount(FName Item) const;
	int32 ReservedMarks() const;
	bool Craft(const FVaultRecipe& Recipe, bool bFirstSword);
	const TCHAR* PurchaseRestriction(const FVaultItem& Item) const;
	bool BuyUnit(FName Item, FName Instance);
	// What the pack would say about something, whether or not the character owns it.
	FVaultStudy Study(const FVaultStack& Stack) const;
	bool IsInUse(FName Instance) const
	{
		return Instance == Body || IsInHand(Instance);
	}
	TConstArrayView<FVaultStack> Stacks() const
	{
		return Owned;
	}
	FString RowLabel(int32 Index) const;
	const TCHAR* SaleRestriction(int32 Index) const;
	bool SellUnit(int32 Index);
	bool Consume(FName Item);
	FVaultPage Page() const override;
	void Opened() override;
	void Select(int32 Delta) override;
	void Adjust(int32 Delta) override;
	void Pick(int32 Row) override;
	// Show one category, or everything.
	void OpenSection(int32 Section) override;
	void Confirm() override;
	void Cancel() override;

private:
#if WITH_DEV_AUTOMATION_TESTS
	friend class FPackArtTest;
	friend class FCombatGuide;
#endif
	UPROPERTY(Config)
	TArray<FVaultItem> Items;
	TArray<FVaultStack> Owned;
	const FVaultItem* ItemForInstance(FName Instance) const;
	bool IsInHand(FName Instance) const
	{
		return Equipped == Instance || OffHand == Instance;
	}
	void Equip(FName Instance);
	void EquipOffHand(FName Instance);
	FName Equipped, OffHand, Body;
	UPROPERTY()
	TObjectPtr<UStaticMesh> ShieldModel;
	UPROPERTY()
	TObjectPtr<UStaticMesh> Model;
	bool bDraw = false;
	float Progress = 0;
	int32 Selected = 0;
	int32 Marks = FVaultPackSnapshot::StartingMarks;
	int32 Leaf = INDEX_NONE;
	FString CategoryFilter;
	TArray<int32> VisibleStacks() const;
	// The categories in the pack, after an empty one that stands for everything.
	TArray<FString> Filters() const;
	void Describe(const FVaultStack& Stack, FVaultPage& View) const;
	void DescribeWeapon(const FVaultStack& Stack, FVaultPage& View) const;
	void DescribeGuard(const FVaultStack& Stack, FVaultPage& View) const;
	void ConsumeAt(int32 Index);
};
