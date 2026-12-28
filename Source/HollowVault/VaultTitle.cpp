#include "VaultTitle.h"
#include "VaultAutosave.h"
#include "VaultCharacter.h"
#include "VaultClass.h"
#include "VaultGameMode.h"
#include "VaultName.h"
#include "VaultHouse.h"
#include "VaultMine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Internationalization/Culture.h"
#include "Internationalization/Internationalization.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

namespace
{
enum EMainRow
{
	ContinueRow,
	NewRow,
	LoadRow,
	SettingsRow,
	ControlsRow,
	QuitRow,
	MainRows
};
// In the map's options, so that it lasts for one reload and outweighs the launch options.
const TCHAR* TitleOption = TEXT("Title");

bool NeedsCharacter(int32 Row)
{
	return Row == ContinueRow || Row == LoadRow;
}
bool IsGood(EVaultSaveStatus Status)
{
	return Status == EVaultSaveStatus::Loaded || Status == EVaultSaveStatus::Recovered;
}
FString NameOf(const FVaultSaveEntry& Entry)
{
	switch (Entry.Status)
	{
	case EVaultSaveStatus::Loaded:
	case EVaultSaveStatus::Recovered:
		return VaultName::Shown(Entry.Header.Name);
	case EVaultSaveStatus::TooNew:
		return TEXT("Save from a later version");
	case EVaultSaveStatus::Unread:
		return TEXT("Save that cannot be read");
	default:
		return TEXT("Damaged save");
	}
}
FString DescriptionOf(const FVaultSaveEntry& Entry)
{
	// Names can repeat, so give the exact time, in the player's time zone. The game is in English, so the
	// date is too.
	const FString Time = FText::AsDateTime(Entry.Header.Played, TEXT("%e %b %Y, %H:%M"), FString(),
	                                       FInternationalization::Get().GetCulture(TEXT("en-GB")))
	                         .ToString();
	if (!IsGood(Entry.Status))
		return TEXT("Last written ") + Time;
	FString Text = FString::Printf(TEXT("Level %d"), Entry.Header.Level);
	if (!Entry.Header.Class.IsNone())
		Text += TEXT(" ") + UVaultClasses::LabelOf(Entry.Header.Class);
	Text += TEXT(", played ") + Time;
	// Last, because a long one may be cut short.
	if (!Entry.Header.Place.IsEmpty())
		Text += TEXT(", at ") + Entry.Header.Place;
	return Text;
}
} // namespace

void FVaultTitle::Begin(AVaultCharacter& Hero)
{
	Player = &Hero;
	const auto* Mode = Hero.GetWorld()->GetAuthGameMode();
	if (!Autosave.UsesDisk())
		Autosave.Practise(Hero);
	else if (Mode && UGameplayStatics::HasOption(Mode->OptionsString, TitleOption))
		Show(EView::Main);
	else if (VaultMine::StartIfAsked(Hero, Autosave) || VaultHouse::StartIfAsked(Hero, Autosave))
		return;
	else if (FParse::Param(FCommandLine::Get(), TEXT("NewGame")))
		NewCharacter();
	else if (FVaultAutosave::UsesStandardFighter())
		Load();
	else
		Show(EView::Main);
}
bool FVaultTitle::IsOpen(const AVaultCharacter& Hero) const
{
	return Hero.IsMenuOpen(*this) || Hero.IsMenuOpen(Creation) || Hero.IsMenuOpen(Options);
}
void FVaultTitle::Return() const
{
	const auto* Hero = Player.Get();
	if (!Hero)
		return;
	if (Autosave.UsesDisk())
		UGameplayStatics::OpenLevel(Hero, FName(*Hero->GetWorld()->GetOutermost()->GetName()), true,
		                            TitleOption);
	else
		Quit();
}
void FVaultTitle::Quit() const
{
	if (const auto* Hero = Player.Get())
		UKismetSystemLibrary::QuitGame(Hero, Hero->GetController<APlayerController>(), EQuitPreference::Quit,
		                               false);
}
void FVaultTitle::Show(EView Next)
{
	View = Next;
	Answer = 0;
	if (View == EView::Main || View == EView::Load)
	{
		Everyone = FVaultSaveStore().List();
		if (Everyone.IsEmpty())
		{
			View = EView::Main;
			MainRow = NeedsCharacter(MainRow) ? NewRow : MainRow;
		}
		// Stay with the same character if they are still there.
		const int32 Place = Everyone.IndexOfByPredicate(
		    [this](const FVaultSaveEntry& Entry) { return Entry.Id == Chosen.Id; });
		ListRow = Place != INDEX_NONE ? Place : FMath::Clamp(ListRow, 0, FMath::Max(0, Everyone.Num() - 1));
	}
	if (auto* Hero = Player.Get(); Hero && !Hero->IsMenuOpen(*this))
		Hero->OpenMenu(*this);
}
void FVaultTitle::NewCharacter()
{
	auto* Hero = Player.Get();
	if (!Hero)
		return;
	Hero->CloseMenu();
	if (FVaultAutosave::UsesStandardFighter())
	{
		Autosave.Start(*Hero, FVaultCharacterRecord::StandardFighter());
		return;
	}
	Creation.Open(*Hero, [this] {
		MainRow = NewRow;
		Show(EView::Main);
	});
}
void FVaultTitle::Load()
{
	auto* Hero = Player.Get();
	if (!Hero)
		return;
	const FVaultSaveStore Store;
	const FVaultLoad Save = Chosen.Id.IsValid() ? Store.Read(Chosen.Id) : Store.ReadLatest();
	Found = Save.Status;
	if (Found == EVaultSaveStatus::None)
	{
		// Without a choice, there is nobody to carry on with. Otherwise their files have just gone.
		if (Chosen.Id.IsValid())
			Show(Origin);
		else
			NewCharacter();
		return;
	}
	if (IsGood(Found))
	{
		Hero->CloseMenu();
		Autosave.Resume(*Hero, Save);
	}
	if (Found != EVaultSaveStatus::Loaded)
		Show(EView::Trouble);
}
void FVaultTitle::Delete()
{
	Show(FVaultSaveStore().Delete(Chosen.Id) ? EView::Load : EView::NotDeleted);
}

