#if WITH_DEV_AUTOMATION_TESTS
#include "VaultName.h"
#include "VaultTitleWalk.h"
#include "Engine/Console.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "EngineFontServices.h"
#include "Fonts/FontMeasure.h"
#include "UnrealClient.h"

namespace
{
// These start as a player does. CreateName and CreateWalk have -NewGame, which skips the title screen.
class FCreate : public VaultSaved::FTitleWalk
{
public:
	using FTitleWalk::FTitleWalk;

protected:
	virtual bool Act() = 0;
	bool Walk() override
	{
		if (Shot.IsEmpty())
			return Act();
		// Save what is on screen before the next stage changes it. Anything that has just appeared needs a
		// few frames to sharpen.
		if (!bSettled)
		{
			bSettled = true;
			Wait(.5);
			return false;
		}
		bSettled = false;
		FVector2D Size(0, 0);
		if (const auto* Viewport = World->GetGameViewport())
			Viewport->GetViewportSize(Size);
		FScreenshotRequest::RequestScreenshot(
		    FString::Printf(TEXT("Create%s-%d.png"), *Shot, FMath::RoundToInt32(Size.Y)), false, false);
		Shot.Reset();
		Wait(.3);
		return false;
	}
	void Look(const TCHAR* Name)
	{
		if (bCapture)
			Shot = Name;
	}
	void Erase(int32 Count) const
	{
		for (int32 Index = 0; Index < Count; ++Index)
			Type(EKeys::BackSpace);
	}
	FVaultCreationDetails Details() const
	{
		return Page().Creation.Get(FVaultCreationDetails());
	}
	FString Typed() const
	{
		return Details().Typed.Get(TEXT("(not typing)"));
	}
	FString Fact(const TCHAR* Label) const
	{
		for (const auto& It : Details().Facts)
			if (It.Label == Label)
				return It.Value;
		return TEXT("(missing)");
	}
	using FTitleWalk::Shows;
	void Shows(const TCHAR* Title, const TCHAR* Folio) const
	{
		const auto Now = Page();
		Test.TestTrue(TEXT("Character creation is open"), Now.Kind == EVaultPage::Creation);
		Test.TestEqual(*FString::Printf(TEXT("The page at stage %d"), Stage), Now.Title, FString(Title));
		Test.TestEqual(TEXT("How far along it is"), Now.Folio, FString(Folio));
	}
	void Nobody() const
	{
		Test.TestTrue(TEXT("Nobody is being played"), LastPlace().IsNone());
		Test.TestTrue(TEXT("Nothing is saved"), Files(TEXT("*")).IsEmpty());
	}
	const bool bCapture = FParse::Param(FCommandLine::Get(), TEXT("CaptureCreation"));

private:
	FString Shot;
	bool bSettled = false;
};

// Development builds bind keys that also make letters. This hears what those bindings would.
class FKeyEar
{
public:
	void Listen(APlayerController& Player)
	{
		auto* Input = NewObject<UInputComponent>(&Player);
		Input->RegisterComponent();
		Input->Priority = 1000;
		Input->bBlockInput = false;
		for (const FKey Key :
		     {EKeys::Apostrophe, EKeys::Semicolon, EKeys::Tilde, EKeys::NumPadOne, EKeys::Z, EKeys::W})
			for (const EInputEvent Event : {IE_Pressed, IE_Repeat, IE_Released})
			{
				FInputKeyBinding Binding(FInputChord(Key), Event);
				Binding.bConsumeInput = false;
				Binding.KeyDelegate.GetDelegateForManualSet().BindLambda([this, Key, Event] {
					Heard += FString::Printf(TEXT("%s %d, "), *Key.ToString(), static_cast<int32>(Event));
				});
				Input->KeyBindings.Add(MoveTemp(Binding));
			}
		Player.PushInputComponent(Input);
	}
	FString Heard;
};

class FCreateName final : public FCreate
{
	using FCreate::FCreate;

