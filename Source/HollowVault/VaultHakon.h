#pragma once
#include "CoreMinimal.h"
#include "VaultHearing.h"
#include "VaultSpeaker.h"
#include "VaultHakon.generated.h"

// The foreman of the nine. He strikes twice and then drags his hammer for a sweep, which is the call for help
// that has been heard all through the mine. Half beaten, he puts the lamps out and hunts by ear. He is never
// killed. At no health he kneels where he stands and talks.
UCLASS()
class AVaultHakon : public AVaultPosedSpeaker
{
	GENERATED_BODY()
public:
	// Taken from the player by a blow that they do not block, and by a sweep that they do not step out of.
	static constexpr int32 Damage = 22;
	// How long each attack warns. The hammer starts down at the very end.
	static constexpr float FirstWarning = 1, SecondWarning = .85f, ScrapeWarning = 1.3f,
	                       ChargeWarning = 1.15f;
	// He brings the hammer down to put the lamps out. That blow lands on whoever is in front of him.
	static constexpr float QuenchWarning = .95f;
	static constexpr float SweepTime = .34f;
	static constexpr float BlowReach = 182, SweepReach = 214;
	static constexpr float ChargeSpeed = 640;
	// How long he stays open after a sweep, after running into something, and while he listens.
	static constexpr float Recovery = 1.1f, Staggered = 2.6f, ListenTime = 2.4f;
	// Someone who has made no sound for this long is lost to him in the dark.
	static constexpr float Hush = .7f;
	AVaultHakon();
	void BeginPlay() override;
	void Tick(float Delta) override;
	FVaultOffer Offer() const override;
	enum class EPhase
	{
		Wait,
		Wake,
		Stalk,
		FirstBlow,
		SecondBlow,
		Scrape,
		Sweep,
		Recover,
		Lower,
		Charge,
		Stagger,
		Quench,
		Listen,
		Return,
		Kneel
	};
	EPhase GetPhase() const
	{
		return Phase;
	}
	// How far through the present warning he is, from 0 to 1, and 0 at any other time.
	float Warning() const;
	bool IsDark() const
	{
		return bDark;
	}
	bool IsOpen() const
	{
		return Phase == EPhase::Recover || Phase == EPhase::Stagger || Phase == EPhase::Listen;
	}
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;
	// He leaves nobody alone in here, and never goes out of it.
	FBox Hall = FBox(ForceInit);
	// He keeps out of these, so that he can never kneel in a doorway.
	TArray<FBox> KeepClear;

protected:
	bool Express(const FQuat& Look, FVector2D Eyes, float Closed) override;

private:
	// Where the hammer and the body are. Lengths are in cm from the floor between his feet, facing +X.
	struct FStance
	{
		FVector Butt, Head;
		double Hip, Lean, Twist, Nod;
	};
	EPhase Phase = EPhase::Wait;
	FTransform Home;
	FStance Now;
	FVector Heard = FVector::ZeroVector, Run = FVector::ZeroVector;
	float Age = 0, Flinch = 0, Stride = 0, Quiet = 0, Pace = 0;
	float Gloom = 0;
	double RunLeft = 0, RestedAt = 0;
	bool bDark = false, bConnected = false;
	FVaultHearing Hearing;
	FQuat Attention = FQuat::Identity;
	struct FLampState
	{
		TWeakObjectPtr<class UPointLightComponent> Light;
		float Intensity;
	};
	TArray<FLampState> Lamps;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Torso;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Skirt;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Skull;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Hammer;
	// The left one is first.
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> UpperArms;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Forearms;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Fists;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Thighs;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Shins;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Boots;
	UPROPERTY()
	TObjectPtr<UPointLightComponent> Candle;
	UPROPERTY()
	TMap<FName, TObjectPtr<class USoundWave>> Sounds;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
	void Enter(EPhase Next);
	void Hear(const class AVaultCharacter& Hero);
	void React(int32 Remaining, int32 Stagger);
	void RestoreEncounter(int32 Health);
	bool Reaches(const AVaultCharacter& Hero, double Reach, double Front) const;
	bool IsKeptClear(const FVector& Place) const;
	// Walk or run, and stop at anything solid. False when something was in the way.
	bool Move(const FVector& Direction, double Distance);
	void Face(const FVector& Direction, float Delta, float Rate);
	void Sound(const TCHAR* Name, float Volume = 1);
	void Shade(float Delta);
	void Stand(bool bKneeling);
	FStance Goal() const;
	void Pose(float Delta);
};
