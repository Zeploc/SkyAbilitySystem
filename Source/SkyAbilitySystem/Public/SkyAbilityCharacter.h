// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayTagAssetInterface.h"
#include "SkyAbilitySystemInterface.h"
#include "SkyAbilityCharacter.generated.h"

class USkyAbilitySystemComponent;

UCLASS()
class SKYABILITYSYSTEM_API ASkyAbilityCharacter : public ACharacter, public ISkyAbilitySystemInterface , public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties.
	// Takes an FObjectInitializer so derived classes can inject replacement subobjects
	// (e.g. a custom UCharacterMovementComponent) via SetDefaultSubobjectClass. The default
	// argument keeps the previous parameterless construction contract intact.
	ASkyAbilityCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
		
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "AbilitySystem")
	TObjectPtr<USkyAbilitySystemComponent> AbilitySystemComponent;

};
