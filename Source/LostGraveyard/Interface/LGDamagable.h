// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Data/LGTypes.h"
#include "LGDamagable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class ULGDamagable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class LOSTGRAVEYARD_API ILGDamagable
{
	GENERATED_BODY()

public:
	// Riceve un hit con gli effetti corrispondenti (danno, stordimento, paura)
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Hit")
	void TakeHit(const FLGHitInfo& HitInfo);
};
