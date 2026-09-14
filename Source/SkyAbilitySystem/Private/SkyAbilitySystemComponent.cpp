// Copyright Skyward Studios, Inc. All Rights Reserved.


#include "SkyAbilitySystemComponent.h"

#include "SkyGameplayAbility.h"

namespace SkyAbilityInput
{
	/** Activation policy of the ability of Spec. An ability that is not a USkyGameplayAbility activates on the frame that its input is pressed. */
	static ESkyAbilityActivationPolicy GetActivationPolicy(const FGameplayAbilitySpec& Spec)
	{
		const USkyGameplayAbility* SkyAbility = Cast<USkyGameplayAbility>(Spec.Ability);
		return SkyAbility != nullptr ? SkyAbility->GetActivationPolicy() : ESkyAbilityActivationPolicy::OnInputTriggered;
	}
}

void USkyAbilitySystemComponent::BeginPlay()
{
	Super::BeginPlay();
	
	// Required for OnTagUpdated() to be called 
	GameplayTagChangeHandle = RegisterGenericGameplayTagEvent().AddUObject(this, &USkyAbilitySystemComponent::OnGameplayTagChanged);
}

void USkyAbilitySystemComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	RegisterGenericGameplayTagEvent().Remove(GameplayTagChangeHandle);
}


void USkyAbilitySystemComponent::ToggleGameplayTagByInstigator(const FGameplayTag GameplayTag, UObject* Instigator, bool bEnabled)
{
	FGameplayTagContainer& ActiveToggles = InstigatorToggles.FindOrAdd(Instigator);
	const bool bToggleCurrentlyActive = ActiveToggles.HasTagExact(GameplayTag);
	// Change should be done
	if (bToggleCurrentlyActive != bEnabled)
	{
		if (bEnabled)
		{
			AddLooseGameplayTag(GameplayTag);
			ActiveToggles.AddTag(GameplayTag);
		}
		else
		{
			RemoveLooseGameplayTag(GameplayTag);
			ActiveToggles.RemoveTag(GameplayTag);
		}
	}
}

void USkyAbilitySystemComponent::K2_RegisterGameplayTagEvent(const FGameplayTag Tag, FOnTagCountChanged TagEvent)
{
	if (!TagDelegates.Contains(Tag))
	{
		RegisterGameplayTagEvent(Tag, EGameplayTagEventType::AnyCountChange).AddUObject(this, &USkyAbilitySystemComponent::OnRegisteredTagChanged);
	}
	TagDelegates.FindOrAdd(Tag).AddUnique(TagEvent);
}

FOnGameplayTagEventMulti& USkyAbilitySystemComponent::RegisterGameplayEvent(const FGameplayTag Tag)
{
	if (!EventDelegates.Contains(Tag))
	{
		EventDelegateHandles.FindOrAdd(Tag) = AddGameplayEventTagContainerDelegate(FGameplayTagContainer(Tag), FGameplayEventTagMulticastDelegate::FDelegate::CreateUObject(this, &USkyAbilitySystemComponent::OnRegisteredEvent));
	}
	return EventDelegates.FindOrAdd(Tag);
}

void USkyAbilitySystemComponent::K2_RegisterGameplayEvent(const FGameplayTag Tag, FOnGameplayTagEvent Event)
{
	RegisterGameplayEvent(Tag).AddUnique(Event);
}

void USkyAbilitySystemComponent::K2_UnregisterGameplayEvent(const FGameplayTag Tag, FOnGameplayTagEvent Event)
{
	if (EventDelegates.Contains(Tag))
	{
		RemoveGameplayEventTagContainerDelegate(FGameplayTagContainer(Tag), EventDelegateHandles.FindOrAdd(Tag));
	}
	EventDelegates.FindOrAdd(Tag).Remove(Event);
	if (!EventDelegates.FindOrAdd(Tag).IsBound())
	{
		EventDelegateHandles.Remove(Tag);
	}
}

int32 USkyAbilitySystemComponent::HandleGameplayEvent(FGameplayTag EventTag, const FGameplayEventData* Payload)
{
	const int32 SuccessfulActivations = Super::HandleGameplayEvent(EventTag, Payload);
	OnGameplayEvent.Broadcast(EventTag, *Payload);
	return SuccessfulActivations;
}

void USkyAbilitySystemComponent::OnGameplayTagChanged(const FGameplayTag Tag, int32 Count)
{
	OnGameplayTagModified.Broadcast(Tag, Count > 0);
	if (Count > 0)
	{
		OnGameplayTagAdded.Broadcast(Tag);
	}
	else
	{
		OnGameplayTagRemoved.Broadcast(Tag);
	}
}

void USkyAbilitySystemComponent::OnRegisteredTagChanged(const FGameplayTag Tag, int32 TagCount)
{	
	TagDelegates[Tag].Broadcast(this, Tag, TagCount);
}

void USkyAbilitySystemComponent::OnRegisteredEvent(FGameplayTag Tag, const FGameplayEventData* Payload)
{
	for (auto& EventSet : EventDelegates)
	{
		if (!EventSet.Key.IsValid() || Tag.MatchesTag(EventSet.Key))
		{
			EventSet.Value.Broadcast(this, Tag, *Payload);
		}
	}
}

void USkyAbilitySystemComponent::K2_AddLooseGameplayTag(const FGameplayTag GameplayTag, int32 Count)
{
	AddLooseGameplayTag(GameplayTag, Count);
}

void USkyAbilitySystemComponent::K2_AddLooseGameplayTags(const FGameplayTagContainer GameplayTags, int32 Count)
{
	AddLooseGameplayTags(GameplayTags, Count);
}

