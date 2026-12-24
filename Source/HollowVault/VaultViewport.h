#pragma once
#include "CoreMinimal.h"
#include "Engine/GameViewportClient.h"
#include "VaultViewport.generated.h"

// Passes typed characters to the player's character. Key bindings know which key was pressed, but only
// Windows knows which letter that makes with Shift, accents and the player's keyboard layout.
UCLASS()
class UVaultViewport : public UGameViewportClient
{
	GENERATED_BODY()
public:
	bool InputKey(const FInputKeyEventArgs& Event) override;
	bool InputChar(FViewport* InViewport, int32 ControllerId, TCHAR Character) override;

private:
	class AVaultCharacter* Hero() const;
	// Keys that went down while the player was typing and have not been let go since.
	TSet<FKey> Typed;
};
