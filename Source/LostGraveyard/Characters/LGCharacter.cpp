// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/LGCharacter.h"
#include "Components/LGHealthComponent.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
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
	if (HealthComponent && HitInfo.HitType == ELGHitType::Damage)
	{
		HealthComponent->RemoveEnergy(HitInfo.Amount);
	}
}
void ALGCharacter::ApplyMeleeHit(float Damage)
{
	// Definire i parametri di range e raggio dell'attacco
	const float Radius = 50.f;
	const float Range = 100.f;
	const FVector Start = GetActorLocation();
	const FVector End = Start + GetActorForwardVector() * Range;

	// Colpisce solamente i pawn, esclude se stesso dalla collisione
	FCollisionObjectQueryParams ObjectParams(ECC_Pawn);
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	// Esegue un sweep per rilevare gli attori colpiti
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByObjectType(Hits, Start, End, FQuat::Identity, ObjectParams, FCollisionShape::MakeSphere(Radius), Params);
	DrawDebugSphere(GetWorld(), End, Radius, 12, FColor::Red, false, 1.f);

	// Crea un FLGHitInfo per rappresentare il colpo
	FLGHitInfo HitInfo;
	HitInfo.Amount = Damage;
	HitInfo.HitType = ELGHitType::Damage;
	HitInfo.Duration = 0;
	HitInfo.Instigator = this;

	// Per ogni attore colpito, chiama la funzione TakeHit se implementa l'interfaccia ILGDamagable e se non è già stato colpito in questo attacco
	TArray<AActor*> HitActors;
	for (const FHitResult& Hit : Hits)
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && HitActor->Implements<ULGDamagable>() && !HitActors.Contains(HitActor))
		{
			HitActors.Add(HitActor);
			ILGDamagable::Execute_TakeHit(HitActor, HitInfo);
		}
	}

}