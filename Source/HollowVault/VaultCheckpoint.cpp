#include "VaultCharacter.h"
#include "VaultAutosave.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

void AVaultCharacter::CaptureCheckpoint(const FVaultLanding& Landing)
{
	FVaultSnapshot Next;
	Next.CheckpointId = Landing.Id;
	Next.CheckpointName = Landing.Name;
	const auto* Standing = GetClass()->GetDefaultObject<AVaultCharacter>()->GetCapsuleComponent();
	Next.ReturnPoint = Landing.Floor + FVector(0, 0, Standing->GetScaledCapsuleHalfHeight() + 2);
	Next.ReturnYaw = Landing.Yaw;
	Next.Character = CaptureRecord();
	Next.World = VaultSnapshot::CaptureWorld(*GetWorld());
	Checkpoint = MoveTemp(Next);
}
void AVaultCharacter::Retry()
{
	RestoreSnapshot(Checkpoint);
	Announce(TEXT("Checkpoint restored"), 1.5f);
}
void AVaultCharacter::RestoreSnapshot(const FVaultSnapshot& Saved)
{
	Checkpoint = Saved;
	// Anyone with a past has seen the first-visit hints.
	bHasInteracted = true;
	RestoreRecord(Checkpoint.Character);
	VaultSnapshot::RestoreWorld(*GetWorld(), Checkpoint);
	const FRotator Facing(0, Checkpoint.ReturnYaw, 0);
	SetActorLocationAndRotation(Checkpoint.ReturnPoint, Facing, false, nullptr,
	                            ETeleportType::TeleportPhysics);
	GetController()->SetControlRotation(Facing);
	GetController()->SetIgnoreLookInput(false);
	Walk();
	Stand();
	ConsumeMovementInputVector();
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}
