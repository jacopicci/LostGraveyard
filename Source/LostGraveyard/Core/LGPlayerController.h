// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LGPlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
class UUserWidget;
/**
 * 
 */
UCLASS()
class LOSTGRAVEYARD_API ALGPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "Input")
	void TogglePause();
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;
	UPROPERTY()
	TObjectPtr<UUserWidget> PauseMenu;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> PauseMenuClass;

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	
};
