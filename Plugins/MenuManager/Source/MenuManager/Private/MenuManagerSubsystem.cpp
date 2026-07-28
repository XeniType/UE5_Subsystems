// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuManagerSubsystem.h"
#include "MenuManagerSettings.h"
#include "MenuFocusInterface.h"

void UMenuManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	CurrentMenuState = FGameplayTag::EmptyTag;

	const UMenuManagerSettings* DefaultSettings = GetDefault<UMenuManagerSettings>();
	if (DefaultSettings)
	{
		MenuClassRegistry = DefaultSettings->MenuRegistry;
	}
}

void UMenuManagerSubsystem::Deinitialize()
{
	MenuHistory.Empty();
	Super::Deinitialize();
}

void UMenuManagerSubsystem::RegisterMenuClass(FGameplayTag MenuTag, TSoftClassPtr<UUserWidget> MenuClass)
{
	if (!MenuClass.IsNull())
	{
		MenuClassRegistry.Add(MenuTag, MenuClass);
	}
}

void UMenuManagerSubsystem::PushMenu(FGameplayTag MenuTag)
{
	if (CurrentMenuState == MenuTag || !MenuTag.IsValid()) return;

	FGameplayTag PreviousState = CurrentMenuState;

	// Hide the current menu and push it to history
	if (CurrentMenuState.IsValid()) {
		HideMenuWidget(CurrentMenuState);
		MenuHistory.Push(CurrentMenuState);

		UE_LOG(LogTemp, Warning, TEXT("MenuManager: Pushed state %s to history. History size is now: %d"), *CurrentMenuState.ToString(), MenuHistory.Num());
	}

	CurrentMenuState = MenuTag;

	// Show the new menu and steal focus
	ShowMenuWidget(CurrentMenuState);
	UpdateInputAndFocus();
}

void UMenuManagerSubsystem::PopMenu()
{

	UE_LOG(LogTemp, Warning, TEXT("MenuManager: PopMenu called. History size: %d"), MenuHistory.Num());
	FGameplayTag StateToLoad = FGameplayTag::EmptyTag;

	if (MenuHistory.Num() > 0)
	{
		StateToLoad = MenuHistory.Pop();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("MenuManager: Cannot PopMenu, history is empty!"));
	}

	if (CurrentMenuState != StateToLoad)
	{
		HideMenuWidget(CurrentMenuState);

		CurrentMenuState = StateToLoad;

		if (CurrentMenuState.IsValid())
		{
			ShowMenuWidget(CurrentMenuState);
			UE_LOG(LogTemp, Warning, TEXT("MenuManager: Successfully popped back to state %s"), *CurrentMenuState.ToString());
		}

		UpdateInputAndFocus();

		// OnMenuStateChange.Broadcast(CurrentMenuState, PreviousState);
	}
}

void UMenuManagerSubsystem::ClearAndSetMenu(FGameplayTag MenuTag)
{
	if (CurrentMenuState.IsValid())
	{
		HideMenuWidget(CurrentMenuState);
	}

	MenuHistory.Empty();
	CurrentMenuState = MenuTag;

	if (CurrentMenuState.IsValid())
	{
		ShowMenuWidget(CurrentMenuState);
	}

	UpdateInputAndFocus();
}

