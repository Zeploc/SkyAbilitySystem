// Copyright Skyward Studios, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
// Reuse the engine's async base, trigger-condition enum, and broadcast delegate so this
// node stays Blueprint-compatible with the built-in "Wait Gameplay Tag Query On Actor".
#include "Abilities/Async/AbilityAsync.h"
#include "Abilities/Async/AbilityAsync_WaitGameplayTagQuery.h"

#include "SkyAbilityAsync_WaitGameplayTagQueryOnActors.generated.h"

class UAbilitySystemComponent;

/**
 * Async node (usable in any Blueprint, not just ability graphs) that waits on a gameplay tag
 * query evaluated against an array of actors, triggering only once ALL of the given actors
 * satisfy the query (per the TriggerCondition).
 *
 * This mirrors the engine's UAbilityAsync_WaitGameplayTagQuery, but instead of a single
 * TargetActor it watches every actor in the Actors array and broadcasts Triggered when they
 * are collectively met. Each actor's AbilitySystemComponent is resolved via the ability system
 * interface. Lifetime is anchored to the first valid actor.
 */
UCLASS()
class SKYABILITYSYSTEM_API USkyAbilityAsync_WaitGameplayTagQueryOnActors : public UAbilityAsync
{
	GENERATED_BODY()

public:
	/** Broadcast when all actors satisfy the query per the trigger condition. */
	UPROPERTY(BlueprintAssignable)
	FAsyncWaitGameplayTagQueryDelegate Triggered;

	/**
	 * Wait until the given gameplay tag query is satisfied on every actor in Actors, based on
	 * TriggerCondition. If the query already satisfies the TriggerCondition for all actors when
	 * this node starts, it broadcasts Triggered immediately. It keeps listening as long as
	 * bOnlyTriggerOnce = false.
	 *
	 * @param Actors			The actors to watch. Each must supply an AbilitySystemComponent.
	 * @param TagQuery			The gameplay tag query to evaluate against each actor's owned tags.
	 * @param TriggerCondition	Whether each actor is considered "met" when the query is true or false.
	 * @param bOnlyTriggerOnce	If true, the node ends after triggering once.
	 */
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (BlueprintInternalUseOnly = "TRUE", AutoCreateRefTerm = "Actors"))
	static USkyAbilityAsync_WaitGameplayTagQueryOnActors* WaitGameplayTagQueryOnActors(const TArray<AActor*>& Actors,
		const FGameplayTagQuery TagQuery,
		const EWaitGameplayTagQueryTriggerCondition TriggerCondition = EWaitGameplayTagQueryTriggerCondition::WhenTrue,
		const bool bOnlyTriggerOnce = false);

	/** Activates this async node. */
	virtual void Activate() override;

protected:
	/** Ends this async node, unregistering all tag-changed delegates. */
	virtual void EndAction() override;

	/** Called whenever a watched tag changes on any target ASC. Re-evaluates the query. */
	void OnTargetTagChanged(const FGameplayTag Tag, int32 NewCount);

	/** Evaluates the TagQuery across all target actors and fires Triggered when all are met. */
	void EvaluateTagQuery();

	/** The tag query to evaluate for each actor. */
	FGameplayTagQuery TagQuery;

	/** The set of tags referenced by TagQuery, cached so we only watch relevant tags. */
	TArray<FGameplayTag> QueryTags;

	/** The ability system components resolved from the input actors (weak so destroyed actors drop out). */
	TArray<TWeakObjectPtr<UAbilitySystemComponent>> TargetASCs;

	/** Registered tag-change delegate handles, parallel by index to TargetASCs. */
	TArray<TMap<FGameplayTag, FDelegateHandle>> TagHandleMaps;

	/** Indicates whether tag-change callbacks have been registered yet. */
	bool bRegisteredCallbacks = false;

	/** Last evaluated result of "all actors met", used for rising-edge detection. */
	bool bAllMetState = false;

	/** When each actor is considered met (query true vs. query false). */
	EWaitGameplayTagQueryTriggerCondition TriggerCondition = EWaitGameplayTagQueryTriggerCondition::WhenTrue;

	/** If true, this node only triggers once and then ends. */
	bool bOnlyTriggerOnce = false;
};
