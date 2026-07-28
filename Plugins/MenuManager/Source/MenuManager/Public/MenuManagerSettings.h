// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "MenuManagerSubsystem.h"
#include "MenuManagerSettings.generated.h"

/**
 *
 */
UCLASS(Config = Game, defaultconfig, meta = (DisplayName = "Menu Manager"))
class MENUMANAGER_API UMenuManagerSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UPROPERTY(Config, EditAnywhere, Category = "UI Configuration", meta = (Categories = "Menu,HUD,PopUp"))
	TMap<FGameplayTag, TSoftClassPtr<UUserWidget>> MenuRegistry;
};
