#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "VaultSavedGame.h"
#include "UnrealClient.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"

namespace VaultSaved
{
inline const FName TitleFlask(TEXT("Barrow.Camp.Flask"));
inline const FName TitleArrival(TEXT("Hollowmere.Arrival"));
inline const FName TitleArch(TEXT("Hollowmere.SunArch"));

inline FDateTime TitleDay(int32 Day)
{
	return FDateTime(2026, 12, Day, 12, 30);
}

// These start without -StandardFighter, so the title screen opens as it does for a player.
class FTitleWalk : public FSavedGame
{
public:
	using FSavedGame::FSavedGame;

protected:
	virtual bool Walk() = 0;
	bool Step() override
	{
		// The game sees one press of a key each frame.
		if (!Keys.IsEmpty())
		{
			Type(Keys[0]);
			Keys.RemoveAt(0);
			return false;
		}
		if (bLeaving)
		{
			bLeaving = false;
			Leave();
			return false;
		}
		if (Shot.IsEmpty())
			return Walk();
		// Save what is on screen before the next stage changes it. Anything that has just appeared needs a
		// few frames to sharpen.
		if (!bSettled)
		{
			bSettled = true;
			// World time stands still while the game is paused.
			if (!World->IsPaused())
				Wait(.5);
			return false;
		}
		bSettled = false;
		Photograph(ShotGroup, Shot);
		Shot.Reset();
		return false;
	}
	// Photograph the page that the keys pressed so far lead to.
	void Look(const TCHAR* Group, const TCHAR* Name)
	{
		ShotGroup = Group;
		Shot = Name;
	}
	void Strike(FKey Key) const
	{
		SendVaultViewportKey(Player, Key, IE_Pressed);
		SendVaultViewportKey(Player, Key, IE_Released);
	}
	// Press a key as Windows reports it, which includes the character that some keys make.
	void Type(FKey Key) const
	{
		Strike(Key);
		if (Key == EKeys::Enter)
			SendVaultCharacter(Player, 13);
		else if (Key == EKeys::Escape)
			SendVaultCharacter(Player, 27);
		else if (Key == EKeys::BackSpace)
			SendVaultCharacter(Player, 8);
		else if (Key == EKeys::E)
			SendVaultCharacter(Player, TEXT('e'));
	}
	// Type text with the keys that make it, where a key has a plain name.
	void Write(const FString& Text) const
	{
		for (const TCHAR Letter : Text)
		{
			const FKey Key =
			    Letter == TEXT(' ') ? EKeys::SpaceBar : FKey(*FString::Chr(FChar::ToUpper(Letter)));
			if (Key.IsValid())
				Strike(Key);
			SendVaultCharacter(Player, Letter);
		}
	}
	// From the first step of character creation to the world, with both points in Strength and the first
	// gloves.
	void Create(const FString& Name)
	{
		Shows(TEXT("Name your character"));
		Write(Name);
		Press({EKeys::Enter, EKeys::Enter, EKeys::Right, EKeys::Right, EKeys::Enter, EKeys::Enter,
		       EKeys::Enter});
	}
	void Press(std::initializer_list<FKey> More)
	{
		Keys.Append(More);
	}
	FVaultPage Page() const
	{
		return HUD().MenuPage();
	}
	FString Selected() const
	{
		const auto Now = Page();
		return Now.Rows.IsValidIndex(Now.Selected) ? Now.Rows[Now.Selected] : FString();
	}
	FString Detail(int32 Row) const
	{
		const auto Now = Page();
		return Now.Details.IsValidIndex(Row) ? Now.Details[Row] : FString();
	}
	// Go to the row whose text or detail contains these words, then confirm it.
	void Choose(const TCHAR* Words, FKey With = EKeys::Enter)
	{
		const auto Now = Page();
		for (int32 Row = 0; Row < Now.Rows.Num(); ++Row)
			if (Now.Rows[Row].Contains(Words) || Detail(Row).Contains(Words))
			{
				const int32 Way = Row < Now.Selected ? -1 : 1;
				for (int32 At = Now.Selected; At != Row; At += Way)
					if (!Now.Unavailable.Contains(At + Way))
						Keys.Add(Way < 0 ? EKeys::Up : EKeys::Down);
				Keys.Add(With);
				return;
			}
		Test.AddError(FString::Printf(TEXT("No row says %s"), Words));
	}
	void Shows(const TCHAR* Title) const
	{
		Test.TestEqual(*FString::Printf(TEXT("The page at stage %d"), Stage), Page().Title, FString(Title));
	}
	void AtTitle() const
	{
		Shows(TEXT("The Hollow Vault"));
		Test.TestTrue(TEXT("It is the title screen"), Page().Kind == EVaultPage::Title);
		Test.TestTrue(TEXT("Nobody is being played"), LastPlace().IsNone());
		Test.TestFalse(TEXT("The world is not paused"), World->IsPaused());
	}
	void Playing(const TCHAR* What, FName Place) const
	{
		SavedAt(What, Place);
		Test.TestFalse(TEXT("No menu is open"), Hero->HasMenu());
		Test.TestFalse(TEXT("The player can move and look"),
		               Player->IsMoveInputIgnored() || Player->IsLookInputIgnored() || World->IsPaused());
	}
	// Save what is on screen as, for example, Title1440-Main.png. The name can hold no folder.
	void Photograph(const TCHAR* Group, const FString& Name)
	{
		FIntPoint Size(0, 0);
		if (const auto* Viewport = World->GetGameViewport(); Viewport && Viewport->Viewport)
			Size = Viewport->Viewport->GetSizeXY();
		FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("%s%d-%s.png"), Group, Size.Y, *Name),
		                                      false, false);
		if (!World->IsPaused())
			Wait(1);
	}
	// Quit to the title as a player does.
	void LeaveByKeys()
	{
		Press({EKeys::Escape, EKeys::Q, EKeys::Q});
		LeaveNext();
	}
	// The keys pressed so far leave this world.
	void LeaveNext()
	{
		bLeaving = true;
	}
	bool ShowsHands() const
	{
		const auto* Left = FindObjectFast<UStaticMeshComponent>(Hero, TEXT("Reach"));
		const auto* Right = FindObjectFast<UStaticMeshComponent>(Hero, TEXT("Grip"));
		return Left && Right && Left->IsVisible() && Right->IsVisible();
	}
	// Character creation lights the gloves that it holds up. Play never does.
	bool ShowsLamp() const
	{
		const auto* Lamp = FindObjectFast<UPointLightComponent>(Hero, TEXT("GloveLamp"));
		return Lamp && Lamp->IsVisible();
	}
	FVaultSnapshot Someone(const FString& Name, int32 Marks, const TCHAR* Place = TEXT("the sun arch")) const
	{
		FVaultSnapshot It;
		It.ReturnPointId = TitleArch;
		It.ReturnPointName = Place;
		It.ReturnPoint = {-1350, 0, 392};
		It.Character.Name = Name;
		It.Character.Class = TEXT("Fighter");
		It.Character.Pack.Marks = Marks;
		return It;
	}
	FGuid Add(const FString& Name, int32 Day, int32 Marks = 10,
	          const TCHAR* Place = TEXT("the sun arch")) const
	{
		const FGuid Id = FGuid::NewGuid();
		Test.TestTrue(
		    TEXT("Add a character"),
		    FFileHelper::SaveArrayToFile(VaultSave::Encode(Someone(Name, Marks, Place), TitleDay(Day)),
		                                 *Store.CurrentPath(Id)));
		return Id;
	}
	void Date(const FGuid& Id, int32 Day) const
	{
		Test.TestTrue(TEXT("Date a file"),
		              IFileManager::Get().SetTimeStamp(*Store.CurrentPath(Id), TitleDay(Day)));
	}
	bool Exists(const FGuid& Id) const
	{
		return Store.Read(Id).Status != EVaultSaveStatus::None;
	}
	int32 Marks() const
	{
		return Hero->CaptureRecord().Pack.Marks;
	}

private:
	TArray<FKey> Keys;
	bool bLeaving = false;
	const TCHAR* ShotGroup = TEXT("");
	FString Shot;
	bool bSettled = false;
};
} // namespace VaultSaved
#endif
