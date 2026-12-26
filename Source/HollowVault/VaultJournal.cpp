#include "VaultJournal.h"
#include "VaultAdventure.h"
#include "VaultCharacter.h"
#include "VaultGameMode.h"
#include "Engine/World.h"

FVaultJournalEntry FVaultJournal::Entry(const AVaultCharacter& Hero, const FVaultAdventure* Adventure)
{
	if (!Adventure)
		return {TEXT("Nothing left to do"),
		        TEXT("You have nothing left to do for now. Rest in Hollowmere or walk where you like.")};
	const bool bComplete = Hero.HasCompleted(Adventure->Id);
	const bool bBegun = bComplete || Hero.HasDiscovered(Adventure->Start);
	FVaultJournalEntry Entry;
	// An adventure that has not begun keeps its name to itself.
	Entry.Title = bBegun && Adventure->Title ? Adventure->Title : TEXT("What to do next");
	Entry.Objective = bComplete ? FString(TEXT("You have finished this adventure.")) : Adventure->Pause(Hero);
	if (bBegun && Adventure->Steps)
		Entry.Done = Adventure->Steps(Hero);
	Entry.bComplete = bComplete;
	return Entry;
}
void FVaultJournal::Opened()
{
	Row = 0;
}
TArray<const FVaultAdventure*> FVaultJournal::Entries() const
{
	TArray<const FVaultAdventure*> Found;
	const auto* Current = Hero.CurrentAdventure();
	if (Current)
		Found.Add(Current);
	if (const auto* Mode = Hero.GetWorld()->GetAuthGameMode<AVaultGameMode>())
		for (int32 Index = Mode->Adventures.Num() - 1; Index >= 0; --Index)
		{
			const auto& It = Mode->Adventures[Index];
			if (&It != Current && (Hero.HasCompleted(It.Id) || Hero.HasDiscovered(It.Start)))
				Found.Add(&It);
		}
	if (Found.IsEmpty())
		Found.Add(nullptr);
	return Found;
}
FVaultPage FVaultJournal::Page() const
{
	FVaultPage Page;
	Page.Kind = EVaultPage::Journal;
	Page.Title = TEXT("Journal");
	const auto Found = Entries();
	for (const auto* Adventure : Found)
	{
		const auto It = Entry(Hero, Adventure);
		Page.Rows.Add(It.Title);
		Page.Details.Add(It.bComplete ? TEXT("Finished") : TEXT(""));
	}
	Page.Selected = FMath::Min(Row, Found.Num() - 1);
	Page.Journal = Entry(Hero, Found[Page.Selected]);
	Page.Body = Page.Journal->Objective;
	if (Found.Num() > 1)
		Page.Help.Add({TEXT("Up / Down"), TEXT("Choose")});
	Page.Help.Add({TEXT("J / Esc"), TEXT("Close")});
	return Page;
}
void FVaultJournal::Select(int32 Delta)
{
	Row = FMath::Clamp(Row + Delta, 0, Entries().Num() - 1);
}
void FVaultJournal::Cancel()
{
	Hero.CloseMenu();
}
