// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Data/LGTypes.h"
#include "LGBlueprintLibrary.generated.h"
/**
 * 
 */
UCLASS()
class LOSTGRAVEYARD_API ULGBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Graveyard")
	static TArray<float> MakeRandomFloatArray(int32 Count, float Min, float Max);
	UFUNCTION(BlueprintCallable, Category = "Graveyard", meta=(WorldContext = "WorldContextObject", AutoCreateRefTerm = "IgnoredActors"))
	static TArray<AActor*> ApplyHit(const UObject* WorldContextObject, FVector Start, FVector End, float Radius, const FLGHitInfo& HitInfo, const TArray<AActor*>& IgnoredActors);
};
