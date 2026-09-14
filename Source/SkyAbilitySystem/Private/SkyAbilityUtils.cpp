// Copyright Skyward Studios, Inc. All Rights Reserved.

#include "SkyAbilityUtils.h"

#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"
#include "SkyGrantedTagsGameplayEffect.h"

FActiveGameplayEffectHandle USkyAbilityUtils::GrantTagsWithEffect(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayTagContainer& Tags)
{
	if (AbilitySystemComponent == nullptr || Tags.IsEmpty())
	{
		return FActiveGameplayEffectHandle();
	}

	FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(USkyGrantedTagsGameplayEffect::StaticClass(), /*Level*/ 1.0f, AbilitySystemComponent->MakeEffectContext());
	if (!SpecHandle.IsValid())
	{
		return FActiveGameplayEffectHandle();
	}

	SpecHandle.Data->DynamicGrantedTags.AppendTags(Tags);

	return AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
}
