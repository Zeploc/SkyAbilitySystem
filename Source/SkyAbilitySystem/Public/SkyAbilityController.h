// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayTagAssetInterface.h"
#include "SkyAbilitySystemInterface.h"
#include "SkyAbilityController.generated.h"

/**
 * 
 */
UCLASS()
class SKYABILITYSYSTEM_API ASkyAbilityController : public APlayerController, public ISkyAbilitySystemInterface , public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	ASkyAbilityController();
	
	virtual void BeginPlay() override;

	virtual void OnPossess(APawn* InPawn) override;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
		
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "AbilitySystem")
	TObjectPtr<USkyAbilitySystemComponent> AbilitySystemComponent;
};