void UMenuManagerSubsystem::ShowHUD(FGameplayTag HUDTag)
{
	if (!HUDTag.IsValid()) return;

	if (CurrentHUDState.IsValid() && CurrentHUDState != HUDTag)
	{
		HideHUD();
	}

	CurrentHUDState = HUDTag;

	UUserWidget* HUDWidget = nullptr;

	if (UUserWidget** FoundWidget = InstantiatedMenus.Find(HUDTag))
	{
		HUDWidget = *FoundWidget;
	}
	else if (TSoftClassPtr<UUserWidget>* FoundSoftClass = MenuClassRegistry.Find(HUDTag))
	{
		APlayerController* PC = GetPlayerController();
		if (PC && !FoundSoftClass->IsNull())
		{
			UClass* LoadedClass = FoundSoftClass->LoadSynchronous();
			if (LoadedClass)
			{
				HUDWidget = CreateWidget<UUserWidget>(PC, LoadedClass);
				InstantiatedMenus.Add(HUDTag, HUDWidget);
			}
		}
	}

	if (HUDWidget)
	{
		if (!HUDWidget->IsInViewport())
		{
			HUDWidget->AddToViewport(0);
		}
		HUDWidget->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
}

void UMenuManagerSubsystem::HideHUD()
{
	if (CurrentHUDState.IsValid())
	{
		if (UUserWidget** FoundWidget = InstantiatedMenus.Find(CurrentHUDState))
		{
			if (*FoundWidget)
			{
				(*FoundWidget)->SetVisibility(ESlateVisibility::Hidden);
			}
		}
		CurrentHUDState = FGameplayTag::EmptyTag;
	}
}

void UMenuManagerSubsystem::ShowPopup(FGameplayTag PopupTag)
{
	if (!PopupTag.IsValid()) return;

	if (CurrentPopupState.IsValid() && CurrentPopupState != PopupTag)
	{
		HideHUD();
	}

	CurrentPopupState = PopupTag;

	UUserWidget* PopupWidget = nullptr;

	if (UUserWidget** FoundWidget = InstantiatedMenus.Find(PopupTag))
	{
		PopupWidget = *FoundWidget;
	}
	else if (TSoftClassPtr<UUserWidget>* FoundSoftClass = MenuClassRegistry.Find(PopupTag))
	{
		APlayerController* PC = GetPlayerController();
		if (PC && !FoundSoftClass->IsNull())
		{
			UClass* LoadedClass = FoundSoftClass->LoadSynchronous();
			if (LoadedClass)
			{
				PopupWidget = CreateWidget<UUserWidget>(PC, LoadedClass);
				InstantiatedMenus.Add(PopupTag, PopupWidget);
			}
		}
	}

	if (PopupWidget)
	{
		if (!PopupWidget->IsInViewport())
		{
			PopupWidget->AddToViewport(100);
		}
		PopupWidget->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}

	UpdateInputAndFocus();
}

void UMenuManagerSubsystem::HidePopup()
{
	if (CurrentPopupState.IsValid())
	{
		// Re-use your existing hide logic
		HideMenuWidget(CurrentPopupState);
		CurrentPopupState = FGameplayTag::EmptyTag;

		// This is crucial: it returns focus to the underlying menu!
		UpdateInputAndFocus();
	}
}

void UMenuManagerSubsystem::ShowMenuWidget(FGameplayTag MenuTag)
{
	if (!MenuTag.IsValid()) return;

	UUserWidget* WidgetToShow = nullptr;

	// 1. Check if we already created it
	if (UUserWidget** FoundWidget = InstantiatedMenus.Find(MenuTag))
	{
		WidgetToShow = *FoundWidget;
	}
	// 2. If not, find the soft class pointer in the registry
	else if (TSoftClassPtr<UUserWidget>* FoundSoftClass = MenuClassRegistry.Find(MenuTag))
	{
		APlayerController* PC = GetPlayerController();
		if (PC && !FoundSoftClass->IsNull())
		{
			UClass* LoadedClass = FoundSoftClass->LoadSynchronous();
			if (LoadedClass)
			{
				WidgetToShow = CreateWidget<UUserWidget>(PC, LoadedClass);
				InstantiatedMenus.Add(MenuTag, WidgetToShow);
			}
		}
	}

	// 3. Add to viewport
	if (WidgetToShow)
	{
		if (!WidgetToShow->IsInViewport())
		{
			WidgetToShow->AddToViewport();
		}
		WidgetToShow->SetVisibility(ESlateVisibility::Visible);
	}
}

void UMenuManagerSubsystem::HideMenuWidget(FGameplayTag MenuTag)
{
	if (UUserWidget** FoundWidget = InstantiatedMenus.Find(MenuTag))
	{
		if (*FoundWidget)
		{
			(*FoundWidget)->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

void UMenuManagerSubsystem::UpdateInputAndFocus()
{
	APlayerController* PC = GetPlayerController();
	if (!PC) return;

	if (!CurrentMenuState.IsValid())
	{
		// No menus open -> Give control back to the game
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
		PC->SetPause(false);
	}
	else
	{
		// Menus open -> Lock control to UI and show cursor
		FInputModeUIOnly InputMode;

		// Give the active widget hardware focus so gamepads/keyboards work instantly
		if (UUserWidget** ActiveWidgetPtr = InstantiatedMenus.Find(CurrentMenuState))
		{
			UUserWidget* ActiveWidget = *ActiveWidgetPtr;
			TSharedPtr<SWidget> SlateWidgetToFocus = ActiveWidget->TakeWidget();

			// Check if the developer implemented our Interface on this menu
			if (ActiveWidget->Implements<UMenuFocusInterface>())
			{
				// Call the interface function safely
				UWidget* SpecificButton = IMenuFocusInterface::Execute_GetFirstFocusableWidget(ActiveWidget);
				if (SpecificButton)
				{
					SlateWidgetToFocus = SpecificButton->TakeWidget();
				}
			}

			InputMode.SetWidgetToFocus(SlateWidgetToFocus);
		}

		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = true;
		PC->SetPause(true);
	}
}

APlayerController* UMenuManagerSubsystem::GetPlayerController() const
{
	// If using GameInstanceSubsystem:
	if (UGameInstance* GI = GetGameInstance())
	{
		return GI->GetFirstLocalPlayerController();
	}
	return nullptr;

	// NOTE: If you changed your base class to ULocalPlayerSubsystem, use this instead:
	// return GetLocalPlayer()->GetPlayerController(GetWorld());
}