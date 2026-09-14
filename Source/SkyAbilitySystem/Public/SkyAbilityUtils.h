// Copyright Skyward Studios, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ActiveGameplayEffectHandle.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SkyAbilityUtils.generated.h"

class UAbilitySystemComponent;
struct FGameplayTagContainer;

/** Helpers for any ability system component. */
UCLASS()
class SKYABILITYSYSTEM_API USkyAbilityUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Applies an infinite gameplay effect that grants Tags to AbilitySystemComponent. Remove the
	 * returned handle to take the tags away. The handle is invalid if AbilitySystemComponent is
	 * null, if Tags is empty, or if the effect does not apply.
	 */
	UFUNCTION(BlueprintCallable, Category = "Abilities|Utils")
	static FActiveGameplayEffectHandle GrantTagsWithEffect(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayTagContainer& Tags);
};
