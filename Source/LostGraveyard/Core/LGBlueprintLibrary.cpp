// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/LGBlueprintLibrary.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Interface/LGDamagable.h"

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

TArray<AActor*> ULGBlueprintLibrary::ApplyHit(const UObject* WorldContextObject, FVector Start, FVector End,
	float Radius, const FLGHitInfo& HitInfo, const TArray<AActor*>& IgnoredActors)
{


	// Arrray di actor da restituire, contiene tutti gli attori colpiti dall'attacco
	TArray<AActor*> HitActors;
	// Array di struct per non colpire più volte lo stesso attore nello stesso attacco 
	TArray<FHitResult> Hits;
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);

	DrawDebugSphere(World, End, Radius, 12, FColor::Red, false, 1.f);
	DrawDebugLine(World, Start, End, FColor::Green, false, 1.f);

	FCollisionObjectQueryParams ObjectParams(ECC_Pawn);
	FCollisionQueryParams Params;
	Params.AddIgnoredActors(IgnoredActors);
	Params.AddIgnoredActor(HitInfo.Instigator.Get());

	World->SweepMultiByObjectType(Hits, Start, End, FQuat::Identity, ObjectParams, FCollisionShape::MakeSphere(Radius), Params);



	// Per ogni attore colpito, chiama la funzione TakeHit se implementa l'interfaccia ILGDamagable e se non è già stato colpito in questo attacco
	for (const FHitResult& Hit : Hits)
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && HitActor->Implements<ULGDamagable>() && !HitActors.Contains(HitActor))
		{
			HitActors.Add(HitActor);
			ILGDamagable::Execute_TakeHit(HitActor, HitInfo);
		}
	}

	return HitActors;
}