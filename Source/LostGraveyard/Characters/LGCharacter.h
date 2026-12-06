// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/LGDamagable.h"
#include "LGCharacter.generated.h"

class ULGHealthComponent;

UCLASS()
class LOSTGRAVEYARD_API ALGCharacter : public ACharacter, public ILGDamagable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ALGCharacter();
	
	UFUNCTION(Exec)
	void DebugHit(float Amount);

	virtual void TakeHit_Implementation(const FLGHitInfo& HitInfo) override;
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ApplyMeleeHit(float Damage);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	/** Componente di salute del personaggio */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<ULGHealthComponent> HealthComponent;
};
