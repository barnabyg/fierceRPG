#pragma once
#include "CoreMinimal.h"
#include "VaultSkills.generated.h"

// An ability that a character can learn with a skill point. The skills are in DefaultGame.ini. For a skill
// that changes something new, add a number here and use it in FVaultBuild.
USTRUCT()
struct FVaultSkill
{
	GENERATED_BODY()
	// Saves store this, so never rename or reuse it.
	UPROPERTY()
	FName Id;
	UPROPERTY()
	FString Label;
	// Who may learn it.
	UPROPERTY()
	FName Class;
	// Names the numbers below in braces, such as {GuardMs}, so the text cannot disagree with them.
	UPROPERTY()
	FString Description;
	// Added to the time a raised guard lasts.
	UPROPERTY()
	int32 GuardMs = 0;
	// Added to the first quick strike that starts this soon after a block.
	UPROPERTY()
	int32 RiposteDamage = 0;
	UPROPERTY()
	float RiposteSeconds = 0;
	// How much of its stamina cost a block gives back. Keep the total for all skills below 100.
	UPROPERTY()
	int32 BlockRefundPercent = 0;

	// The description with its numbers.
	FString Text() const;
};

UCLASS(Config = Game)
class UVaultSkills : public UObject
{
	GENERATED_BODY()
public:
	static TConstArrayView<FVaultSkill> All();
	static const FVaultSkill* Find(FName Id);

private:
#if WITH_DEV_AUTOMATION_TESTS
	friend class FSkillFixture;
#endif
	UPROPERTY(Config)
	TArray<FVaultSkill> Skills;
};
