// Copyright Skyward Studios, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "SkyAbilityPlayerController.generated.h"

/** Player controller that sends the ability input of each frame to the ability system component of the controlled pawn. */
UCLASS()
class SKYABILITYSYSTEM_API ASkyAbilityPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void PostProcessInput(const float DeltaTime, const bool bGamePaused) override;
};
