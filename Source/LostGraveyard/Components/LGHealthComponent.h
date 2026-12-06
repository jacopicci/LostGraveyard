// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LGHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLGOnDiedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FLGOnHealthChangedSignature, float, CurrentHealth, int32, CurrentLives);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLGOnLiveRemovedSignature, int32, CurrentLives);
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LOSTGRAVEYARD_API ULGHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULGHealthComponent();

	/** Energia Massima: nell'HUD del GDD è percentuale*/
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Health", meta = (ClampMin = "1"))
	float MaxEnergy = 100.f;
	
	/** Numero Massimo di vite a inizio partita*/
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Health", meta = (ClampMin = "1"))
	int32 MaxLives = 3;
	// Chiamato quando il personaggio muore, non passa parametri
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FLGOnDiedSignature OnDied;
	// Chiamato alla variazione di energia o vite, passa come parametri l'energia e le vite attuali
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FLGOnHealthChangedSignature OnHealthChanged;
	// Chiamato quando il personaggio perde una vita, passa come parametro le vite attuali
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FLGOnLiveRemovedSignature OnLiveRemoved;
	// Aggiunge energia al personaggio, se l'energia supera MaxEnergy viene settata a MaxEnergy
	UFUNCTION(BlueprintCallable, Category = "Health")
	void AddEnergy(float Amount);
	// Rimuove energia al personaggio, se l'energia scende a 0, il personaggio perde una vita e l'energia viene resettata a MaxEnergy
	UFUNCTION(BlueprintCallable, Category = "Health")
	void RemoveEnergy(float Amount);
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	/** Energia attuale del personaggio*/
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Health", meta = (AllowPrivateAccess = "true"))
	float CurrentEnergy;
	/** Vite rimaste */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Health", meta = (AllowPrivateAccess = "true"))
	int32 CurrentLives = 0;
};
