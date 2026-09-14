// Copyright Skyward Studios, Inc. All Rights Reserved.

#include "SkyAbilitySet.h"

#include "Abilities/GameplayAbility.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "SkyAbilityLogs.h"

void FSkyAbilitySetGrantedHandles::AddAbilitySpecHandle(const FGameplayAbilitySpecHandle& Handle)
{
	if (Handle.IsValid())
	{
		AbilitySpecHandles.Add(Handle);
	}
}

void FSkyAbilitySetGrantedHandles::AddGameplayEffectHandle(const FActiveGameplayEffectHandle& Handle)
{
	if (Handle.IsValid())
	{
		GameplayEffectHandles.Add(Handle);
	}
}

void FSkyAbilitySetGrantedHandles::AddAttributeSet(UAttributeSet* AttributeSet)
{
	GrantedAttributeSets.Add(AttributeSet);
}

void FSkyAbilitySetGrantedHandles::TakeFromAbilitySystem(UAbilitySystemComponent* AbilitySystemComponent)
{
	check(AbilitySystemComponent);

	// Only the authority can give or take abilities.
	if (!AbilitySystemComponent->IsOwnerActorAuthoritative())
	{
		return;
	}

	for (const FGameplayAbilitySpecHandle& Handle : AbilitySpecHandles)
	{
		AbilitySystemComponent->ClearAbility(Handle);
	}

	for (const FActiveGameplayEffectHandle& Handle : GameplayEffectHandles)
	{
		AbilitySystemComponent->RemoveActiveGameplayEffect(Handle);
	}

	for (UAttributeSet* AttributeSet : GrantedAttributeSets)
	{
		AbilitySystemComponent->RemoveSpawnedAttribute(AttributeSet);
	}

	AbilitySpecHandles.Reset();
	GameplayEffectHandles.Reset();
	GrantedAttributeSets.Reset();
}

void USkyAbilitySet::GiveToAbilitySystem(UAbilitySystemComponent* AbilitySystemComponent, FSkyAbilitySetGrantedHandles* OutGrantedHandles, UObject* SourceObject) const
{
	check(AbilitySystemComponent);

	// Only the authority can give or take abilities.
	if (!AbilitySystemComponent->IsOwnerActorAuthoritative())
	{
		return;
	}

	GiveGameplayAbilities(AbilitySystemComponent, OutGrantedHandles, SourceObject);
	ApplyGameplayEffects(AbilitySystemComponent, OutGrantedHandles);
	AddAttributeSets(AbilitySystemComponent, OutGrantedHandles);
}

void USkyAbilitySet::GiveGameplayAbilities(UAbilitySystemComponent* AbilitySystemComponent, FSkyAbilitySetGrantedHandles* OutGrantedHandles, UObject* SourceObject) const
{
	for (int32 AbilityIndex = 0; AbilityIndex < GrantedGameplayAbilities.Num(); ++AbilityIndex)
	{
		const FSkyAbilitySetGameplayAbility& AbilityToGrant = GrantedGameplayAbilities[AbilityIndex];
		if (!IsValid(AbilityToGrant.Ability))
		{
			UE_LOG(LogSkyAbility, Error, TEXT("GrantedGameplayAbilities[%d] on the ability set [%s] is not valid."), AbilityIndex, *GetNameSafe(this));
			continue;
		}

		FGameplayAbilitySpec AbilitySpec(AbilityToGrant.Ability, AbilityToGrant.AbilityLevel);
		AbilitySpec.SourceObject = SourceObject;
		AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilityToGrant.InputTag);

		const FGameplayAbilitySpecHandle AbilitySpecHandle = AbilitySystemComponent->GiveAbility(AbilitySpec);
		if (OutGrantedHandles != nullptr)
		{
			OutGrantedHandles->AddAbilitySpecHandle(AbilitySpecHandle);
		}
	}
}

void USkyAbilitySet::ApplyGameplayEffects(UAbilitySystemComponent* AbilitySystemComponent, FSkyAbilitySetGrantedHandles* OutGrantedHandles) const
{
	for (int32 EffectIndex = 0; EffectIndex < GrantedGameplayEffects.Num(); ++EffectIndex)
	{
		const FSkyAbilitySetGameplayEffect& EffectToApply = GrantedGameplayEffects[EffectIndex];
		if (!IsValid(EffectToApply.GameplayEffect))
		{
			UE_LOG(LogSkyAbility, Error, TEXT("GrantedGameplayEffects[%d] on the ability set [%s] is not valid."), EffectIndex, *GetNameSafe(this));
			continue;
		}

		const UGameplayEffect* GameplayEffect = EffectToApply.GameplayEffect->GetDefaultObject<UGameplayEffect>();
		const FActiveGameplayEffectHandle GameplayEffectHandle = AbilitySystemComponent->ApplyGameplayEffectToSelf(GameplayEffect, EffectToApply.EffectLevel, AbilitySystemComponent->MakeEffectContext());
		if (OutGrantedHandles != nullptr)
		{
			OutGrantedHandles->AddGameplayEffectHandle(GameplayEffectHandle);
		}
	}
}

void USkyAbilitySet::AddAttributeSets(UAbilitySystemComponent* AbilitySystemComponent, FSkyAbilitySetGrantedHandles* OutGrantedHandles) const
{
	for (int32 SetIndex = 0; SetIndex < GrantedAttributes.Num(); ++SetIndex)
	{
		const FSkyAbilitySetAttributeSet& SetToAdd = GrantedAttributes[SetIndex];
		if (!IsValid(SetToAdd.AttributeSet))
		{
			UE_LOG(LogSkyAbility, Error, TEXT("GrantedAttributes[%d] on the ability set [%s] is not valid."), SetIndex, *GetNameSafe(this));
			continue;
		}

		UAttributeSet* NewAttributeSet = NewObject<UAttributeSet>(AbilitySystemComponent->GetOwner(), SetToAdd.AttributeSet);
		AbilitySystemComponent->AddAttributeSetSubobject(NewAttributeSet);
		if (OutGrantedHandles != nullptr)
		{
			OutGrantedHandles->AddAttributeSet(NewAttributeSet);
		}
	}
}