FVaultPage FVaultTitle::Page() const
{
	FVaultPage Page;
	Page.Kind = EVaultPage::Title;
	Page.Help = {{TEXT("Up / Down"), TEXT("Choose")}, {TEXT("E / Enter"), TEXT("Confirm")}};
	switch (View)
	{
	case EView::Main:
		AddMain(Page);
		break;
	case EView::Load:
		Page.Title = TEXT("Load a character");
		for (const auto& Entry : Everyone)
		{
			Page.Rows.Add(NameOf(Entry));
			Page.Details.Add(DescriptionOf(Entry));
		}
		Page.Selected = ListRow;
		Page.Folio = FString::Printf(TEXT("%d / %d"), ListRow + 1, Everyone.Num());
		Page.bCanDiscard = true;
		Page.Help.Add({TEXT("Delete"), TEXT("Delete")});
		Page.Help.Add({TEXT("Esc"), TEXT("Back")});
		break;
	case EView::Ask:
		Page.Title = TEXT("Delete this character?");
		Page.Body =
		    FString::Printf(TEXT("%s. %s. This cannot be undone."), *NameOf(Chosen), *DescriptionOf(Chosen));
		Page.Rows = {TEXT("No"), TEXT("Yes, delete")};
		Page.Selected = Answer;
		Page.Help.Add({TEXT("Esc"), TEXT("No")});
		break;
	case EView::NotDeleted:
		Page.Kind = EVaultPage::Notice;
		Page.Title = TEXT("Not deleted");
		Page.Body = NameOf(Chosen) + TEXT(" could not be deleted. Another program may have the save open. "
		                                  "Close that program, then try again.");
		Page.Help = {{TEXT("Enter"), TEXT("Back")}};
		break;
	case EView::Trouble:
		AddTrouble(Page);
		break;
	}
	return Page;
}
void FVaultTitle::AddMain(FVaultPage& Page) const
{
	Page.Title = TEXT("The Hollow Vault");
	Page.Rows = {TEXT("Continue"), TEXT("New character"), TEXT("Load"),
	             TEXT("Settings"), TEXT("Controls"),      TEXT("Quit")};
	Page.Details.SetNum(MainRows);
	Page.Selected = MainRow;
	if (Everyone.IsEmpty())
	{
		Page.Unavailable = {ContinueRow, LoadRow};
		for (const int32 Index : Page.Unavailable)
			Page.Details[Index] = TEXT("You have no characters yet");
	}
	else
	{
		Page.Rows[ContinueRow] += TEXT(" / ") + NameOf(Everyone[0]);
		Page.Details[ContinueRow] = DescriptionOf(Everyone[0]);
	}
}
void FVaultTitle::AddTrouble(FVaultPage& Page) const
{
	Page.Kind = EVaultPage::Notice;
	if (Found == EVaultSaveStatus::Recovered)
	{
		Page.Title = TEXT("An earlier save was used");
		Page.Body = FString::Printf(TEXT("Your latest save was damaged, so you will carry on from the one "
		                                 "before it. That was saved %s."),
		                            *Autosave.LastSave());
		Page.Help = {{TEXT("Enter"), TEXT("Continue")}};
		return;
	}
	if (Found == EVaultSaveStatus::Unread)
	{
		Page.Title = TEXT("Your save cannot be read");
		Page.Body = TEXT("Another program may have it open. Nothing has been changed. Wait a moment or close "
		                 "that program, then try again.");
		Page.Help = {{TEXT("Enter"), TEXT("Try again")}, {TEXT("Esc"), TEXT("Back")}};
		return;
	}
	Page.Title = TEXT("Your save cannot be opened");
	Page.Body = Found == EVaultSaveStatus::TooNew
	                ? TEXT("A later version of the game saved this character. Use that version to play them "
	                       "again.")
	                : TEXT("The save for this character is damaged.");
	Page.Body +=
	    TEXT(" The files will stay as they are. You can play someone else or start a new character.");
	Page.Help = {{TEXT("Enter"), TEXT("Back")}};
}

