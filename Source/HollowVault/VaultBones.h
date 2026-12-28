#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultBones.generated.h"

// The skeleton of one of Orm's servants. It gets up again in the dark. It stays down where a lamp shines on
// it, whether the lamp was lit before it fell or after.
UCLASS()
class AVaultBones : public AActor
{
	GENERATED_BODY()
public:
	// Taken from the player by a blow that they do not block.
	static constexpr int32 Damage = 16;
	static constexpr float WarnTime = .8f, RecoverTime = 1.1f, DownTime = 4, RiseTime = 1.1f;
	static constexpr double BlowReach = 168;
	AVaultBones();
	void Haunt(const FBox& InRoom);
	// Lie in pieces until called.
	void Sleep();
	void Rouse();
	// Fall for good, for nobody's reward.
	void LayToRest();
	enum class EPhase
	{
		Asleep,
		Wait,
		Stalk,
		Warn,
		Recover,
		Down,
		Rise,
		Return,
		Over
	};
	EPhase GetPhase() const
	{
		return Phase;
	}
	float Warning() const
	{
		return Phase == EPhase::Warn ? FMath::Clamp(Age / WarnTime, 0.f, 1.f) : 0;
	}
	bool IsLit() const;
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;

private:
	void BeginPlay() override;
	void Tick(float Delta) override;
	void Enter(EPhase Next);
	void React(int32 Remaining, int32 Stagger);
	void Restore(int32 Health);
	bool Move(const FVector& Direction, double Distance, FVector* Wall = nullptr);
	// Go that way, and round whatever stands between.
	void Walk(const FVector& Way, float Delta);
	void Face(const FVector& Direction, float Delta, float Rate);
	void Sound(const TCHAR* Name, float Volume = .8f) const;
	void Stand(bool bUp);
	void Pose(float Delta);
	// Whether it is standing, falling or getting up, rather than lying in pieces.
	bool IsWhole() const;
	EPhase Phase = EPhase::Wait;
	FBox Room = FBox(ForceInit);
	FTransform Home;
	float Age = 0, Flinch = 0, Stride = 0, Pace = 0;
	// 0 standing, 1 in a heap.
	float Fallen = 0;
	bool bSleeper = false;
	// Which way it is going round something, and for how much longer.
	double Turning = 0;
	float Skirting = 0;
	struct FPosture
	{
		FVector Right, Left;
		double Hip, Lean, Twist, Cut;
	} Now;
	FPosture Goal() const;
	UPROPERTY()
	TObjectPtr<class UCapsuleComponent> Hull;
	UPROPERTY()
	TArray<TObjectPtr<class UStaticMeshComponent>> Parts;
};
