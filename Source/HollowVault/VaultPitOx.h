#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultPitOx.generated.h"

// A dead draught ox that still hauls. It never leaves its rails, and its iron-shod yoke turns any blow from
// the front. It charges whoever stands on the rails and runs until it hits a tub, which leaves it dazed.
UCLASS()
class AVaultPitOx : public AActor
{
	GENERATED_BODY()
public:
	// Taken from the player by a charge or a hook that they do not block.
	static constexpr int32 Damage = 22;
	// How long the rails ring before it runs, and how fast it runs in cm a second.
	static constexpr float ChargeWarning = 1.35f, ChargeSpeed = 820;
	// How long it draws its head away before it hooks at someone beside it.
	static constexpr float HookWarning = .85f, HookTime = .22f;
	// How far from the middle of the rails a charge and a hook reach.
	static constexpr float RailReach = 84, HookReach = 176;
	// How long it stays open after running into a tub, and after any other attack.
	static constexpr float Dazed = 2, Recovery = 1.15f;
	// The middle of its body above the rails.
	static constexpr float BodyHeight = 80;
	AVaultPitOx();
	// Where the tubs stop it, in cm ahead of its post and behind it.
	float Ahead = 1040, Behind = 330;
	void BeginPlay() override;
	void Tick(float Delta) override;
	bool IsDazed() const
	{
		return Phase == EPhase::Dazed;
	}
	bool IsCharging() const
	{
		return Phase == EPhase::Charge;
	}
	// How far through each warning it is, from 0 to 1, and 0 at any other time.
	float ChargeCue() const
	{
		return Phase == EPhase::Lower ? FMath::Clamp(Age / ChargeWarning, 0.f, 1.f) : 0;
	}
	float HookCue() const
	{
		return Phase == EPhase::Draw ? FMath::Clamp(Age / HookWarning, 0.f, 1.f) : 0;
	}
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;

private:
	enum class EPhase
	{
		Watch,
		Turn,
		Lower,
		Charge,
		Dazed,
		Draw,
		Hook,
		Recover,
		Fallen
	};
	EPhase Phase = EPhase::Watch;
	FTransform Home;
	// How far along the rails it is from its post, and which way it faces: 1 as at first, and -1 the other
	// way.
	double Along = 0;
	double Facing = 1;
	// The side that it hooks to: -1 for its left.
	double Side = 1;
	float Age = 0, Flinch = 0, Stride = 0;
	float Low = 0, Swing = 0;
	bool bConnected = false;
	double StepAt = 0;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Barrel;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Head;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Tail;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Uppers;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Lowers;
	UPROPERTY()
	TObjectPtr<class USoundWave> Chains;
	UPROPERTY()
	TObjectPtr<class USoundWave> Rails;
	UPROPERTY()
	TObjectPtr<class USoundWave> Hoof;
	UPROPERTY()
	TObjectPtr<class USoundWave> Crash;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
	void Enter(EPhase Next);
	void Decide(const class AVaultCharacter& Hero, float Delta);
	void React(int32 Remaining, int32 Stagger);
	void RestoreEncounter(int32 Health);
	bool GuardFront(int32 Stagger, const FVector& Attacker);
	// Move along the rails, as far as the tubs. False when it has reached one.
	bool Haul(double Travel);
	void Sound(USoundWave* Wave, float Volume);
	void Pose(float Delta);
};