void USkyAbilitySystemComponent::K2_RemoveLooseGameplayTag(const FGameplayTag GameplayTag, int32 Count)
{
	RemoveLooseGameplayTag(GameplayTag, Count);
}

void USkyAbilitySystemComponent::K2_RemoveLooseGameplayTags(const FGameplayTagContainer GameplayTags, int32 Count)
{
	RemoveLooseGameplayTags(GameplayTags, Count);
}

void USkyAbilitySystemComponent::K2_SetLooseGameplayTagCount(const FGameplayTag GameplayTag, int32 NewCount)
{
	SetLooseGameplayTagCount(GameplayTag, NewCount);
}

void USkyAbilitySystemComponent::AbilityInputTagPressed(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid())
	{
		return;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : ActivatableAbilities.Items)
	{
		if (AbilitySpec.Ability != nullptr && AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
		{
			InputPressedSpecHandles.AddUnique(AbilitySpec.Handle);
			InputHeldSpecHandles.AddUnique(AbilitySpec.Handle);
		}
	}
}

void USkyAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid())
	{
		return;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : ActivatableAbilities.Items)
	{
		if (AbilitySpec.Ability != nullptr && AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InputTag))
		{
			InputReleasedSpecHandles.AddUnique(AbilitySpec.Handle);
			InputHeldSpecHandles.Remove(AbilitySpec.Handle);
		}
	}
}

void USkyAbilitySystemComponent::ProcessAbilityInput(float DeltaTime, bool bGamePaused)
{
	TArray<FGameplayAbilitySpecHandle> AbilitiesToActivate;
	AddInputHoldsToActivate(AbilitiesToActivate);
	AddInputPressesToActivate(AbilitiesToActivate);

	// Activate after the press pass, so a press that activates an ability does not also send that ability an input event.
	for (const FGameplayAbilitySpecHandle& AbilitySpecHandle : AbilitiesToActivate)
	{
		TryActivateAbility(AbilitySpecHandle);
	}

	ReleaseInputs();

	InputPressedSpecHandles.Reset();
	InputReleasedSpecHandles.Reset();
}

void USkyAbilitySystemComponent::ClearAbilityInput()
{
	InputPressedSpecHandles.Reset();
	InputReleasedSpecHandles.Reset();
	InputHeldSpecHandles.Reset();
}

void USkyAbilitySystemComponent::AddInputHoldsToActivate(TArray<FGameplayAbilitySpecHandle>& OutAbilitiesToActivate)
{
	for (const FGameplayAbilitySpecHandle& SpecHandle : InputHeldSpecHandles)
	{
		const FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromHandle(SpecHandle);
		if (AbilitySpec == nullptr || AbilitySpec->Ability == nullptr || AbilitySpec->IsActive())
		{
			continue;
		}

		if (SkyAbilityInput::GetActivationPolicy(*AbilitySpec) == ESkyAbilityActivationPolicy::WhileInputActive)
		{
			OutAbilitiesToActivate.AddUnique(AbilitySpec->Handle);
		}
	}
}

void USkyAbilitySystemComponent::AddInputPressesToActivate(TArray<FGameplayAbilitySpecHandle>& OutAbilitiesToActivate)
{
	for (const FGameplayAbilitySpecHandle& SpecHandle : InputPressedSpecHandles)
	{
		FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromHandle(SpecHandle);
		if (AbilitySpec == nullptr || AbilitySpec->Ability == nullptr)
		{
			continue;
		}

		AbilitySpec->InputPressed = true;

		if (AbilitySpec->IsActive())
		{
			AbilitySpecInputPressed(*AbilitySpec);
		}
		else if (SkyAbilityInput::GetActivationPolicy(*AbilitySpec) == ESkyAbilityActivationPolicy::OnInputTriggered)
		{
			OutAbilitiesToActivate.AddUnique(AbilitySpec->Handle);
		}
	}
}

void USkyAbilitySystemComponent::ReleaseInputs()
{
	for (const FGameplayAbilitySpecHandle& SpecHandle : InputReleasedSpecHandles)
	{
		FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromHandle(SpecHandle);
		if (AbilitySpec == nullptr || AbilitySpec->Ability == nullptr)
		{
			continue;
		}

		AbilitySpec->InputPressed = false;

		if (AbilitySpec->IsActive())
		{
			AbilitySpecInputReleased(*AbilitySpec);
		}
	}
}

void USkyAbilitySystemComponent::AbilitySpecInputPressed(FGameplayAbilitySpec& Spec)
{
	Super::AbilitySpecInputPressed(Spec);

	// The Wait Input Press ability task listens for this event, and bReplicateInputDirectly is not used.
	InvokeInputEvent(EAbilityGenericReplicatedEvent::InputPressed, Spec);
}

void USkyAbilitySystemComponent::AbilitySpecInputReleased(FGameplayAbilitySpec& Spec)
{
	Super::AbilitySpecInputReleased(Spec);

	// The Wait Input Release ability task listens for this event, and bReplicateInputDirectly is not used.
	InvokeInputEvent(EAbilityGenericReplicatedEvent::InputReleased, Spec);
}

void USkyAbilitySystemComponent::InvokeInputEvent(EAbilityGenericReplicatedEvent::Type EventType, const FGameplayAbilitySpec& Spec)
{
	if (!Spec.IsActive())
	{
		return;
	}

	const UGameplayAbility* AbilityInstance = Spec.GetPrimaryInstance();
	if (AbilityInstance == nullptr)
	{
		return;
	}

	InvokeReplicatedEvent(EventType, Spec.Handle, AbilityInstance->GetCurrentActivationInfo().GetActivationPredictionKey());
}