#pragma once
#include "CoreMinimal.h"
#include "VaultSnapshot.h"
#include "Misc/CommandLine.h"

enum class EVaultSaveStatus : uint8
{
	Loaded,
	// The current file was missing or damaged, so this is the previous good save.
	Recovered,
	None,
	Damaged,
	// The file is there but could not be read, perhaps because another program has it open. It may be good.
	Unread,
	// Written by a later version of the game. Leave it alone.
	TooNew
};

// What a list of characters shows. It comes first in the file, so the world need not be decoded.
struct FVaultSaveHeader
{
	FString Name;
	FName Class;
	int32 Level = 1;
	FString Place;
	// UTC.
	FDateTime Played = FDateTime(0);

	bool operator==(const FVaultSaveHeader& Other) const;
};

// The file format. See docs/persistence.md before changing it.
namespace VaultSave
{
inline constexpr uint32 Version = 1;

// While automation tests run, or the command line asks for them. The world can load before they start.
bool IsAutomated(const TCHAR* CommandLine = FCommandLine::Get(), bool bTesting = GIsAutomationTesting);
// The folder that -SaveDir= names, or else one under the player's local app data. While automation tests run,
// or the command line asks for them, it is a folder of this launch's own under the project's Saved instead.
FString Directory(const TCHAR* CommandLine = FCommandLine::Get(), bool bTesting = GIsAutomationTesting);
// Writes what it is given. Decode is what rejects values that make no sense.
TArray<uint8> Encode(const FVaultSnapshot& Snapshot, FDateTime Played);
// Loaded, Damaged or TooNew. The snapshot and header change only when the file is good.
EVaultSaveStatus Decode(TConstArrayView<uint8> File, FVaultSnapshot& Snapshot);
EVaultSaveStatus DecodeHeader(TConstArrayView<uint8> File, FVaultSaveHeader& Header);
} // namespace VaultSave

struct FVaultLoad
{
	EVaultSaveStatus Status = EVaultSaveStatus::None;
	// Set only when the status is Loaded or Recovered.
	FVaultSnapshot Snapshot;
	// When it was saved, in UTC.
	FDateTime Played = FDateTime(0);
	FGuid Id;
	// Whether they are recorded as the last character played. Only ReadLatest sets it.
	bool bRecorded = false;
};

// One line in a list of characters.
struct FVaultSaveEntry
{
	// Names may be the same or empty, so only the ID tells characters apart.
	FGuid Id;
	EVaultSaveStatus Status = EVaultSaveStatus::None;
	// Unless the status is Loaded or Recovered, only the time is set, and it comes from the disk.
	FVaultSaveHeader Header;
};

// One file per character, named by an ID that says nothing about them, with the previous good save
// beside it.
class FVaultSaveStore
{
public:
	explicit FVaultSaveStore(FString InDirectory = VaultSave::Directory());
	virtual ~FVaultSaveStore() = default;

	// False leaves an earlier save readable. It means that the disk refused, the snapshot could not be
	// loaded again, or the character has a save from a later version.
	[[nodiscard]] bool Write(const FGuid& Id, const FVaultSnapshot& Snapshot);
	// Never changes the files, even when they are damaged. Tries for a moment if another program has one
	// open.
	FVaultLoad Read(const FGuid& Id) const;

	// Every character with a save or backup, good or not. ReadLatest carries on with the first, and the
	// others follow by time, latest first. This checks the files for damage but does not decode the world,
	// so Read may still refuse a save listed as good.
	TArray<FVaultSaveEntry> List() const;
	// Removes all of a character's files, whatever their state. False means that some may be left. The
	// character is then still listed, perhaps without a backup, and can be deleted again.
	// Never delete the character being played, because their next autosave would bring them back.
	[[nodiscard]] bool Delete(const FGuid& Id);

	// The character to carry on with, whether or not their save can be opened. That is the one recorded as
	// played last. Without a good record it is the one with the latest time, which a wrong clock can mislead.
	FVaultLoad ReadLatest() const;
	// Do this once a new character has a save. False may leave the record naming someone else.
	[[nodiscard]] bool SetLastPlayed(const FGuid& Id);

	FString LastPlayedPath() const;
	const FString& Directory() const;
	FString CurrentPath(const FGuid& Id) const;
	FString BackupPath(const FGuid& Id) const;

protected:
	// The steps of a write. Tests interrupt them.
	virtual bool Put(const FString& Path, TConstArrayView<uint8> Bytes);
	virtual bool Remove(const FString& Path);
	virtual bool Rename(const FString& To, const FString& From);

private:
	FString FreshPath(const FGuid& Id) const;

	FString Folder;
};
