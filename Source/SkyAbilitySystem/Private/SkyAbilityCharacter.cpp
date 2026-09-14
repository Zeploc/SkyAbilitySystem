// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyAbilityCharacter.h"

#include "SkyAbilitySystemComponent.h"

ASkyAbilityCharacter::ASkyAbilityCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	AbilitySystemComponent = CreateDefaultSubobject<USkyAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void ASkyAbilityCharacter::BeginPlay()
{
	// Grant before Super::BeginPlay so the Blueprint BeginPlay can use the abilities.
	for (const USkyAbilitySet* AbilitySet : AbilitySets)
	{
		if (AbilitySet != nullptr)
		{
			AbilitySet->GiveToAbilitySystem(AbilitySystemComponent, &GrantedAbilitySetHandles, this);
		}
	}

	Super::BeginPlay();
}

void ASkyAbilityCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GrantedAbilitySetHandles.TakeFromAbilitySystem(AbilitySystemComponent);

	Super::EndPlay(EndPlayReason);
}

UAbilitySystemComponent* ASkyAbilityCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ASkyAbilityCharacter::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	AbilitySystemComponent->GetOwnedGameplayTags(TagContainer);
}