// Copyright Skyward Studios, Inc. All Rights Reserved.

#include "SkyAbilityAsync_WaitGameplayTagQueryOnActors.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

USkyAbilityAsync_WaitGameplayTagQueryOnActors* USkyAbilityAsync_WaitGameplayTagQueryOnActors::WaitGameplayTagQueryOnActors(const TArray<AActor*>& Actors,
	const FGameplayTagQuery TagQuery,
	const EWaitGameplayTagQueryTriggerCondition TriggerCondition /*= EWaitGameplayTagQueryTriggerCondition::WhenTrue*/,
	const bool bOnlyTriggerOnce /*= false*/)
{
	USkyAbilityAsync_WaitGameplayTagQueryOnActors* MyObj = NewObject<USkyAbilityAsync_WaitGameplayTagQueryOnActors>();
	MyObj->TagQuery = TagQuery;
	MyObj->TriggerCondition = TriggerCondition;
	MyObj->bOnlyTriggerOnce = bOnlyTriggerOnce;

	// Resolve an ASC for each supplied actor. Anchor the async node's lifetime to the first
	// valid actor so the base class keeps it alive and can source a world/validity check.
	for (AActor* Actor : Actors)
	{
		if (UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Actor))
		{
			MyObj->TargetASCs.Add(ASC);
			if (MyObj->GetAbilitySystemComponent() == nullptr)
			{
				MyObj->SetAbilitySystemComponent(ASC);
			}
		}
	}

	return MyObj;
}

void USkyAbilityAsync_WaitGameplayTagQueryOnActors::Activate()
{
	Super::Activate();

	// If nothing valid to watch (no ASCs / empty query), end immediately.
	if (TargetASCs.Num() == 0 || TagQuery.IsEmpty() || !ShouldBroadcastDelegates())
	{
		EndAction();
		return;
	}

	// Cache the tags referenced by the query so we only listen to relevant tag changes.
	TagQuery.GetGameplayTagArray(QueryTags);

	// Start "not yet met" so an already-satisfied query triggers immediately.
	bAllMetState = false;

	TagHandleMaps.Reserve(TargetASCs.Num());
	for (const TWeakObjectPtr<UAbilitySystemComponent>& WeakASC : TargetASCs)
	{
		TMap<FGameplayTag, FDelegateHandle> Handles;
		if (UAbilitySystemComponent* ASC = WeakASC.Get())
		{
			for (const FGameplayTag& Tag : QueryTags)
			{
				Handles.Add(Tag, ASC->RegisterGameplayTagEvent(Tag).AddUObject(this, &USkyAbilityAsync_WaitGameplayTagQueryOnActors::OnTargetTagChanged));
			}
		}
		TagHandleMaps.Add(MoveTemp(Handles));
	}

	bRegisteredCallbacks = true;

	EvaluateTagQuery();
}

void USkyAbilityAsync_WaitGameplayTagQueryOnActors::OnTargetTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (!ShouldBroadcastDelegates())
	{
		EndAction();
		return;
	}

	if (bRegisteredCallbacks)
	{
		EvaluateTagQuery();
	}
}

void USkyAbilityAsync_WaitGameplayTagQueryOnActors::EvaluateTagQuery()
{
	if (TagQuery.IsEmpty() || TargetASCs.Num() == 0)
	{
		return;
	}

	bool bAllMet = true;
	for (const TWeakObjectPtr<UAbilitySystemComponent>& WeakASC : TargetASCs)
	{
		UAbilitySystemComponent* ASC = WeakASC.Get();
		bool bActorMet = false;
		if (ASC != nullptr)
		{
			// Build the container of query-relevant tags this actor currently owns.
			FGameplayTagContainer OwnedQueryTags;
			for (const FGameplayTag& Tag : QueryTags)
			{
				if (ASC->GetTagCount(Tag) > 0)
				{
					OwnedQueryTags.AddTag(Tag);
				}
			}

			const bool bMatches = TagQuery.Matches(OwnedQueryTags);
			bActorMet = (TriggerCondition == EWaitGameplayTagQueryTriggerCondition::WhenTrue) ? bMatches : !bMatches;
		}

		if (!bActorMet)
		{
			bAllMet = false;
			break;
		}
	}

	const bool bStateChanged = bAllMet != bAllMetState;
	bAllMetState = bAllMet;

	// Only fire on the rising edge into the "all met" state.
	if (bStateChanged && bAllMet)
	{
		Triggered.Broadcast();
		if (bOnlyTriggerOnce)
		{
			EndAction();
		}
	}
}

void USkyAbilityAsync_WaitGameplayTagQueryOnActors::EndAction()
{
	if (bRegisteredCallbacks)
	{
		for (int32 Index = 0; Index < TargetASCs.Num(); ++Index)
		{
			UAbilitySystemComponent* ASC = TargetASCs[Index].Get();
			if (ASC == nullptr || !TagHandleMaps.IsValidIndex(Index))
			{
				continue;
			}

			for (const TPair<FGameplayTag, FDelegateHandle>& Pair : TagHandleMaps[Index])
			{
				if (Pair.Value.IsValid())
				{
					ASC->UnregisterGameplayTagEvent(Pair.Value, Pair.Key);
				}
			}
		}
	}

	TargetASCs.Empty();
	TagHandleMaps.Empty();

	Super::EndAction();
}
