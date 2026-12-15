// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/LGPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"
#include "Engine/LocalPlayer.h"
#include "Blueprint/UserWidget.h"
void ALGPlayerController::BeginPlay()
{
	Super::BeginPlay();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (IsValid(Subsystem) && IsValid(DefaultMappingContext))
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}
}
void ALGPlayerController::SetupInputComponent()
{

	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);
	if (IsValid(EnhancedInput) && IsValid(PauseAction))
	{
		EnhancedInput->BindAction(PauseAction, ETriggerEvent::Started, this, &ALGPlayerController::TogglePause);
	}
}
void ALGPlayerController::TogglePause()
{
	SetPause(!IsPaused());
	if (IsPaused()) {
		if (IsValid(PauseMenuClass) && !IsValid(PauseMenu))
		{
			PauseMenu = CreateWidget<UUserWidget>(this, PauseMenuClass);
		}
		if (PauseMenu) {
			PauseMenu->AddToViewport();
		}
		SetInputMode(FInputModeGameAndUI());
		SetShowMouseCursor(true);
	}
	else {
		if (PauseMenu) {
			PauseMenu->RemoveFromParent();
		}
		SetInputMode(FInputModeGameOnly());
		SetShowMouseCursor(false);

	}
}
