#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultInkMoth.generated.h"

UCLASS()
class AVaultInkMoth : public AActor
{
	GENERATED_BODY()
public:
	// Taken from the player by a blow that they do not block.
	static constexpr int32 Damage = 24;
	// From the mark on the floor to the dive, the dive itself, and the rest on the floor afterwards.
	static constexpr float MarkTime = 1.45f, DiveTime = .42f, LandedTime = 2.2f;
	AVaultInkMoth();
	void BeginPlay() override;
	void Tick(float Delta) override;
	double InkSpread() const;

private:
	enum class EFlight
	{
		Roost,
		Mark,
		Dive,
		Landed,
		Rise
	};
	EFlight Flight = EFlight::Roost;
	FVector Home, Landing;
	float Age = 0, Beat = 0;
	UPROPERTY()
	TObjectPtr<class UVaultVitality> Life;
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> Body;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> WingL;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> WingR;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Shadow;
	UPROPERTY()
	TObjectPtr<class USoundBase> Wingbeat;
	UPROPERTY()
	TObjectPtr<USoundBase> Swoop;
	UPROPERTY()
	TObjectPtr<USoundBase> Thud;
	void Restore(int32 Health);
	void Hit(int32 Remaining, int32 Stagger);
	void Pose(float Fold, float Pitch);
};
