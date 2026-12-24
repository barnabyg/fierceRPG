#include "VaultName.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "EngineFontServices.h"
#include "Fonts/FontCache.h"
#include "Internationalization/BreakIterator.h"
#include "Internationalization/IBreakIterator.h"

namespace
{
// Accents that join the letter before them. The font has no others.
bool IsAccent(TCHAR Character)
{
	return (Character >= 0x300 && Character <= 0x36f) || (Character >= 0x483 && Character <= 0x489);
}
bool IsSpace(TCHAR Character)
{
	return Character == TEXT(' ') || Character == 0xa0 || (Character >= 0x2000 && Character <= 0x200a);
}
// The font has glyphs for some characters that show nothing or stand for something missing.
bool IsUnseen(TCHAR Character)
{
	return Character < TEXT(' ') || (Character >= 0x7f && Character <= 0x9f) || Character == 0xad ||
	       (Character >= 0x200b && Character <= 0x200f) || (Character >= 0x2028 && Character <= 0x202e) ||
	       (Character >= 0x2060 && Character <= 0x206f) || (Character >= 0xe000 && Character <= 0xf8ff) ||
	       Character == 0xfeff || Character >= 0xfff0;
}
// Only the game's own font counts, because the fallback fonts can differ in the packaged game. It has nothing
// beyond the first 65,536 characters, so half of a surrogate pair is never drawable.
bool CanDraw(TCHAR Character)
{
	const auto Fonts = FEngineFontServices::Get().GetFontCache();
	const FSlateFontInfo Face(UEngine::GetMediumFont(), 10, TEXT("Regular"));
	return !Fonts || Fonts->CanLoadCodepoint(Fonts->GetDefaultFontData(Face), Character);
}
} // namespace

int32 VaultName::Length(const FString& Name)
{
	const auto Letters = FBreakIterator::CreateCharacterBoundaryIterator();
	Letters->SetString(Name);
	int32 Count = 0;
	while (Letters->MoveToNext() != INDEX_NONE)
		++Count;
	return Count;
}
void VaultName::Add(FString& Name, TCHAR Character)
{
	if (IsUnseen(Character))
		return;
	const bool bStarts = Name.IsEmpty() || Name.EndsWith(TEXT(" "));
	if (IsSpace(Character))
	{
		if (bStarts)
			return;
		Character = TEXT(' ');
	}
	// An accent needs a letter. Two are enough for any the font can draw, and keep the save small.
	else if (IsAccent(Character) && (bStarts || (IsAccent(Name[Name.Len() - 1]) && Name.Len() > 1 &&
	                                             IsAccent(Name[Name.Len() - 2]))))
		return;
	else if (!CanDraw(Character))
		return;
	const FString Longer = Name + Character;
	if (Length(Longer) <= Longest)
		Name = Longer;
}
void VaultName::Erase(FString& Name)
{
	const auto Letters = FBreakIterator::CreateCharacterBoundaryIterator();
	Letters->SetString(Name);
	Letters->ResetToEnd();
	Name.LeftInline(FMath::Max(0, Letters->MoveToPrevious()));
}
FString VaultName::Finish(const FString& Name)
{
	return Name.TrimStartAndEnd();
}
FString VaultName::Shown(const FString& Name)
{
	return Finish(Name).IsEmpty() ? TEXT("Unnamed character") : Name;
}
