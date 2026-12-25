#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultHound.generated.h"

USTRUCT()
struct FVaultHoundLeg
{
	GENERATED_BODY()
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Upper;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Lower;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Paw;
};

UCLASS()
class AVaultHound : public AActor
{
	GENERATED_BODY()
public:
	// Taken from the player by a blow that they do not block.
	static constexpr int32 Damage = 12;
	// The scrape warns for this long. Its second stroke starts partway through.
	static constexpr float WarningTime = .78f, SecondStroke = .24f;
	// The spring covers SpringSpeed centimetres a second and bites within BiteReach.
	static constexpr float SpringSpeed = 740, BiteReach = 68;
	// How long it stays open afterwards.
	static constexpr float Recovery = 1.75f;
	AVaultHound();
	// It leaves anyone in here alone. The Barrow has no such place. The rough mine has its timber stages.
	FBox Sanctuary = FBox(ForceInit);
	void BeginPlay() override;
	void Tick(float Delta) override;
	float SecondScrape() const;
	float Snarl() const;
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;

private:
	enum class EPhase
	{
		Watch,
		Close,
		Scrape,
		Lunge,
		Recover,
		Return,
		Fallen
	};
	EPhase Phase = EPhase::Watch;
	FTransform Home;
	float Age = 0, Stride = 0, Flinch = 0;
	float Gait = 0, PlantedGait = 0;
	// How far into the scrape a blow stopped it, or 0. The body settles from that pose.
	float StoppedAt = 0;
	bool bConnected = false;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Body;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Head;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Jaw;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Tail;
	UPROPERTY()
	TArray<FVaultHoundLeg> Legs;
	UPROPERTY()
	TObjectPtr<class USoundWave> Scrape;
	UPROPERTY()
	TObjectPtr<class USoundAttenuation> Range;
	void Enter(EPhase Next);
	void React(int32 Remaining, int32 Stagger);
	void RestoreEncounter(int32 Health);
	bool Advance(FVector Direction, float Travel);
	void Pose();
};
