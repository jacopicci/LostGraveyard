// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/LGBlueprintLibrary.h"

TArray<float> ULGBlueprintLibrary::MakeRandomFloatArray(int32 Count, float Min, float Max)
{
	TArray<float> Result;
	Result.Reserve(FMath::Max(Count, 0));

	for (int32 Index = 0; Index < Count; Index++)
	{
		Result.Add(FMath::FRandRange(Min, Max));
	}
	return Result;
}