int32& FVaultTitle::Row()
{
	return View == EView::Main ? MainRow : View == EView::Ask ? Answer : ListRow;
}
int32 FVaultTitle::RowCount() const
{
	return View == EView::Main ? static_cast<int32>(MainRows) : View == EView::Ask ? 2 : Everyone.Num();
}
void FVaultTitle::Select(int32 Delta)
{
	if (View == EView::NotDeleted || View == EView::Trouble)
		return;
	int32 Next = Row() + Delta;
	// Pass over the rows that need a character.
	while (View == EView::Main && Everyone.IsEmpty() && NeedsCharacter(Next))
		Next += Delta;
	if (Next >= 0 && Next < RowCount())
		Row() = Next;
}
void FVaultTitle::Confirm()
{
	switch (View)
	{
	case EView::Main:
		ConfirmMain();
		break;
	case EView::Load:
		if (!Everyone.IsValidIndex(ListRow))
			break;
		Chosen = Everyone[ListRow];
		Origin = EView::Load;
		Load();
		break;
	case EView::Ask:
		if (Answer == 0)
			Cancel();
		else
			Delete();
		break;
	case EView::NotDeleted:
		Cancel();
		break;
	case EView::Trouble:
		if (Found == EVaultSaveStatus::Unread)
			Load();
		else
			Cancel();
		break;
	}
}
void FVaultTitle::Discard()
{
	if (View != EView::Load || !Everyone.IsValidIndex(ListRow))
		return;
	Chosen = Everyone[ListRow];
	Show(EView::Ask);
}
void FVaultTitle::ShowOptions(FVaultOptions::EView Which)
{
	auto* Hero = Player.Get();
	if (!Hero)
		return;
	Options.Open(*Hero, Which, [this] {
		if (auto* Back = Player.Get())
			Back->SwapMenu(*this);
	});
}
void FVaultTitle::ConfirmMain()
{
	Chosen = {};
	ListRow = 0;
	switch (MainRow)
	{
	case ContinueRow:
		if (!Everyone.IsEmpty())
		{
			// The one that the row names, whatever has happened to the files since.
			Chosen = Everyone[0];
			Origin = EView::Main;
			Load();
		}
		break;
	case NewRow:
		NewCharacter();
		break;
	case LoadRow:
		Show(EView::Load);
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
void FVaultTitle::Cancel()
{
	switch (View)
	{
	case EView::Main:
		// Only the Quit row leaves the game.
		break;
	case EView::Load:
		Show(EView::Main);
		break;
	case EView::Ask:
	case EView::NotDeleted:
		Show(EView::Load);
		break;
	case EView::Trouble:
		if (Found != EVaultSaveStatus::Recovered)
			Show(Origin);
		else if (auto* Hero = Player.Get())
			Hero->CloseMenu();
		break;
	}
}
