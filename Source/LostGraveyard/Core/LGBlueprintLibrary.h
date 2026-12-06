// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "LGBlueprintLibrary.generated.h"

/**
 * 
 */
UCLASS()
class LOSTGRAVEYARD_API ULGBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Graveryard")
	static TArray<float> MakeRandomFloatArray(int32 Count, float Min, float Max);
};
