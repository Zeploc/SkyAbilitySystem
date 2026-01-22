// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SkyAbilityUtils.generated.h"

/**
 * 
 */
UCLASS()
class SKYABILITYSYSTEM_API USkyAbilityUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	
	/**
	 * Gets a filtered container of tags by getting only the tags from the source container that are children of the parent tag
	 * @param SourceContainer Tags to be filtered
	 * @param ParentTag Parent tag to filter container by
	 * @return Filtered container of tags
	 */
	UFUNCTION(BlueprintPure)
	static FGameplayTagContainer FilterTagsByParent(const FGameplayTagContainer& SourceContainer, const FGameplayTag ParentTag);
	
};
