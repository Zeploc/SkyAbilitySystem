// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayTagAssetInterface.h"
#include "SkyAbilitySystemInterface.h"
#include "SkyAbilitySet.h"
#include "SkyAbilityCharacter.generated.h"

class USkyAbilitySystemComponent;

UCLASS()
class SKYABILITYSYSTEM_API ASkyAbilityCharacter : public ACharacter, public ISkyAbilitySystemInterface , public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	ASkyAbilityCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
		
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "AbilitySystem")
	TObjectPtr<USkyAbilitySystemComponent> AbilitySystemComponent;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Ability sets that the character grants to itself at BeginPlay. */
	UPROPERTY(EditDefaultsOnly, Category = "AbilitySystem")
	TArray<TObjectPtr<const USkyAbilitySet>> AbilitySets;

private:
	UPROPERTY()
	FSkyAbilitySetGrantedHandles GrantedAbilitySetHandles;
};
