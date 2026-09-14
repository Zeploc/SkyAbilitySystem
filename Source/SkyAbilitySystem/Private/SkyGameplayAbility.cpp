// Copyright Skyward Studios, Inc. All Rights Reserved.

#include "SkyGameplayAbility.h"

USkyGameplayAbility::USkyGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

ESkyAbilityActivationPolicy USkyGameplayAbility::GetActivationPolicy() const
{
	return ActivationPolicy;
}