	bool Act() override
	{
		switch (Stage++)
		{
		case 0:
			Shows(TEXT("Name your character"), TEXT("1 / 5"));
			Nobody();
			Test.TestEqual(TEXT("There is no name yet"), Typed(), FString());
			Press({EKeys::Enter});
			return false;
		case 1:
			Refused(TEXT("An empty name is refused"));
			Write(TEXT("   "));
			Test.TestEqual(TEXT("Spaces alone are nothing"), Typed(), FString());
			Press({EKeys::Enter});
			return false;
		case 2:
			Refused(TEXT("So are spaces"));
			// E, Q, Space, digits and WASD must only type.
			Write(TEXT("  Queen  Eve 2 "));
			Wait(.3);
			return false;
		case 3:
			Shows(TEXT("Name your character"), TEXT("1 / 5"));
			Test.TestEqual(TEXT("Letters type, and spaces do not repeat"), Typed(),
			               FString(TEXT("Queen Eve 2 ")));
			Test.TestTrue(TEXT("The reason has gone"), Details().Refusal.IsEmpty());
			Test.TestFalse(TEXT("The game is not paused"), World->IsPaused());
			Erase(8);
			Test.TestEqual(TEXT("Backspace erases"), Typed(), FString(TEXT("Quee")));
			Erase(9);
			Test.TestEqual(TEXT("Backspace stops at nothing"), Typed(), FString());
			Letters();
			Press({EKeys::Enter});
			return false;
		case 4:
			// As in the engine's gameplay debugger, which opens when the apostrophe is let go.
			Ear.Listen(*Player);
			SendVaultViewportKey(Player, EKeys::W, IE_Pressed);
			Press({EKeys::Escape});
			return false;
		case 5:
			Test.TestEqual(TEXT("Nothing is typed on the class step"), Ear.Heard, FString(TEXT("W 0, ")));
			Ear.Heard.Reset();
			Clear();
			for (const auto& [Key, Letter] :
			     {std::pair(EKeys::Apostrophe, TEXT('\'')), std::pair(EKeys::Semicolon, TEXT(';')),
			      std::pair(EKeys::Tilde, TEXT('`')), std::pair(EKeys::NumPadOne, TEXT('1'))})
			{
				SendVaultViewportKey(Player, Key, IE_Pressed);
				SendVaultCharacter(Player, Letter);
				SendVaultViewportKey(Player, Key, IE_Repeat);
				SendVaultViewportKey(Player, Key, IE_Released);
			}
			Test.TestEqual(TEXT("Every letter arrives"), Typed(), FString(TEXT("';`1")));
			// Held since before the page opened, so the game must hear that it is let go.
			SendVaultViewportKey(Player, EKeys::W, IE_Released);
			// Still held when the page closes.
			SendVaultViewportKey(Player, EKeys::Apostrophe, IE_Pressed);
			Wait(.1);
			return false;
		case 6:
			Test.TestEqual(TEXT("The engine hears no typing"), Ear.Heard, FString(TEXT("W 1, ")));
			Ear.Heard.Reset();
			Clear();
			Write(TEXT("Zoë O'Brien-Łuk"));
			Press({EKeys::Enter});
			return false;
		case 7:
			Shows(TEXT("Choose a class"), TEXT("2 / 5"));
			SendVaultViewportKey(Player, EKeys::Apostrophe, IE_Released);
			Strike(EKeys::Z);
			Wait(.1);
			return false;
		case 8:
			Test.TestEqual(TEXT("Nor the end of it, but other steps have their keys"), Ear.Heard,
			               FString(TEXT("Z 0, Z 1, ")));
			Write(TEXT("xyz"));
			Press({EKeys::Escape});
			return false;
		case 9:
			Shows(TEXT("Name your character"), TEXT("1 / 5"));
			Test.TestTrue(TEXT("The name is kept, and only this step takes typing"),
			              Typed().Equals(TEXT("Zoë O'Brien-Łuk")));
			Nobody();
			Widest();
			return true;
		default:
			return true;
		}
	}
	void Refused(const TCHAR* What) const
	{
		Shows(TEXT("Name your character"), TEXT("1 / 5"));
		Test.TestFalse(What, Details().Refusal.IsEmpty());
	}
	void Becomes(const TCHAR* What, const FString& Text, const FString& Name) const
	{
		Write(Text);
		Test.TestTrue(FString::Printf(TEXT("%s, not %s"), What, *Typed()),
		              Typed().Equals(Name, ESearchCase::CaseSensitive));
	}
	void Clear() const
	{
		Erase(VaultName::Longest);
	}
	void Letters() const
	{
		const FString Acute = FString::Chr(0x301), Dot = FString::Chr(0x323);
		Becomes(TEXT("Accents and other alphabets type"), TEXT("Éß ñÅ Жω"), TEXT("Éß ñÅ Жω"));
		Clear();
		FString Junk = TEXT("A");
		for (const TCHAR Letter :
		     {0x1, 0x7f, 0x9f, 0xad, 0x200b, 0x202e, 0xfeff, 0xfffd, 0x4e2d, 0xd83d, 0xde00, 0xf6c3})
			Junk += Letter;
		Becomes(TEXT("What the font cannot show is dropped"), Junk + TEXT("b"), TEXT("Ab"));
		Clear();
		Becomes(TEXT("Every kind of space is a plain one"), TEXT("a") + FString::Chr(0xa0) + TEXT("b"),
		        TEXT("a b"));
		Clear();
		Becomes(TEXT("An accent needs a letter"), Acute + TEXT("e") + Acute + Dot + Dot,
		        TEXT("e") + Acute + Dot);
		Test.TestEqual(TEXT("It is one character with its letter"), Details().Count, FString(TEXT("1 / 18")));
		Erase(1);
		Test.TestEqual(TEXT("They are erased together"), Typed(), FString());

		FString Long, Kept;
		for (int32 Index = 0; Index < 30; ++Index)
		{
			Long += TEXT("Щ") + Acute + Dot;
			if (Index < 18)
				Kept += TEXT("Щ") + Acute + Dot;
		}
		Becomes(TEXT("The name stops at 18 characters"), Long, Kept);
		Test.TestEqual(TEXT("The count shows it"), Details().Count, FString(TEXT("18 / 18")));
		Test.TestTrue(TEXT("It fits in a save"), FTCHARToUTF8(*Kept).Length() < 512);
		Clear();

		// The grave key makes an accent on some keyboards. It must not open the console.
		Strike(EKeys::Tilde);
		const auto* Viewport = World->GetGameViewport();
		Test.TestFalse(TEXT("The console stays closed"),
		               Viewport && Viewport->ViewportConsole && Viewport->ViewportConsole->ConsoleActive());
		Becomes(TEXT("A last space can be typed"), TEXT("Zoë O'Brien-Łuk"), TEXT("Zoë O'Brien-Łuk"));
	}
	// The longest name in the widest letter must fit the title screen's Continue row.
	void Widest() const
	{
		constexpr double RowWidth = 506, RowSize = 1.25;
		const auto Measure = FEngineFontServices::Get().GetFontMeasure();
		if (!Test.TestTrue(TEXT("Fonts can be measured"), Measure.IsValid()))
			return;
		for (const double Scale : {1280 / 960., 2560 / 960.})
		{
			const FSlateFontInfo Face(UEngine::GetMediumFont(), 10.5 * RowSize * Scale, TEXT("Regular"));
			double Most = 0;
			FString Which;
			int32 Letters = 0;
			for (int32 Code = 0; Code < 0x10000; ++Code)
			{
				FString Name;
				VaultName::Add(Name, static_cast<TCHAR>(Code));
				if (Name.IsEmpty())
					continue;
				++Letters;
				const double Width =
				    Measure->Measure(TEXT("Continue / ") + FString::ChrN(VaultName::Longest, Name[0]), Face)
				        .X /
				    Scale;
				if (Width > Most)
				{
					Most = Width;
					Which = Name;
				}
			}
			Test.TestTrue(TEXT("The font has several alphabets"), Letters > 500 && Letters < 1500);
			Test.TestTrue(
			    FString::Printf(TEXT("The widest name, all %s, takes %.0f of %.0f"), *Which, Most, RowWidth),
			    Most > 200 && Most <= RowWidth);
			UE_LOG(LogTemp, Display, TEXT("WidestName %s %.1f of %.0f from %d letters"), *Which, Most,
			       RowWidth, Letters);
		}
	}
	FKeyEar Ear;
};

class FCreateWalk final : public FCreate
{
	using FCreate::FCreate;

