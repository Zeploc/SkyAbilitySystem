// Copyright Skyward Studios, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ActiveGameplayEffectHandle.h"
#include "Engine/DataAsset.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayTagContainer.h"

#include "SkyAbilitySet.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;
class UGameplayAbility;
class UGameplayEffect;

/** Gameplay ability that an ability set grants. */
USTRUCT(BlueprintType)
struct FSkyAbilitySetGameplayAbility
{
	GENERATED_BODY()

	/** Gameplay ability to grant. */
	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	TSubclassOf<UGameplayAbility> Ability = nullptr;

	/** Level of the granted ability. */
	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	int32 AbilityLevel = 1;

	/** Input tag that activates the ability. Unset if no input activates the ability. */
	UPROPERTY(EditDefaultsOnly, Category = "Ability", meta = (Categories = "InputTag"))
	FGameplayTag InputTag;
};

/** Gameplay effect that an ability set applies. */
USTRUCT(BlueprintType)
struct FSkyAbilitySetGameplayEffect
{
	GENERATED_BODY()

	/** Gameplay effect to apply. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> GameplayEffect = nullptr;

	/** Level of the applied gameplay effect. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float EffectLevel = 1.0f;
};

/** Attribute set that an ability set adds. */
USTRUCT(BlueprintType)
struct FSkyAbilitySetAttributeSet
{
	GENERATED_BODY()

	/** Attribute set to add. */
	UPROPERTY(EditDefaultsOnly, Category = "Attributes")
	TSubclassOf<UAttributeSet> AttributeSet = nullptr;
};

/** Handles to everything that one ability set granted. */
USTRUCT(BlueprintType)
struct SKYABILITYSYSTEM_API FSkyAbilitySetGrantedHandles
{
	GENERATED_BODY()

public:
	/** Stores the handle if it is valid. */
	void AddAbilitySpecHandle(const FGameplayAbilitySpecHandle& Handle);

	/** Stores the handle if it is valid. */
	void AddGameplayEffectHandle(const FActiveGameplayEffectHandle& Handle);

	/** Stores the attribute set. */
	void AddAttributeSet(UAttributeSet* AttributeSet);

	/** Removes everything in these handles from the ability system component, then clears the handles. Does nothing without authority. */
	void TakeFromAbilitySystem(UAbilitySystemComponent* AbilitySystemComponent);

protected:
	UPROPERTY()
	TArray<FGameplayAbilitySpecHandle> AbilitySpecHandles;

	UPROPERTY()
	TArray<FActiveGameplayEffectHandle> GameplayEffectHandles;

	UPROPERTY()
	TArray<TObjectPtr<UAttributeSet>> GrantedAttributeSets;
};

/** Data asset that grants gameplay abilities, gameplay effects, and attribute sets to an ability system component. */
UCLASS(BlueprintType, Const)
class SKYABILITYSYSTEM_API USkyAbilitySet : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Grants the set to the ability system component. Does nothing without authority. OutGrantedHandles may be null. */
	void GiveToAbilitySystem(UAbilitySystemComponent* AbilitySystemComponent, FSkyAbilitySetGrantedHandles* OutGrantedHandles, UObject* SourceObject = nullptr) const;

protected:
	/** Gameplay abilities that the set grants. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Abilities", meta = (TitleProperty = "Ability"))
	TArray<FSkyAbilitySetGameplayAbility> GrantedGameplayAbilities;

	/** Gameplay effects that the set applies. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effects", meta = (TitleProperty = "GameplayEffect"))
	TArray<FSkyAbilitySetGameplayEffect> GrantedGameplayEffects;

	/** Attribute sets that the set adds. */
	UPROPERTY(EditDefaultsOnly, Category = "Attribute Sets", meta = (TitleProperty = "AttributeSet"))
	TArray<FSkyAbilitySetAttributeSet> GrantedAttributes;

private:
	void GiveGameplayAbilities(UAbilitySystemComponent* AbilitySystemComponent, FSkyAbilitySetGrantedHandles* OutGrantedHandles, UObject* SourceObject) const;
	void ApplyGameplayEffects(UAbilitySystemComponent* AbilitySystemComponent, FSkyAbilitySetGrantedHandles* OutGrantedHandles) const;
	void AddAttributeSets(UAbilitySystemComponent* AbilitySystemComponent, FSkyAbilitySetGrantedHandles* OutGrantedHandles) const;
};
