#pragma once
#include "CoreMinimal.h"
#include "VaultCharacterRecord.h"
#include "VaultClass.generated.h"

// A calling the player can choose, and what a new character of that class starts with. Health and stamina
// follow from the attributes. The classes are in DefaultGame.ini.
USTRUCT()
struct FVaultClass
{
	GENERATED_BODY()
	// Saves store this, so never rename it.
	UPROPERTY()
	FName Id;
	UPROPERTY()
	FString Label;
	UPROPERTY()
	FString Description;
	UPROPERTY()
	int32 Strength = 0;
	UPROPERTY()
	int32 Vigour = 0;
	UPROPERTY()
	int32 Endurance = 0;
	UPROPERTY()
	int32 Marks = FVaultPackSnapshot::StartingMarks;

	// A nameless new character, at full health and stamina, with these points on top of the class's own.
	FVaultCharacterRecord NewCharacter(TConstArrayView<EVaultAttribute> Points = {}) const;
};

UCLASS(Config = Game)
class UVaultClasses : public UObject
{
	GENERATED_BODY()
public:
	static TConstArrayView<FVaultClass> All();
	static const FVaultClass* Find(FName Id);
	// The name to show for a class in a save. One that is no longer in the game shows its ID.
	static FString LabelOf(FName Id);

private:
	UPROPERTY(Config)
	TArray<FVaultClass> Classes;
};
