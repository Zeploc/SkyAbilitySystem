// Copyright Skyward Studios, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "EnhancedInputComponent.h"
#include "GameplayTagContainer.h"

#include "SkyInputConfig.generated.h"

class UInputAction;

/** Input action and the input tag that it sends to the ability system component. */
USTRUCT(BlueprintType)
struct FSkyInputAction
{
	GENERATED_BODY()

	/** Input action to bind. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<const UInputAction> InputAction = nullptr;

	/** Input tag that the input action sends. Abilities granted with the same input tag answer it. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input", meta = (Categories = "InputTag"))
	FGameplayTag InputTag;
};

/** Data asset that maps input actions to the input tags of granted abilities. */
UCLASS(BlueprintType, Const)
class SKYABILITYSYSTEM_API USkyInputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	/** Binds each ability input action to PressedFunction on Triggered and to ReleasedFunction on Completed. Each function takes the input tag. */
	template<class UserClass, typename PressedFunctionType, typename ReleasedFunctionType>
	void BindAbilityActions(UEnhancedInputComponent* InputComponent, UserClass* Object, PressedFunctionType PressedFunction, ReleasedFunctionType ReleasedFunction) const;

	/** Input actions that activate abilities through their input tags. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input", meta = (TitleProperty = "InputTag"))
	TArray<FSkyInputAction> AbilityInputActions;
};

template<class UserClass, typename PressedFunctionType, typename ReleasedFunctionType>
void USkyInputConfig::BindAbilityActions(UEnhancedInputComponent* InputComponent, UserClass* Object, PressedFunctionType PressedFunction, ReleasedFunctionType ReleasedFunction) const
{
	check(InputComponent);

	for (const FSkyInputAction& AbilityInputAction : AbilityInputActions)
	{
		if (AbilityInputAction.InputAction == nullptr || !AbilityInputAction.InputTag.IsValid())
		{
			continue;
		}

		InputComponent->BindAction(AbilityInputAction.InputAction, ETriggerEvent::Triggered, Object, PressedFunction, AbilityInputAction.InputTag);
		InputComponent->BindAction(AbilityInputAction.InputAction, ETriggerEvent::Completed, Object, ReleasedFunction, AbilityInputAction.InputTag);
	}
}
