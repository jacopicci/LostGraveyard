// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/LGHealthComponent.h"

// Sets default values for this component's properties
ULGHealthComponent::ULGHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void ULGHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentEnergy = MaxEnergy;
	CurrentLives = MaxLives;
	// ...
	
}

void ULGHealthComponent::AddEnergy(float Amount)
{
	if (CurrentLives <= 0)
	{
		return;
	}
	CurrentEnergy = FMath::Clamp(CurrentEnergy + Amount, 0.f, MaxEnergy);
	OnHealthChanged.Broadcast(CurrentEnergy, CurrentLives);
}

void ULGHealthComponent::RemoveEnergy(float Amount)
{
	if (CurrentLives <= 0)
	{
		return;
	}
	CurrentEnergy = FMath::Clamp(CurrentEnergy - Amount, 0.f, MaxEnergy);
	
	if (CurrentEnergy <= 0)
	{
		CurrentLives--;
		OnLiveRemoved.Broadcast(CurrentLives);

		if (CurrentLives > 0)
		{
			CurrentEnergy = MaxEnergy;

		}
		else
		{
			OnDied.Broadcast();
		}
	}

	OnHealthChanged.Broadcast(CurrentEnergy, CurrentLives);
}

