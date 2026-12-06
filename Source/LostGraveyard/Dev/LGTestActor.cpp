// Fill out your copyright notice in the Description page of Project Settings.


#include "Dev/LGTestActor.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"
#include "TimerManager.h"
// Sets default values
ALGTestActor::ALGTestActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
}

// Called when the game starts or when spawned
void ALGTestActor::BeginPlay()
{
	Super::BeginPlay();
	// Imposta la rotazione iniziale dell'attore a 20 gradi sull'asse X
	AddActorLocalRotation(FRotator(20.0f, 0.0f, 0.0f));
	LogWords();
}

// Called every frame
void ALGTestActor::Tick(float DeltaTime)
{
	// Ruota l'attore attorno all'asse Y (verticale) in base alla RotationSpeed e al DeltaTime
	AddActorWorldRotation(FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f));
	Super::Tick(DeltaTime);
	// Rotazione in gradi attuale in questo frame
	float CurrentRotationSpeed = RotationSpeed * DeltaTime;
	// Aggiunge a TurnProgress la rotazione fatta in questo frame
	TurnProgress += CurrentRotationSpeed;
	if (TurnProgress >= 360.f)
	{
		// Se TurnProgress supera 360 gradi, significa che abbiamo completato un giro, quindi incrementiamo TurnCount
		TurnCount++;
		// Resetta TurnProgress per il prossimo giro
		TurnProgress -= 360.f;
		// Chiama l'evento Blueprint per notificare il completamento di un giro
		OnFullTurn();
	}
}
// Cambia la velocità di rotazione dell'attore
void ALGTestActor::SetRotationSpeed(float NewSpeed)
{
	// Assicura che la velocità di rotazione non sia negativa
	RotationSpeed = FMath::Max(NewSpeed, 0.0f);
}

// Restituisce i secondi che servono per un giro completo
float ALGTestActor::GetSecondsPerTurn() const
{
	// Calcola il tempo necessario per completare un giro completo in secondi, ma non divide per 0
	return RotationSpeed > 0 ? 360 / RotationSpeed : 0;
}

// TESTING
void ALGTestActor::LogWords()
{
	const TArray<FString> Words = { TEXT("uno"), TEXT("due"), TEXT("tre") };

	for (int32 Index = 0; Index < Words.Num(); ++Index)
	{
		UE_LOG(LogTemp, Display, TEXT("Parola %d: %s"), Index, *Words[Index]);
	}
}
