// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayTagContainer.h"
#include "Blueprint/UserWidget.h"
#include "MenuManagerSubsystem.generated.h"

/**
 *
 */
UCLASS()
class MENUMANAGER_API UMenuManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "UI|Menus")
	void RegisterMenuClass(FGameplayTag MenuTag, TSoftClassPtr<UUserWidget> MenuClass);

	UFUNCTION(BlueprintCallable, Category = "UI|Menus", meta = (Categories = "Menu"))
	void PushMenu(FGameplayTag MenuTag);

	UFUNCTION(BlueprintCallable, Category = "UI|Menus", meta = (Categories = "Menu"))
	void PopMenu();

	// Clears the history and forces a state (good for exiting all menus)
	UFUNCTION(BlueprintCallable, Category = "UI|Menus", meta = (Categories = "Menu"))
	void ClearAndSetMenu(FGameplayTag MenuTag);

	// Getters
	UFUNCTION(BlueprintPure, Category = "UI|Menus", meta = (Categories = "Menu"))
	FGameplayTag GetCurrentMenuState() const { return CurrentMenuState; }

	UFUNCTION(BlueprintPure, Category = "UI|HUD", meta = (Categories = "HUD"))
	FGameplayTag GetCurrentHUDState() const { return CurrentHUDState; }

	UFUNCTION(BlueprintPure, Category = "UI|HUD", meta = (Categories = "PopUp"))
	FGameplayTag GetCurrentPopupState() const { return CurrentPopupState; }

	UFUNCTION(BlueprintCallable, Category = "UI|HUD", meta = (Categories = "HUD"))
	void ShowHUD(FGameplayTag HUDTag);

	UFUNCTION(BlueprintCallable, Category = "UI|HUD", meta = (Categories = "HUD"))
	void HideHUD();

	UFUNCTION(BlueprintCallable, Category = "UI|PopUp", meta = (Categories = "PopUp"))
	void ShowPopup(FGameplayTag PopupTag);

	UFUNCTION(BlueprintCallable, Category = "UI|PopUp", meta = (Categories = "PopUp"))
	void HidePopup();

private:
	UPROPERTY()
	FGameplayTag CurrentMenuState;

	UPROPERTY()
	FGameplayTag CurrentHUDState;

	UPROPERTY()
	FGameplayTag CurrentPopupState;

	UPROPERTY()
	TArray<FGameplayTag> MenuHistory;

	UPROPERTY()
	TMap<FGameplayTag, TSoftClassPtr<UUserWidget>> MenuClassRegistry;

	UPROPERTY()
	TMap<FGameplayTag, UUserWidget*> InstantiatedMenus;

	void ShowMenuWidget(FGameplayTag StMenuTagate);
	void HideMenuWidget(FGameplayTag MenuTag);
	void UpdateInputAndFocus();

	APlayerController* GetPlayerController() const;
};
