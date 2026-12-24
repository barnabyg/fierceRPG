#include "VaultCharacter.h"
#include "VaultAutosave.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

void AVaultCharacter::CaptureSnapshot(const FVaultLanding& Landing)
{
	FVaultSnapshot Next;
	Next.ReturnPointId = Landing.Id;
	Next.ReturnPointName = Landing.Name;
	const auto* Standing = GetClass()->GetDefaultObject<AVaultCharacter>()->GetCapsuleComponent();
	Next.ReturnPoint = Landing.Floor + FVector(0, 0, Standing->GetScaledCapsuleHalfHeight() + 2);
	Next.ReturnYaw = Landing.Yaw;
	Next.Character = CaptureRecord();
	Next.World = VaultSnapshot::CaptureWorld(*GetWorld());
	Latest = MoveTemp(Next);
}
void AVaultCharacter::Retry()
{
	// The player has read the hints, even if their first use of E came after the save.
	const bool bHasInteracted = Record.bHasInteracted;
	RestoreSnapshot(Latest);
	Record.bHasInteracted |= bHasInteracted;
	Announce(TEXT("Returned to ") + Latest.ReturnPointName, 1.5f);
}
void AVaultCharacter::RestoreSnapshot(const FVaultSnapshot& Saved)
{
	Latest = Saved;
	RestoreRecord(Latest.Character);
	VaultSnapshot::RestoreWorld(*GetWorld(), Latest);
	const FRotator Facing(0, Latest.ReturnYaw, 0);
	SetActorLocationAndRotation(Latest.ReturnPoint, Facing, false, nullptr, ETeleportType::TeleportPhysics);
	GetController()->SetControlRotation(Facing);
	GetController()->SetIgnoreLookInput(false);
	Walk();
	Stand();
	ConsumeMovementInputVector();
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}
