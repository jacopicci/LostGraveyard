// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LGTypes.generated.h"

class AActor;
UENUM(BlueprintType)
enum class ELGHitType : uint8
{
	Damage,
	Stun,
	Scare
};

USTRUCT(BlueprintType)
struct FLGHitInfo
{
	GENERATED_BODY()
	/* Energia/Health da togliere*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hit")
	float Amount;

	/* Tipo di hit (danno, stordimento, paura)*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hit")
	ELGHitType HitType;

	/* Durata dell'effetto (per stordimento e paura)*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hit")
	float Duration;
	
	/* Attore che ha causato l'hit*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hit")
	TObjectPtr<AActor> Instigator = nullptr;
};