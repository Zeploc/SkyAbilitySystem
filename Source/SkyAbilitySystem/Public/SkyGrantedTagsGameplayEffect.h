// Copyright Skyward Studios, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"

#include "SkyGrantedTagsGameplayEffect.generated.h"

/** Infinite gameplay effect with no modifiers. Each spec grants its dynamic granted tags until the effect is removed. */
UCLASS(NotBlueprintable)
class SKYABILITYSYSTEM_API USkyGrantedTagsGameplayEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	USkyGrantedTagsGameplayEffect();
};
