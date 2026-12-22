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

struct FVaultGroom
{
	const TCHAR* Part;
	const TCHAR* Asset;
	const TCHAR* Joint;
};

UCLASS(Abstract)
class AVaultMetaHuman : public AVaultPosedSpeaker
{
	GENERATED_BODY()
public:
	void BeginPlay() override;

protected:
	// Return false when the licensed character is not installed. Keep the project's own figure then.
	bool Assemble(const TCHAR* Name, const FVaultPresentation& Settings,
	              TConstArrayView<const TCHAR*> Clothes, TConstArrayView<FVaultGroom> Grooms);
	bool Express(const FQuat& Head, FVector2D Eyes, float Closed) override;

private:
	UPROPERTY()
	TObjectPtr<class USkeletalMeshComponent> Figure;
	UPROPERTY()
	TObjectPtr<USkeletalMeshComponent> Face;
	UPROPERTY()
	TObjectPtr<UAnimSequence> Idle;
};
