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
	// Mouth movement for the line being spoken. Blinks and gaze above take priority over it.
	UPROPERTY()
	TObjectPtr<UAnimSequence> Lips;
	double LipTime = 0;
	float LipWeight = 0;

protected:
	FAnimInstanceProxy* CreateAnimInstanceProxy() override;
};

UCLASS(Abstract)
class AVaultMetaHuman : public AVaultPosedSpeaker
{
	GENERATED_BODY()
public:
	void BeginPlay() override;
	void Tick(float DeltaSeconds) override;
	bool IsAssembled() const
	{
		return Figure != nullptr;
	}
	bool IsSpeaking() const
	{
		return bSpeaking;
	}

protected:
	// Start from this pose and change only what the character needs.
	static FVaultPresentation Standing();
	// Put on whatever Scripts/MetaHumans built for this name. Return false when the licensed
	// character is not installed. Keep the project's own figure then.
	bool Assemble(const TCHAR* Name, const FVaultPresentation& Settings);
	bool Express(const FQuat& Head, FVector2D Eyes, float Closed) override;
	// Give a line the voice and mouth movement that Rebuild.ps1 -Part Voice made under this name.
	// Known names the recording of its KnownText. Call it after Assemble. The line stays silent where
	// those files are not installed.
	void Record(FName Line, const TCHAR* Recording, const TCHAR* Known = nullptr);

private:
	void Speak(const FVaultSpeech& Speech);
	void Hush();
	UPROPERTY()
	TObjectPtr<class USkeletalMeshComponent> Figure;
	UPROPERTY()
	TObjectPtr<USkeletalMeshComponent> Face;
	UPROPERTY()
	TObjectPtr<UAnimSequence> Idle;
	UPROPERTY()
	TObjectPtr<class UAudioComponent> Voice;
	int32 LinesHeard = 0;
	bool bSpeaking = false;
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
