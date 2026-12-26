#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "CoreMinimal.h"

class FAutomationTestBase;
namespace VaultWalk
{
namespace VillageAim
{
inline const FVector MaterialsCounter{-1630, 350, 398};
inline const FVector Anvil{-2120, 280, 390};
inline const FVector LeatherBench{-2290, 350, 392};
inline const FVector Halvar{-2700, -1340, 437};
inline const FVector BronzePan{-2700, -1240, 394};
} // namespace VillageAim

enum class EStep
{
	Pan,
	Segment,
	X,
	ForwardToX,
	ForwardToY,
	Record,
	JumpAtX,
	Y,
	Wait,
	ShutIntake,
	Use,
	Prompt,
	Portrait,
	ViewRestored,
	View,
	AimRight,
	Hand,
	OffHand,
	Body,
	SelectItem,
	MenuRow,
	ChooseRow,
	// Turn to the merchant's goods with "Buy", or to the pack with "Sell".
	Side,
	MissingRow,
	Appraisal,
	Purse,
	ItemCategory,
	MissingItem,
	NoDraught,
	ExhaustOnBridge,
	WatchSeal,
	SealGap,
	Capture,
	Blocked,
	Across,
	Camp,
	Damage,
	Blade,
	Pack,
	Enter,
	Tonic,
	Drank,
	CheckPack,
	NextItem,
	Draw,
	RaiseShield,
	Guard,
	EarlySwing,
	BlockedHit,
	Power,
	Release,
	Hit,
	Sprint,
	Walk,
	Spent,
	RecordLandingHealth,
	Restored,
	Speaker,
	Clue,
	Dismiss,
	ReadJournal,
	Pause,
	IntroControls,
	CompactControls,
	Objective,
	GateBlocked,
	BarBlocked,
	Turn,
	EyeHeight,
	Progress,
	RememberLevel,
	LevelNotice,
	HealthChoice,
	StaminaChoice,
	Maxima,
	FullHealth,
	FullStamina,
	FixtureWound,
	AimAt,
	HealthAtCover,
	Exposed,
	EarlySeedGuard,
	BlockSeed,
	WispFallen,
	TonicDoses,
	Doses,
	DrinkDraught,
	DrankDraught,
	BankedDraught,
	RememberHealth,
	StillSafe,
	Sidestep,
	StopSidestep,
	Fight,
	BridgeParty,
	ReadText,
	AwaitRetry,
	PanTo
};
struct FStep
{
	EStep Action;
	double Value = 0;
	const TCHAR* Text = TEXT("");
	FVector Target = FVector::ZeroVector;
	const TCHAR* BeginTake = nullptr;
};
// Check the words on a page. A miss fails the test but the walk goes on, so one run lists every line that a
// rewrite changed.
void ReadWords(FAutomationTestBase& Test, const FString& Body, const FString& Words);
// Whether anything but the words has gone wrong. The rest of a walk depends on it.
bool IsLost(const FAutomationTestBase& Test);
// Steps must outlive the latent command (use static storage).
void QueueSteps(FAutomationTestBase& Test, TConstArrayView<FStep> Steps);
// From camp, take the free tonic and draw the iron sword, solve the mural and defeat the hound.
void QueueCisternWithSupplies(FAutomationTestBase& Test);
// From Hollowmere through the hound to the middle of the Tollhouse entrance aisle, facing +X.
void QueueTollhouse(FAutomationTestBase& Test);
} // namespace VaultWalk
#endif
