#include "VaultCharacter.h"
#include "VaultHUD.h"
#include "Components/InputComponent.h"
#include "GameFramework/PlayerController.h"

// How the keyboard and the mouse work the open menu.

namespace
{
// Pointing at a row in a plain list chooses it. The pages with details beside the list keep their choice
// while the cursor crosses to those details.
bool ChoosesByPointing(EVaultPage Kind)
{
	return Kind == EVaultPage::Dialogue || Kind == EVaultPage::Title || Kind == EVaultPage::Pause ||
	       Kind == EVaultPage::Notice;
}
} // namespace

FVaultTouch FVaultTouch::Of(const FVaultBinding& Hint)
{
	TArray<FString> Keys;
	Hint.Key.ParseIntoArray(Keys, TEXT(" / "));
	FVaultTouch Touch;
	if (Keys.Contains(TEXT("Esc")))
		Touch.Kind = EVaultTouch::Cancel;
	else if (Keys.Contains(TEXT("Enter")) || Keys.Contains(TEXT("E")))
		Touch.Kind = EVaultTouch::Confirm;
	else if (Keys.Contains(TEXT("Q")))
		Touch.Kind = EVaultTouch::Quit;
	else if (Keys.Contains(TEXT("Delete")))
		Touch.Kind = EVaultTouch::Discard;
	return Touch;
}

void AVaultCharacter::BindMenuKeys(UInputComponent& Input)
{
	// Other bindings share these keys, and a page may be open while the game is paused.
	auto Bind = [&Input](const FKey& Key, EInputEvent Event) -> FInputActionUnifiedDelegate& {
		auto& Binding = Input.KeyBindings.Emplace_GetRef(FInputChord(Key), Event);
		Binding.bConsumeInput = false;
		Binding.bExecuteWhenPaused = true;
		return Binding.KeyDelegate;
	};
	struct FSteer
	{
		FKey Key;
		int32 Across, Down;
	};
	for (const auto& [Key, Across, Down] : {FSteer{EKeys::Up, 0, -1},
	                                        {EKeys::Down, 0, 1},
	                                        {EKeys::Left, -1, 0},
	                                        {EKeys::Right, 1, 0},
	                                        {EKeys::W, 0, -1},
	                                        {EKeys::S, 0, 1},
	                                        {EKeys::A, -1, 0},
	                                        {EKeys::D, 1, 0},
	                                        {EKeys::MouseScrollUp, 0, -1},
	                                        {EKeys::MouseScrollDown, 0, 1}})
	{
		Bind(Key, IE_Pressed)
		    .GetDelegateForManualSet()
		    .BindUObject(this, &AVaultCharacter::PressSteer, Key, Across, Down);
		Bind(Key, IE_Repeat)
		    .GetDelegateForManualSet()
		    .BindUObject(this, &AVaultCharacter::RepeatSteer, Key, Across, Down);
	}
	const FKey Numbers[] = {EKeys::One, EKeys::Two,   EKeys::Three, EKeys::Four, EKeys::Five,
	                        EKeys::Six, EKeys::Seven, EKeys::Eight, EKeys::Nine};
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(Numbers); ++Index)
		Bind(Numbers[Index], IE_Pressed)
		    .GetDelegateForManualSet()
		    .BindUObject(this, &AVaultCharacter::PressNumber, Index + 1);
	Bind(EKeys::Z, IE_Pressed).GetDelegateForManualSet().BindUObject(this, &AVaultCharacter::TurnSection, -1);
	Bind(EKeys::X, IE_Pressed).GetDelegateForManualSet().BindUObject(this, &AVaultCharacter::TurnSection, 1);
	Bind(EKeys::Delete, IE_Pressed).GetDelegateForManualSet().BindUObject(this, &AVaultCharacter::Discard);
	Bind(EKeys::LeftMouseButton, IE_Pressed)
	    .GetDelegateForManualSet()
	    .BindUObject(this, &AVaultCharacter::ClickCursor);
}
void AVaultCharacter::Steer(int32 Across, int32 Down)
{
	if (!ActiveMenu)
		return;
	if (Across)
		ActiveMenu->Adjust(Across);
	else
		ActiveMenu->Select(Down);
}
void AVaultCharacter::PressSteer(FKey Key, int32 Across, int32 Down)
{
	Steering = HasMenu() ? Key : FKey();
	Steer(Across, Down);
}
void AVaultCharacter::RepeatSteer(FKey Key, int32 Across, int32 Down)
{
	if (!HasMenu())
		Steering = FKey();
	else if (Steering == Key)
		Steer(Across, Down);
}
IVaultMenu& AVaultCharacter::TabPage(int32 Tab)
{
	if (Tab == JournalTab)
		return Journal;
	return Tab == SheetTab ? static_cast<IVaultMenu&>(Sheet) : *Inventory;
}
int32 AVaultCharacter::OpenTab()
{
	for (int32 Tab = 0; Tab < Tabs; ++Tab)
		if (IsMenuOpen(TabPage(Tab)))
			return Tab;
	return INDEX_NONE;
}
void AVaultCharacter::TurnTo(int32 Tab)
{
	const int32 Now = OpenTab();
	if (Tab == Now || Tab >= Tabs)
		return;
	auto& Next = TabPage(Tab);
	if (Now != INDEX_NONE)
		ActiveMenu = &Next;
	else if (!OpenMenu(Next))
		return;
	Next.Opened();
}
void AVaultCharacter::ToggleTab(int32 Tab)
{
	// On its own page the key goes back, which closes the book unless something is open within the page.
	if (OpenTab() == Tab)
		ActiveMenu->Cancel();
	else
		TurnTo(Tab);
}
void AVaultCharacter::PressNumber(int32 Number)
{
	if (!ActiveMenu || IsTyping())
		return;
	if (OpenTab() != INDEX_NONE)
	{
		TurnTo(Number - 1);
		return;
	}
	const auto Page = ActiveMenu->Page();
	if (!Page.bNumbered || !Page.Rows.IsValidIndex(Number - 1))
		return;
	ActiveMenu->Pick(Number - 1);
	Confirm();
}
void AVaultCharacter::TurnSection(int32 Delta)
{
	if (!ActiveMenu || IsTyping())
		return;
	const auto Page = ActiveMenu->Page();
	if (const int32 Count = Page.Sections.Num(); Count > 1)
		ActiveMenu->OpenSection((Page.Section + Delta + Count) % Count);
}

