#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "VaultInteraction.h"
#include "VaultVitality.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FVaultHit, int32, int32);

DECLARE_MULTICAST_DELEGATE_OneParam(FVaultRestore, int32);
DECLARE_DELEGATE_RetVal_TwoParams(bool, FVaultDeflect, int32, const FVector&);
DECLARE_DELEGATE_RetVal(bool, FVaultRefuse);

UCLASS(ClassGroup = Vault, meta = (BlueprintSpawnableComponent))
class UVaultVitality : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	FString Label;
	UPROPERTY(EditAnywhere)
	int32 Health = 100;
	UPROPERTY(EditAnywhere, Category = "Experience")
	FName RewardSource;
	UPROPERTY(EditAnywhere, Category = "Experience")
	int32 RewardXP = 0;
	FVaultHit OnHit;
	FVaultRestore OnRestore;
	FVaultDeflect Deflect;
	FString Deflection = TEXT("Shield held");
	// Answer yes to live through a blow that would kill. The foe keeps 1 health, and OnHit follows with
	// bRefused set.
	FVaultRefuse Refuse;
	bool bRefused = false;
	// A foe sets this from OnHit when the hit stopped the attack it was winding up.
	bool bStopped = false;
	// How much of its pose a stopped foe still has this long afterwards. It settles in a quarter of a second.
	static float Settling(float Age)
	{
		return 1 - FMath::SmoothStep(0.f, .25f, Age);
	}
	bool Hit(int32 Amount, int32 Stagger, class AVaultCharacter& Attacker);
	int32 MaxHealth() const
	{
		return StartingHealth;
	}

protected:
	void BeginPlay() override;

private:
	int32 StartingHealth = 0;
};

UCLASS()
class AVaultEffigy : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultEffigy();
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	void BeginPlay() override;
	void Tick(float Delta) override;

private:
	UPROPERTY()
	TObjectPtr<class UPointLightComponent> Glow;
	double EchoAt = 0;
	void Answer(int32 Remaining, int32 Stagger);
	void Restore(int32 Health);
};
