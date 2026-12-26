#include "VaultPause.h"
#include "VaultAdventure.h"
#include "VaultCharacter.h"
#include "VaultGameMode.h"
#include "Engine/World.h"

namespace
{
enum EPauseRow
{
	ResumeRow,
	SettingsRow,
	ControlsRow,
	QuitRow,
	PauseRows
};
const TCHAR* QuitLabel(const AVaultGameMode* Mode)
{
	return Mode && Mode->Autosave.UsesDisk() ? TEXT("Quit to title") : TEXT("Quit game");
}
} // namespace

void FVaultPause::Opened()
{
	Prompt = EPrompt::None;
	Row = ResumeRow;
}
FVaultPage FVaultPause::Page() const
{
	FVaultPage Page;
	const auto* Mode = Hero.GetWorld()->GetAuthGameMode<AVaultGameMode>();
	if (Prompt != EPrompt::None)
	{
		const bool bUnsaved = Prompt == EPrompt::Unsaved;
		const TCHAR* Leave = bUnsaved ? TEXT("Leave anyway") : QuitLabel(Mode);
		Page.Kind = EVaultPage::Notice;
		Page.Title = bUnsaved ? TEXT("Leave without saving?") : TEXT("Leave the vault?");
		if (Mode)
			Page.Body = Mode->Autosave.Report();
		Page.Rows = {TEXT("Back to pause"), Leave};
		Page.Selected = Answer;
		Page.Help = {{TEXT("Esc"), TEXT("Back to pause")}, {TEXT("Q"), Leave}};
		return Page;
	}
	Page.Kind = EVaultPage::Pause;
	Page.Title = TEXT("Paused");
	const auto* Adventure = Hero.CurrentAdventure();
	Page.Body = Adventure
	                ? Adventure->Pause(Hero)
	                : TEXT("You have nothing left to do for now. Rest in Hollowmere or walk where you like.");
	if (Mode)
		Page.Folio = Mode->Autosave.Report();
	Page.Rows = {TEXT("Resume"), TEXT("Settings"), TEXT("Controls"), QuitLabel(Mode)};
	Page.Selected = Row;
	Page.Help = {{TEXT("Up / Down"), TEXT("Choose")},
	             {TEXT("E / Enter"), TEXT("Confirm")},
	             {TEXT("Esc"), TEXT("Resume")},
	             {TEXT("Q"), QuitLabel(Mode)}};
	return Page;
}
void FVaultPause::Select(int32 Delta)
{
	if (Prompt == EPrompt::None)
		Row = FMath::Clamp(Row + Delta, 0, PauseRows - 1);
	else
		Answer = FMath::Clamp(Answer + Delta, 0, 1);
}
void FVaultPause::Confirm()
{
	if (Prompt != EPrompt::None)
	{
		if (Answer == 0)
			Cancel();
		else
			Quit();
		return;
	}
	switch (Row)
	{
	case ResumeRow:
		Hero.SetPaused(false);
		break;
	case SettingsRow:
		ShowOptions(FVaultOptions::EView::Settings);
		break;
	case ControlsRow:
		ShowOptions(FVaultOptions::EView::Controls);
		break;
	default:
		Quit();
		break;
	}
}
void FVaultPause::ShowOptions(FVaultOptions::EView View)
{
	Options.Open(Hero, View, [this] { Hero.SwapMenu(*this); });
}
void FVaultPause::Cancel()
{
	if (Prompt != EPrompt::None)
		Prompt = EPrompt::None;
	else
		Hero.SetPaused(false);
}
void FVaultPause::Quit()
{
	auto* Mode = Hero.GetWorld()->GetAuthGameMode<AVaultGameMode>();
	if (!Mode)
		return;
	Answer = 0;
	// The prompt says whether the game is saved, so find out now. Try once more before leaving.
	Mode->Autosave.Flush();
	if (Prompt == EPrompt::None)
		Prompt = EPrompt::Ask;
	else if (Prompt == EPrompt::Ask && Mode->Autosave.WouldLose())
		Prompt = EPrompt::Unsaved;
	else
		Mode->Title.Return();
}
