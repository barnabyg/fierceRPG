#include "VaultHaunt.h"
#include "VaultCharacter.h"
#include "VaultHouseLamp.h"
#include "VaultInventory.h"
#include "Engine/World.h"
#include "EngineUtils.h"

float FVaultHaunt::Warning() const
{
	return Phase == EPhase::Warn ? FMath::Clamp(Age / WarnLength, 0.f, 1.f) : 0;
}
void FVaultHaunt::Enter(EPhase Next)
{
	Phase = Next;
	Age = 0;
	switch (Next)
	{
	case EPhase::Wake:
	case EPhase::Warn:
		Sound(TEXT("Wail"));
		break;
	case EPhase::Snuff:
		Sound(TEXT("Breathe"));
		break;
	case EPhase::Rush:
		bConnected = false;
		Sound(TEXT("Rush"));
		break;
	case EPhase::Moan:
		Sound(TEXT("Moan"));
		break;
	default:
		break;
	}
}
void FVaultHaunt::Float(AActor& Self, const FVector& Direction, double Distance) const
{
	FVector To = Self.GetActorLocation() + Direction * Distance;
	constexpr double Margin = 48;
	To.X = FMath::Clamp(To.X, Room.Min.X + Margin, Room.Max.X - Margin);
	To.Y = FMath::Clamp(To.Y, Room.Min.Y + Margin, Room.Max.Y - Margin);
	Self.SetActorLocation(To);
}
void FVaultHaunt::Face(AActor& Self, const FVector& Direction, float Delta, float Rate)
{
	if (!Direction.IsNearlyZero(1))
		Self.SetActorRotation(
		    FMath::RInterpConstantTo(Self.GetActorRotation(), {0, Direction.Rotation().Yaw, 0}, Delta, Rate));
}
bool FVaultHaunt::Struck(int32 Stagger)
{
	Grudge = 3.5f;
	const bool bStops = Phase == EPhase::Warn && Stagger >= FVaultItem::StopsAttack;
	if (bStops || Phase == EPhase::Snuff)
	{
		RestLength = bStops ? RecoverTime : .45f;
		Enter(EPhase::Recover);
	}
	else if (Phase == EPhase::Wait || Phase == EPhase::Return)
		Enter(EPhase::Wake);
	return bStops;
}
void FVaultHaunt::Restore(AActor& Self, bool bAlive)
{
	Self.SetActorLocationAndRotation(Home, FRotator(0, Yaw, 0));
	Grudge = NextMoan = 0;
	bSecond = bMoaned = bHalfBeaten = false;
	Phase = bAlive ? EPhase::Wait : EPhase::Over;
	Age = 0;
}
void FVaultHaunt::Advance(AActor& Self, AVaultCharacter& Hero, float Delta)
{
	Age += Delta;
	Grudge = FMath::Max(0.f, Grudge - Delta);
	NextMoan = FMath::Max(0.f, NextMoan - Delta);
	if (Phase == EPhase::Over)
		return;
	const FVector Position = Self.GetActorLocation();
	const FVector Offset = Hero.GetActorLocation() - Position;
	const double Distance = Offset.Size2D();
	const bool bInRoom = !Hero.IsDefeated() && Room.IsInsideOrOn(Hero.GetActorLocation());
	if (!bInRoom && Phase != EPhase::Wait && Phase != EPhase::Return)
		Enter(EPhase::Return);
	auto* Lamp = AVaultHouseLamp::Nearest(*Self.GetWorld(), Room, Position);
	switch (Phase)
	{
	case EPhase::Wait:
		if (bInRoom)
			Enter(EPhase::Wake);
		break;
	case EPhase::Wake:
		Face(Self, Offset, Delta, 200);
		if (Age >= 1.1f)
			Enter(EPhase::Drift);
		break;
	case EPhase::Drift: {
		if (bMaster && bHalfBeaten && NextMoan <= 0 && (Lamp || !bMoaned))
		{
			Enter(EPhase::Moan);
			break;
		}
		const bool bHunts = !Lamp || Grudge > 0 || Distance < 230;
		const FVector Way = bHunts ? Offset : Lamp->GetActorLocation() - Position;
		Face(Self, Way, Delta, 240);
		if (bHunts && Distance < 300)
		{
			WarnLength = WarnTime;
			bSecond = bMaster && bHalfBeaten;
			Enter(EPhase::Warn);
		}
		else if (!bHunts && Way.Size2D() < 92)
			Enter(EPhase::Snuff);
		else
			Float(Self, Way.GetSafeNormal2D(), 165 * Delta);
		break;
	}
	case EPhase::Snuff:
		if (!Lamp)
			Enter(EPhase::Drift);
		else
		{
			Face(Self, Lamp->GetActorLocation() - Position, Delta, 240);
			if (Age >= SnuffTime)
			{
				Lamp->SetLit(false);
				RestLength = .7f;
				Enter(EPhase::Recover);
			}
		}
		break;
	case EPhase::Warn:
		// The last part is committed. Step aside then, or guard.
		if (Warning() < .75f)
			Face(Self, Offset, Delta, 220);
		if (Warning() >= 1)
		{
			Run = Self.GetActorForwardVector();
			Enter(EPhase::Rush);
		}
		break;
	case EPhase::Rush:
		Float(Self, Run, RushSpeed * Delta);
		if (!bConnected && FVector::Dist2D(Self.GetActorLocation(), Hero.GetActorLocation()) < 82)
		{
			bConnected = true;
			Hero.ReceiveImpact(Damage);
		}
		if (Age >= RushTime)
		{
			if (bSecond)
			{
				bSecond = false;
				WarnLength = SecondWarnTime;
				Self.SetActorRotation({0, Offset.Rotation().Yaw, 0});
				Enter(EPhase::Warn);
				break;
			}
			RestLength = RecoverTime;
			Enter(EPhase::Recover);
		}
		break;
	case EPhase::Recover:
		Face(Self, Offset, Delta, 90);
		if (Age >= RestLength)
			Enter(EPhase::Drift);
		break;
	case EPhase::Moan:
		Face(Self, Offset, Delta, 160);
		if (Age >= MoanTime)
		{
			for (TActorIterator<AVaultHouseLamp> Each(Self.GetWorld()); Each; ++Each)
				if (Room.IsInsideOrOn(Each->GetActorLocation()))
					Each->SetLit(false);
			NextMoan = 24;
			bMoaned = true;
			if (OnMoaned)
				OnMoaned();
			RestLength = .7f;
			Enter(EPhase::Recover);
		}
		break;
	case EPhase::Return: {
		const FVector Back = Home - Position;
		if (bInRoom)
			Enter(EPhase::Wake);
		else if (Back.Size2D() < 8)
		{
			Self.SetActorLocationAndRotation(Home, FRotator(0, Yaw, 0));
			Enter(EPhase::Wait);
		}
		else
		{
			Face(Self, Back, Delta, 240);
			Float(Self, Back.GetSafeNormal2D(), FMath::Min<double>(190 * Delta, Back.Size2D()));
		}
		break;
	}
	case EPhase::Over:
		break;
	}
}