void AVaultCharacter::PointAt(const FVaultTouch& Touch)
{
	if (ActiveMenu && Touch.Kind == EVaultTouch::Row && ChoosesByPointing(ActiveMenu->Page().Kind))
		ActiveMenu->Pick(Touch.Index);
}
void AVaultCharacter::Click(const FVaultTouch& Touch)
{
	switch (Touch.Kind)
	{
	case EVaultTouch::Confirm:
		Confirm();
		return;
	case EVaultTouch::Cancel:
		Cancel();
		return;
	case EVaultTouch::Quit:
		QuitPaused();
		return;
	case EVaultTouch::Discard:
		// The row that shows this is already the chosen one.
		Discard();
		return;
	default:
		break;
	}
	if (!ActiveMenu)
		return;
	const auto Before = ActiveMenu->Page();
	if (Touch.Kind == EVaultTouch::Section)
	{
		ActiveMenu->OpenSection(Touch.Index);
		return;
	}
	if (Touch.Kind == EVaultTouch::Tab)
	{
		TurnTo(Touch.Index);
		return;
	}
	if (Touch.Kind != EVaultTouch::Row && Touch.Kind != EVaultTouch::Adjust)
		return;
	const bool bElsewhere = Touch.Section != INDEX_NONE && Touch.Section != Before.Section;
	if (bElsewhere)
		ActiveMenu->OpenSection(Touch.Section);
	ActiveMenu->Pick(Touch.Index);
	if (Touch.Kind == EVaultTouch::Adjust)
	{
		ActiveMenu->Adjust(Touch.Delta);
		return;
	}
	// Beside details, the first click chooses and the next one acts. In character creation a click only
	// chooses, because confirming goes on to the next step.
	if (ChoosesByPointing(Before.Kind) ||
	    (!bElsewhere && Before.Selected == Touch.Index && Before.Kind != EVaultPage::Creation))
		Confirm();
}
void AVaultCharacter::ClickCursor()
{
	if (!HasMenu() && !CanRetry())
		return;
	const auto* Player = Cast<APlayerController>(GetController());
	const auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
	if (const auto* Touch = HUD ? HUD->Touched() : nullptr)
	{
		// The page may close or redraw, so take a copy.
		const FVaultTouch What = *Touch;
		Click(What);
	}
}
