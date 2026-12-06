// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LGTestActor.generated.h"

class UStaticMeshComponent;
UCLASS()
class LOSTGRAVEYARD_API ALGTestActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALGTestActor();

protected:
	// Velocità di rotazione, in gradi al secondo
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Test", meta = (ClampMin = "0"))
	float RotationSpeed = 90.0f;

	/** La mesh che vediamo girare */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Test")
	TObjectPtr<UStaticMeshComponent> Mesh;

	// Contatore per il numero di giri completati
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Test")
	int32 TurnCount = 0;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Chiamato a ogni giro completo: il comportamento viene definito dal Blueprint figlio.
	UFUNCTION(BlueprintImplementableEvent, Category = "Test")
	void OnFullTurn();

private: 
	// Gradi fatti nel giro in corso (solo c++)
	float TurnProgress = 0.f;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Cambia la velocità di rotazione dell'attore
	UFUNCTION(BlueprintCallable, Category = "Test")
	void SetRotationSpeed(float NewSpeed);

	// Restituisce i secondi che servono per un giro completo
	UFUNCTION(BlueprintPure, Category = "Test")
	float GetSecondsPerTurn() const;

	void LogWords();
};
