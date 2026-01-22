// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyAbilityUtils.h"

#include "GameplayTagsManager.h"

FGameplayTagContainer USkyAbilityUtils::FilterTagsByParent(const FGameplayTagContainer& SourceContainer, const FGameplayTag ParentTag)
{
	FGameplayTagContainer Result;

	// Get child tags of parent (doesn't include the parent itself)
	const FGameplayTagContainer ChildrenContainer = UGameplayTagsManager::Get().RequestGameplayTagChildren(ParentTag);
 
	for (const FGameplayTag& Tag : SourceContainer)
	{
		if (ChildrenContainer.HasTag(Tag))
		{
			Result.AddTag(Tag);
		}
	}
	return Result;
}
