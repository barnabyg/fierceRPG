#include "VaultCharacter.h"
#include "VaultGameMode.h"
#include "VaultBelfry.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

void AVaultCharacter::CheckLanding()
{
	auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	if (!Mode)
		return;
	// A checkpoint that has gone since the save counts as none, so the next one reached takes over.
	const int32 Current = Mode->Checkpoints.IndexOfByPredicate(
	    [this](const FVaultLanding& Landing) { return Landing.Id == Checkpoint.CheckpointId; });
	const FVector Feet = GetCharacterMovement()->GetActorFeetLocation();
	for (int32 Index = Mode->Checkpoints.Num() - 1; Index > Current; --Index)
	{
		const FVaultLanding& Landing = Mode->Checkpoints[Index];
		// Crossing the doorway in a jump saves the same standing return point as walking through it.
		const FVector Offset = Feet - Landing.Floor;
		if (Offset.X >= -55 && Offset.X <= 260 && FMath::Abs(Offset.Y) <= 260 && Offset.Z >= -12 &&
		    Offset.Z <= 180)
		{
			const bool bReturn = Landing.When == EVaultLandingWhen::ReturnWithLeads;
			if ((bReturn || Landing.When == EVaultLandingWhen::WithLeads) &&
			    (HasDiscovered(VaultBelfry::Rite) || !VaultBelfry::HasBothLeads(*this)))
				continue;
			if (bReturn && Current != Index - 1)
				continue;
			if (Landing.When == EVaultLandingWhen::AfterRite && !HasDiscovered(VaultBelfry::Rite))
				continue;
			CaptureCheckpoint(Landing);
			return;
		}
	}
}
void AVaultCharacter::CaptureCheckpoint(const FVaultLanding& Landing)
{
	FVaultSnapshot Next;
	Next.CheckpointId = Landing.Id;
	Next.CheckpointName = Landing.Name;
	const auto* Standing = GetClass()->GetDefaultObject<AVaultCharacter>()->GetCapsuleComponent();
	Next.ReturnPoint = Landing.Floor + FVector(0, 0, Standing->GetScaledCapsuleHalfHeight() + 2);
	Next.Character = CaptureRecord();
	Next.World = VaultSnapshot::CaptureWorld(*GetWorld());
	Checkpoint = MoveTemp(Next);
	Notice = TEXT("Checkpoint   /   ") + Checkpoint.CheckpointName;
	NoticeTime = 4;
}
void AVaultCharacter::Retry()
{
	RestoreSnapshot(Checkpoint);
	Notice = TEXT("Checkpoint restored");
	NoticeTime = 1.5f;
}
void AVaultCharacter::RestoreSnapshot(const FVaultSnapshot& Saved)
{
	Checkpoint = Saved;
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
