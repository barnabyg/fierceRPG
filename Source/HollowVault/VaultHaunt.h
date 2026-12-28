#pragma once
#include "CoreMinimal.h"

class AVaultCharacter;

// How a ghost behaves: the servants' shades and Orm. It floats through furniture but never out of its room.
// It goes for any lamp that burns there and puts it out, and rushes at whoever comes close. Its owner draws
// it.
struct FVaultHaunt
{
	enum class EPhase
	{
		Wait,
		Wake,
		Drift,
		Snuff,
		Warn,
		Rush,
		Recover,
		Moan,
		Return,
		// Beaten.
		Over
	};
	// Set these before play.
	FBox Room = FBox(ForceInit);
	FVector Home = FVector::ZeroVector;
	double Yaw = 0;
	int32 Damage = 14;
	float SnuffTime = 2.2f;
	// Orm alone. He can put out every lamp at once, and rushes twice when he is half beaten.
	bool bMaster = false;
	TFunction<void(const TCHAR* Name)> Sound;
	TFunction<void()> OnMoaned;

	static constexpr float WarnTime = .95f, SecondWarnTime = .6f, RushTime = .5f, RushSpeed = 700,
	                       MoanTime = 1.8f, RecoverTime = 1.2f;
	EPhase Phase = EPhase::Wait;
	float Age = 0;
	bool bHalfBeaten = false;

	// How far through its warning it is, from 0 to 1, and 0 at any other time.
	float Warning() const;
	void Enter(EPhase Next);
	void Advance(AActor& Self, AVaultCharacter& Hero, float Delta);
	// It was struck and lives. True when the blow stopped an attack that it was winding up.
	bool Struck(int32 Stagger);
	void Restore(AActor& Self, bool bAlive);

private:
	void Float(AActor& Self, const FVector& Direction, double Distance) const;
	static void Face(AActor& Self, const FVector& Direction, float Delta, float Rate);
	float WarnLength = WarnTime, RestLength = RecoverTime;
	// How long it prefers whoever struck it to the lamps, and how long until it can moan again.
	float Grudge = 0, NextMoan = 0;
	bool bConnected = false, bSecond = false, bMoaned = false;
	FVector Run = FVector::ZeroVector;
};
