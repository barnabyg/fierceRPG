#pragma once
#include "CoreMinimal.h"
#include "VaultAttributes.h"
#include "VaultMenu.h"

class AVaultCharacter;
class FVaultAutosave;
struct FVaultCharacterRecord;
struct FVaultClass;

// Makes a new character, one step at a time. The title screen owns one and opens it in its own place. The
// character exists only once the player confirms the summary.
class FVaultCreation final : public IVaultMenu
{
public:
	static constexpr int32 PointsToSpend = 2;

	explicit FVaultCreation(FVaultAutosave& InAutosave) : Autosave(InAutosave)
	{
	}
	// Start with nothing chosen. Leaving the first step calls Back.
	void Open(AVaultCharacter& Hero, TFunction<void()> Back);

	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Adjust(int32 Delta) override;
	bool IsTyping() const override;
	void Type(TCHAR Character) override;
	void Confirm() override;
	void Cancel() override;

private:
	enum class EStep : uint8
	{
		Name,
		Class,
		Attributes,
		Gloves,
		Summary
	};
	// The player goes through these in order. A new step needs a place here and a case in Page. AddSummary
	// shows what was chosen.
	static constexpr EStep Steps[] = {EStep::Name, EStep::Class, EStep::Attributes, EStep::Gloves,
	                                  EStep::Summary};
	EStep Step() const
	{
		return Steps[At];
	}
	void Go(int32 Delta);
	// The gloves are on show only while the player chooses them.
	void ShowChoice() const;
	// Say why the player cannot go on, or nothing.
	FString Obstacle() const;
	void Play();
	const FVaultClass& Chosen() const;
	// The character as chosen so far.
	FVaultCharacterRecord Draft() const;
	int32 PointsLeft() const
	{
		return PointsToSpend - Points.Num();
	}
	void AddName(FVaultPage& Page) const;
	void AddClasses(FVaultPage& Page) const;
	void AddAttributes(FVaultPage& Page) const;
	void AddGloves(FVaultPage& Page) const;
	void AddSummary(FVaultPage& Page) const;

	FVaultAutosave& Autosave;
	TWeakObjectPtr<AVaultCharacter> Player;
	TFunction<void()> Leave;
	int32 At = 0;
	FString Name;
	int32 ClassRow = 0, AttributeRow = 0, GloveRow = 0;
	// In the order they were spent.
	TArray<EVaultAttribute> Points;
	FString Refusal;
};
