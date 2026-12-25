#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultDelver.generated.h"

// A blind digger in the mine's loose spoil. It hunts footsteps from below. Whoever stands still is lost to
// it, and it comes up to listen, which is when it can be struck.
UCLASS()
class AVaultDelver : public AActor
{
	GENERATED_BODY()
public:
	// Taken from the player by a blow that they do not block.
	static constexpr int32 Damage = 14;
	// It hears a landing, or anyone who moves faster than this over the ground, in cm a second.
	static constexpr float QuietSpeed = 45;
	static constexpr float HearingRange = 900;
	// The spoil rattles for this long before it bursts out. Someone who has not made a sound for Hush by then
	// is lost.
	static constexpr float WarningTime = 1.2f, Hush = .4f;
	// The stones fall silent and the heap sinks for this long at the end of the warning. That is when to
	// block.
	static constexpr float Silence = .28f;
	static constexpr float BurstSpeed = 620, BurstTime = .26f, BurstReach = 74;
	// How long it stays up and open, after a burst and when it comes up to listen.
	static constexpr float Recovery = 1.6f, ListenTime = 2.3f;
	AVaultDelver();
	// Timber that it cannot dig through or hear through.
	TArray<FBox> Timber;
	// How far from its post it will follow.
	float Territory = 720;
	void BeginPlay() override;
	void Tick(float Delta) override;
	// Below ground it cannot be struck.
	bool IsBuried() const
	{
		return Phase < EPhase::Burst || Phase == EPhase::Return;
	}
	bool IsListening() const
	{
		return Phase == EPhase::Listen;
	}
	// From 0 to 1 as the spoil rattles, and 0 at any other time.
	float Warning() const
	{
		return Phase == EPhase::Warn ? FMath::Clamp(Age / WarningTime, 0.f, 1.f) : 0;
	}
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;

private:
	// The phases before Burst are below ground.
	enum class EPhase
	{
		Rest,
		Hunt,
		Warn,
		Burst,
		Recover,
		Listen,
		Dive,
		Return,
		Fallen
	};
	EPhase Phase = EPhase::Rest;
	FTransform Home;
	// Where the last footstep fell, and how long ago.
	FVector Heard = FVector::ZeroVector;
	float Quiet = 0;
	float Age = 0, Flinch = 0, Stride = 0;
	// How far out of the ground it is, from 0 to 1.
	float Rise = 0;
	bool bConnected = false, bHeroWasAirborne = false;
	double RumbleAt = 0;
	UPROPERTY()
	TObjectPtr<USceneComponent> Ground;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Mound;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Wake;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Trunk;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Skull;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Jaw;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Spades;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Hinds;
	UPROPERTY()
	TObjectPtr<class USoundWave> Rumble;
	UPROPERTY()
	TObjectPtr<class USoundWave> Rattle;
	UPROPERTY()
	TObjectPtr<class USoundWave> Break;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
	void Enter(EPhase Next);
	void Listen(const class AVaultCharacter& Hero);
	void React(int32 Remaining, int32 Stagger);
	void RestoreEncounter(int32 Health);
	bool Advance(const FVector& Direction, float Travel);
	bool IsOnTimber(const FVector& Point) const;
	void Sound(USoundWave* Wave, float Volume);
	void Pose();
};