	bool Act() override
	{
		switch (Stage++)
		{
		case 0:
			// Let the waiting character reach the ground.
			Wait(1);
			return false;
		case 1:
			Nobody();
			Before = Hero->CaptureRecord();
			Spot = Hero->GetActorLocation();
			Shows(TEXT("Name your character"), TEXT("1 / 5"));
			Press({EKeys::Enter});
			Look(TEXT("1-NameRefused"));
			return false;
		case 2:
			Write(Longest);
			Look(TEXT("2-Name"));
			return false;
		case 3:
			Test.TestEqual(TEXT("The longest name"), Typed(), Longest);
			Press({EKeys::Enter});
			Look(TEXT("3-Class"));
			return false;
		case 4:
			Shows(TEXT("Choose a class"), TEXT("2 / 5"));
			Test.TestTrue(TEXT("Fighter is the only class"), Page().Rows == TArray<FString>{TEXT("Fighter")});
			Press({EKeys::Down, EKeys::Up, EKeys::Enter});
			Look(TEXT("4-Attributes"));
			return false;
		case 5:
			Shows(TEXT("Spend your points"), TEXT("3 / 5"));
			Test.TestTrue(TEXT("Three attributes"),
			              Page().Rows ==
			                  TArray<FString>{TEXT("Strength"), TEXT("Vigour"), TEXT("Endurance")});
			Test.TestTrue(TEXT("What a point adds"),
			              Page().Details == TArray<FString>{TEXT("Each point: +3 quick, +1 power damage"),
			                                                TEXT("Each point: +10 maximum health"),
			                                                TEXT("Each point: +10 maximum stamina")});
			Points({0, 0, 0});
			Results(TEXT("100"), TEXT("100"), TEXT("20 quick, 45 power damage"));
			Press({EKeys::Left, EKeys::Enter});
			Look(TEXT("5-AttributesRefused"));
			return false;
		case 6:
			Shows(TEXT("Spend your points"), TEXT("3 / 5"));
			Test.TestTrue(TEXT("Both points must be spent"), Details().Refusal.Contains(TEXT("2 points")));
			Press({EKeys::Right});
			return false;
		case 7:
			Points({1, 0, 0});
			Results(TEXT("100"), TEXT("100"), TEXT("23 quick, 46 power damage"));
			Test.TestTrue(TEXT("The reason has gone"), Details().Refusal.IsEmpty());
			Press({EKeys::Enter});
			return false;
		case 8:
			Test.TestTrue(TEXT("One is not enough"), Details().Refusal.Contains(TEXT("1 point ")));
			Press({EKeys::Down, EKeys::Down, EKeys::Right, EKeys::Right});
			return false;
		case 9:
			Points({1, 0, 1});
			Results(TEXT("100"), TEXT("110"), TEXT("23 quick, 46 power damage"));
			Press({EKeys::Left, EKeys::Up, EKeys::Left, EKeys::Right});
			Look(TEXT("6-AttributesSpent"));
			return false;
		case 10:
			Points({1, 1, 0});
			Results(TEXT("110"), TEXT("100"), TEXT("23 quick, 46 power damage"));
			// E goes on here, because nothing is being typed.
			Press({EKeys::E});
			Look(TEXT("7-GlovesWalnut"));
			return false;
		case 11:
			Shows(TEXT("Choose your gloves"), TEXT("4 / 5"));
			Test.TestTrue(TEXT("Three colours"),
			              Page().Rows ==
			                  TArray<FString>{TEXT("Walnut brown"), TEXT("Iron black"), TEXT("Moss green")});
			Test.TestEqual(TEXT("The first is the default"), Page().Selected, 0);
			Test.TestTrue(TEXT("The gloves are on show"), ShowsHands() && ShowsLamp());
			Press({EKeys::Up, EKeys::Down});
			Look(TEXT("7-GlovesIronBlack"));
			return false;
		case 12:
			Test.TestEqual(TEXT("Iron black"), Page().Selected, 1);
			Press({EKeys::Down, EKeys::Down});
			Look(TEXT("7-GlovesMoss"));
			return false;
		case 13:
			Test.TestEqual(TEXT("The last"), Page().Selected, 2);
			Press({EKeys::E});
			Look(TEXT("8-Summary"));
			return false;
		case 14:
			Summary(Longest);
			Test.TestFalse(TEXT("The gloves are put away"), ShowsHands() || ShowsLamp());
			Press({EKeys::Escape});
			return false;
		case 15:
			Shows(TEXT("Choose your gloves"), TEXT("4 / 5"));
			Test.TestEqual(TEXT("The colour is kept"), Page().Selected, 2);
			Test.TestTrue(TEXT("And shown again"), ShowsHands());
			Press({EKeys::Escape});
			return false;
		case 16:
			Test.TestFalse(TEXT("Going back puts them away"), ShowsHands() || ShowsLamp());
			return false;
		case 17:
			Shows(TEXT("Spend your points"), TEXT("3 / 5"));
			Points({1, 1, 0});
			Press({EKeys::Escape, EKeys::Escape});
			// Keys for play, held down.
			SendVaultKey(Player, EKeys::W, true);
			SendVaultKey(Player, EKeys::LeftShift, true);
			Hero->ReceiveImpact(40);
			Hero->Hurt(1000);
			Wait(1);
			return false;
		case 18:
			SendVaultKey(Player, EKeys::W, false);
			SendVaultKey(Player, EKeys::LeftShift, false);
			Shows(TEXT("Name your character"), TEXT("1 / 5"));
			Test.TestEqual(TEXT("The name is kept"), Typed(), Longest);
			Test.TestTrue(TEXT("The waiting character is unchanged"), Hero->CaptureRecord() == Before);
			Test.TestTrue(TEXT("They have not moved"), Hero->GetActorLocation().Equals(Spot, .1));
			Nobody();
			Erase(18);
			Write(TEXT(" Eve Quill "));
			Press({EKeys::Enter, EKeys::Enter});
			return false;
		case 19:
			Shows(TEXT("Spend your points"), TEXT("3 / 5"));
			Points({1, 1, 0});
			Press({EKeys::Enter, EKeys::Enter});
			return false;
		case 20:
			Summary(TEXT("Eve Quill"));
			Nobody();
			Type(EKeys::Enter);
			Type(EKeys::E);
			Type(EKeys::Enter);
			Press({EKeys::Enter, EKeys::Enter});
			return false;
		default:
			Begun();
			return true;
		}
	}
	void Points(std::initializer_list<int32> Expected) const
	{
		TArray<FString> Values;
		for (const int32 Value : Expected)
			Values.Add(FString::FromInt(Value));
		Test.TestEqual(*FString::Printf(TEXT("Points at stage %d"), Stage),
		               FString::Join(Details().Values, TEXT(" ")), FString::Join(Values, TEXT(" ")));
	}
	void Results(const TCHAR* Health, const TCHAR* Stamina, const TCHAR* Sword) const
	{
		Test.TestEqual(TEXT("Health"), Fact(TEXT("Health")), FString(Health));
		Test.TestEqual(TEXT("Stamina"), Fact(TEXT("Stamina")), FString(Stamina));
		Test.TestEqual(TEXT("Iron sword"), Fact(TEXT("Iron sword")), FString(Sword));
	}
	void Summary(const FString& Name) const
	{
		Shows(TEXT("Ready to begin?"), TEXT("5 / 5"));
		Test.TestEqual(TEXT("The name, trimmed"), Fact(TEXT("Name")), Name);
		Test.TestEqual(TEXT("The class"), Fact(TEXT("Class")), FString(TEXT("Fighter")));
		Test.TestTrue(TEXT("The points"), Fact(TEXT("Strength")) == TEXT("1") &&
		                                      Fact(TEXT("Vigour")) == TEXT("1") &&
		                                      Fact(TEXT("Endurance")) == TEXT("0"));
		Test.TestEqual(TEXT("The gloves"), Fact(TEXT("Gloves")), FString(TEXT("Moss green")));
		Results(TEXT("110"), TEXT("100"), TEXT("23 quick, 46 power damage"));
		Test.TestEqual(TEXT("The purse"), Fact(TEXT("Purse")), FString(TEXT("10 marks")));
	}
	void Begun() const
	{
		SavedAt(TEXT("The game saves at once"), TEXT("Hollowmere.Arrival"));
		StandsAt({-4000, 0, 300}, 0);
		Test.TestEqual(TEXT("There is one character"), Files(TEXT("*.save")).Num(), 1);
		Test.TestTrue(TEXT("There is no backup, so they were saved once"), Files(TEXT("*.backup")).IsEmpty());
		Test.TestFalse(TEXT("No menu is open"), Hero->HasMenu());
		Test.TestFalse(TEXT("The player can move and look"),
		               Player->IsMoveInputIgnored() || Player->IsLookInputIgnored() || World->IsPaused());
		const auto Record = Hero->CaptureRecord();
		Test.TestTrue(TEXT("The name and the class's ID are saved"),
		              Record.Name.Equals(TEXT("Eve Quill")) && Record.Class == TEXT("Fighter"));
		Test.TestTrue(TEXT("So are the points"), Record.Attributes == FVaultAttributes{1, 1, 0});
		Test.TestEqual(TEXT("And the gloves"), Record.GloveColour, FName(TEXT("Moss")));
		Test.TestTrue(TEXT("They start at full health and stamina"),
		              Record.Health == 110 && Record.Stamina == 100);
		Test.TestTrue(TEXT("With 10 marks and nothing else"), Record.Pack.Marks == 10 &&
		                                                          Record.Pack.Owned.IsEmpty() &&
		                                                          Record.Experience.Pending == 0);
		Test.TestTrue(TEXT("Bryn has a lesson for them"),
		              HUD().ArrivalObjective().Contains(TEXT("Speak to the blacksmith")));
	}

