// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/LGCharacter.h"
#include "Components/LGHealthComponent.h"

// Sets default values
ALGCharacter::ALGCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	HealthComponent = CreateDefaultSubobject<ULGHealthComponent>(TEXT("HealthComponent"));
}

// Called when the game starts or when spawned
void ALGCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALGCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ALGCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ALGCharacter::DebugHit(float Amount)
{
	FLGHitInfo HitInfo;
	HitInfo.Amount = Amount;
	HitInfo.HitType = ELGHitType::Damage;
	HitInfo.Instigator = this;

	ILGDamagable::Execute_TakeHit(this, HitInfo);
}

void ALGCharacter::TakeHit_Implementation(const FLGHitInfo& HitInfo)
{
	if (HealthComponent && HitInfo.HitType != ELGHitType::Scare)
	{
		HealthComponent->RemoveEnergy(HitInfo.Amount);
	}
}
