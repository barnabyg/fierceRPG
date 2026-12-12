#pragma once
#include "VaultSpeaker.h"
#include "VaultSmithy.generated.h"

class AVaultCharacter;

namespace VaultSmithy
{
inline const FName Lesson(TEXT("Smithy.Lesson"));
inline const FName BoughtIngot(TEXT("Smithy.BoughtIngot"));
inline const FName Complete(TEXT("Smithy.Complete"));
const TCHAR* Instruction(const AVaultCharacter& Hero);
} // namespace VaultSmithy

UCLASS()
class AVaultBryn : public AVaultPosedSpeaker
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
	void SetUp(const TCHAR* Model, const TCHAR* Name, const TCHAR* Action);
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
	FString Title, Prompt;
	TWeakObjectPtr<AVaultCharacter> Visitor;
};
