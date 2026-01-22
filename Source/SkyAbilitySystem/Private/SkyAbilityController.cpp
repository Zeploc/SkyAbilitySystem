// Fill out your copyright notice in the Description page of Project Settings.


#include "SkyAbilityController.h"

ASkyAbilityController::ASkyAbilityController()
{
	AbilitySystemComponent = CreateDefaultSubobject<USkyAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
}

void ASkyAbilityController::BeginPlay()
{
	Super::BeginPlay();
	AbilitySystemComponent->InitAbilityActorInfo(this, GetPawn());
}

void ASkyAbilityController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	AbilitySystemComponent->InitAbilityActorInfo(this, InPawn);
}

UAbilitySystemComponent* ASkyAbilityController::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ASkyAbilityController::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	AbilitySystemComponent->GetOwnedGameplayTags(TagContainer);
}