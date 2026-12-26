#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

// What a foe that hunts by sound can hear of the player's feet.
struct FVaultHearing
{
	// Anyone slower than this makes no sound.
	static constexpr double QuietSpeed = 45;

	// Ask once a frame, because a landing is heard only as it happens.
	bool HearsStep(const ACharacter& Walker)
	{
		const bool bGrounded = Walker.GetCharacterMovement()->IsMovingOnGround();
		const bool bLanded = bWasAirborne && bGrounded;
		bWasAirborne = !bGrounded;
		return bLanded || (bGrounded && Walker.GetVelocity().Size2D() > QuietSpeed);
	}

private:
	bool bWasAirborne = false;
};
