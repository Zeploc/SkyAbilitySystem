// Copyright Skyward Studios, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"

#include "SkyGameplayAbility.generated.h"

/** How an ability activates from its input tag. */
UENUM(BlueprintType)
enum class ESkyAbilityActivationPolicy : uint8
{
	/** Tries to activate the ability on the frame that the input is pressed. */
	OnInputTriggered,

	/** Tries to activate the ability on each frame that the input is held. */
	WhileInputActive
};

/** Gameplay ability that the ability system component activates from the input tag it was granted with. */
UCLASS(Abstract)
class SKYABILITYSYSTEM_API USkyGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	USkyGameplayAbility();

	/** How the ability activates from its input tag. */
	ESkyAbilityActivationPolicy GetActivationPolicy() const;

protected:
	/** How the ability activates from its input tag. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability Activation")
	ESkyAbilityActivationPolicy ActivationPolicy = ESkyAbilityActivationPolicy::OnInputTriggered;
};
