#pragma once
#include "VaultMetaHuman.h"
#include "VaultSmithy.generated.h"

class AVaultCharacter;

enum class EVaultStation : uint8
{
	None,
	Anvil,
	LeatherBench
};

struct FVaultRecipe
{
	EVaultStation Station;
	FName Material;
	int32 Required;
	FName Output;
};

namespace VaultSmithy
{
inline const FName Lesson(TEXT("Smithy.Lesson"));
inline const FName BoughtIngot(TEXT("Smithy.BoughtIngot"));
inline const FName Complete(TEXT("Smithy.Complete"));
inline const FName Passed(TEXT("Smithy.Passed"));
inline const FName FirstSword(TEXT("Smithy.FirstSword"));
const TCHAR* Instruction(const AVaultCharacter& Hero);
TConstArrayView<FVaultRecipe> Recipes();
} // namespace VaultSmithy

UCLASS()
class AVaultBryn : public AVaultMetaHuman
{
	GENERATED_BODY()
public:
	AVaultBryn();
};

UCLASS()
class AVaultWorkstation : public AActor, public IVaultInteraction, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultWorkstation();
	void SetUp(EVaultStation Kind, const TCHAR* Model, const TCHAR* Name, const TCHAR* Action);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	FVaultPage Page() const override;
	void Select(int32 Delta) override
	{
		Selected = FMath::Clamp(Selected + Delta, 0, 1);
	}
	void Confirm() override;
	void Cancel() override;

private:
	const FVaultRecipe* AvailableRecipe() const;
	int32 Selected = 0;
	EVaultStation Station = EVaultStation::None;
	FString Title, Prompt, Message;
	TWeakObjectPtr<AVaultCharacter> Visitor;
};
