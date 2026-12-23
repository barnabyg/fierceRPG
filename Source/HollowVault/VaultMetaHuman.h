#pragma once
#include "Animation/AnimInstance.h"
#include "VaultSpeaker.h"
#include "VaultMetaHuman.generated.h"

// Loop an idle and share a head turn between the neck and head.
UCLASS(Transient, NotBlueprintable)
class UVaultFigurePose : public UAnimInstance
{
	GENERATED_BODY()
public:
	UPROPERTY()
	TObjectPtr<class UAnimSequence> Idle;
	FQuat Turn = FQuat::Identity;

protected:
	FAnimInstanceProxy* CreateAnimInstanceProxy() override;
};

// Drive the face rig's expression curves. Its own graph follows the body and moves the skin.
UCLASS(Transient, NotBlueprintable)
class UVaultFacePose : public UAnimInstance
{
	GENERATED_BODY()
public:
	FVector2D Eyes = FVector2D::ZeroVector;
	float Closed = 0;

protected:
	FAnimInstanceProxy* CreateAnimInstanceProxy() override;
};

UCLASS(Abstract)
class AVaultMetaHuman : public AVaultPosedSpeaker
{
	GENERATED_BODY()
public:
	void BeginPlay() override;
	bool IsAssembled() const
	{
		return Figure != nullptr;
	}

protected:
	// Start from this pose and change only what the character needs.
	static FVaultPresentation Standing();
	// Put on whatever Scripts/MetaHumans built for this name. Return false when the licensed
	// character is not installed. Keep the project's own figure then.
	bool Assemble(const TCHAR* Name, const FVaultPresentation& Settings);
	bool Express(const FQuat& Head, FVector2D Eyes, float Closed) override;

private:
	UPROPERTY()
	TObjectPtr<class USkeletalMeshComponent> Figure;
	UPROPERTY()
	TObjectPtr<USkeletalMeshComponent> Face;
	UPROPERTY()
	TObjectPtr<UAnimSequence> Idle;
};

UCLASS()
class AVaultRuna : public AVaultMetaHuman
{
	GENERATED_BODY()
public:
	AVaultRuna();
};

UCLASS()
class AVaultMara : public AVaultMetaHuman
{
	GENERATED_BODY()
public:
	AVaultMara();
};

UCLASS()
class AVaultEdda : public AVaultMetaHuman
{
	GENERATED_BODY()
public:
	AVaultEdda();
};

UCLASS()
class AVaultTor : public AVaultMetaHuman
{
	GENERATED_BODY()
public:
	AVaultTor();
};

UCLASS()
class AVaultHalvar : public AVaultMetaHuman
{
	GENERATED_BODY()
public:
	AVaultHalvar();
};
