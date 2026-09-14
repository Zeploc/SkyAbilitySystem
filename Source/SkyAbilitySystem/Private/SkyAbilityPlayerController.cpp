// Copyright Skyward Studios, Inc. All Rights Reserved.

#include "SkyAbilityPlayerController.h"

#include "AbilitySystemGlobals.h"
#include "SkyAbilitySystemComponent.h"

void ASkyAbilityPlayerController::PostProcessInput(const float DeltaTime, const bool bGamePaused)
{
	// Runs after the input component callbacks of this frame, so the pressed and released input tags are already stored.
	if (USkyAbilitySystemComponent* AbilitySystemComponent = Cast<USkyAbilitySystemComponent>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(GetPawn())))
	{
		AbilitySystemComponent->ProcessAbilityInput(DeltaTime, bGamePaused);
	}

	Super::PostProcessInput(DeltaTime, bGamePaused);
}