	// The widest letter in the font.
	const FString Longest = FString::ChrN(18, TEXT('Ѹ'));
	FVaultCharacterRecord Before;
	FVector Spot = FVector::ZeroVector;
};
// Launched with nobody to play. Out of character creation at each step, then through it twice.
class FCreateRoute final : public FCreate
{
	using FCreate::FCreate;

	bool Act() override
	{
		switch (Stage++)
		{
		case 0:
			AtTitle();
			// Hold the key that chooses New character. Windows repeats its letter.
			SendVaultViewportKey(Player, EKeys::E, IE_Pressed);
			SendVaultCharacter(Player, TEXT('e'));
			return false;
		case 1:
			Shows(TEXT("Name your character"), TEXT("1 / 5"));
			for (int32 Index = 0; Index < 5; ++Index)
			{
				SendVaultViewportKey(Player, EKeys::E, IE_Repeat);
				// The letter depends on the keyboard layout.
				SendVaultCharacter(Player, Index % 2 ? TEXT('у') : TEXT('e'));
			}
			Test.TestEqual(TEXT("The key that opened the page types nothing"), Typed(), FString());
			SendVaultViewportKey(Player, EKeys::E, IE_Released);
			return false;
		case 2:
			Write(TEXT("Eve"));
			Test.TestEqual(TEXT("Once let go, it types"), Typed(), FString(TEXT("Eve")));
			// A quick typist presses the next key before letting go of E.
			SendVaultViewportKey(Player, EKeys::E, IE_Pressed);
			SendVaultCharacter(Player, TEXT('e'));
			return false;
		case 3:
			SendVaultCharacter(Player, TEXT('r'));
			SendVaultViewportKey(Player, EKeys::E, IE_Released);
			Test.TestEqual(TEXT("Letters may overlap E"), Typed(), FString(TEXT("Eveer")));
			Press({EKeys::Escape});
			return false;
		case 4:
			BackOut();
			return false;
		case 5:
			Clean();
			Press({EKeys::Enter, EKeys::Escape, EKeys::Escape});
			return false;
		case 6:
			BackOut();
			return false;
		case 7:
			Clean();
			Press({EKeys::Enter, EKeys::Enter, EKeys::Right, EKeys::Escape, EKeys::Escape, EKeys::Escape});
			return false;
		case 8:
			BackOut();
			return false;
		case 9:
			Clean();
			Press({EKeys::Enter, EKeys::Enter});
			return false;
		case 10:
			Test.TestEqual(TEXT("The points are clean too"), FString::Join(Details().Values, TEXT(" ")),
			               FString(TEXT("0 0 0")));
			Press({EKeys::Right, EKeys::Right, EKeys::Enter, EKeys::Down});
			return false;
		case 11:
			Test.TestEqual(TEXT("Other gloves are chosen"), Selected(), FString(TEXT("Iron black")));
			Press({EKeys::Escape, EKeys::Escape, EKeys::Escape, EKeys::Escape});
			return false;
		case 12:
			BackOut();
			return false;
		case 13:
			Clean();
			Press({EKeys::Enter, EKeys::Enter, EKeys::Right, EKeys::Right, EKeys::Enter});
			return false;
		case 14:
			Test.TestEqual(TEXT("The gloves are clean too"), Selected(), FString(TEXT("Walnut brown")));
			Press({EKeys::Enter});
			return false;
		case 15:
			Shows(TEXT("Ready to begin?"), TEXT("5 / 5"));
			Press({EKeys::Escape, EKeys::Escape, EKeys::Escape, EKeys::Escape, EKeys::Escape});
			return false;
		case 16:
			BackOut();
			return false;
		case 17:
			// A file where the save folder should be, so that the first save fails.
			IFileManager::Get().DeleteDirectory(*Store.Directory());
			Test.TestTrue(TEXT("Block the save folder"),
			              FFileHelper::SaveStringToFile(TEXT("In the way"), *Store.Directory()));
			Create(TEXT("Eve Quill"));
			// Confirm the summary again.
			Press({EKeys::Enter, EKeys::E});
			return false;
		case 18:
			Test.TestEqual(TEXT("The character plays on"), LastPlace(), VaultSaved::TitleArrival);
			Test.TestFalse(TEXT("No menu is open"), Hero->HasMenu());
			Test.TestEqual(TEXT("The player is told"), HUD().CombatPrompt(),
			               FString(TEXT("The game could not be saved")));
			Test.TestTrue(TEXT("Clear the save folder"), IFileManager::Get().Delete(*Store.Directory()));
			// Longer than the game waits between attempts.
			Wait(11);
			return false;
		case 19:
			Playing(TEXT("The save is written later"), VaultSaved::TitleArrival);
			Test.TestEqual(TEXT("There is one character"), Files(TEXT("*.save")).Num(), 1);
			First = LastId();
			LeaveByKeys();
			return false;
		case 20:
			AtTitle();
			Named();
			Choose(TEXT("New character"));
			return false;
		case 21:
			Create(TEXT("Eve Quill"));
			return false;
		case 22:
			Playing(TEXT("The second starts"), VaultSaved::TitleArrival);
			Test.TestNotEqual(TEXT("They are someone else"), LastId(), First);
			LeaveByKeys();
			return false;
		case 23:
			AtTitle();
			Named();
			Choose(TEXT("Load"));
			return false;
		case 24:
			Shows(TEXT("Load a character"));
			Test.TestTrue(TEXT("Both are listed"),
			              Page().Rows == TArray<FString>{TEXT("Eve Quill"), TEXT("Eve Quill")});
			Add(TEXT("Wilhelmina Frances"), 2);
			Test.TestTrue(TEXT("Record the widest"),
			              Store.SetLastPlayed(Add(FString::ChrN(18, TEXT('Ѹ')), 1)));
			Reload();
			return false;
		case 25:
			Wait(bCapture ? 8 : .1);
			return false;
		case 26:
			Test.TestEqual(TEXT("The widest name is offered"), Selected(),
			               TEXT("Continue / ") + FString::ChrN(18, TEXT('Ѹ')));
			Look(TEXT("9-Continue"));
			return false;
		case 27:
			Choose(TEXT("Load"));
			return false;
		case 28:
			Test.TestEqual(TEXT("Four are listed"), Page().Rows.Num(), 4);
			Look(TEXT("10-Load"));
			return false;
		default:
			return true;
		}
	}
	// Back at the title with nothing written, then in again.
	void BackOut()
	{
		AtTitle();
		Test.TestEqual(TEXT("On the same row"), Selected(), FString(TEXT("New character")));
		Nobody();
		Test.TestFalse(TEXT("No gloves are left on show"), ShowsHands() || ShowsLamp());
		Press({EKeys::Enter});
	}
	void Clean() const
	{
		Shows(TEXT("Name your character"), TEXT("1 / 5"));
		Test.TestEqual(TEXT("The page is clean"), Typed(), FString());
		Write(TEXT("Bo"));
	}
	void Named() const
	{
		Test.TestEqual(TEXT("Continue names them"), Selected(), FString(TEXT("Continue / Eve Quill")));
		Test.TestTrue(TEXT("And their class"), Detail(0).StartsWith(TEXT("Level 1 Fighter, played")));
	}
	FGuid First;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCreateNameTest, "HollowVault.CreateName",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCreateNameTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FCreateName(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCreateWalkTest, "HollowVault.CreateWalk",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCreateWalkTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FCreateWalk(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCreateRouteTest, "HollowVault.CreateRoute",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCreateRouteTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FCreateRoute(*this));
	return true;
}
#endif
