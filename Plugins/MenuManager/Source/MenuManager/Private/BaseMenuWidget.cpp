// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseMenuWidget.h"
#include "MenuFocusInterface.h"
#include "GameFramework/PlayerController.h" 
#include "Components/Widget.h"              
#include "Input/Reply.h"

FReply UBaseMenuWidget::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (APlayerController* PC = GetOwningPlayer())
	{
		// If the mouse moves, show the cursor
		if (!PC->bShowMouseCursor)
		{
			PC->bShowMouseCursor = true;
		}
	}

	return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}

FReply UBaseMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey().IsGamepadKey())
	{
		if (APlayerController* PC = GetOwningPlayer())
		{
			// If they touch the gamepad, hide the mouse
			PC->bShowMouseCursor = false;
		}

		// If nothing is focused, snap to our interface's default button
		if (!HasAnyUserFocus() || !HasFocusedDescendants())
		{
			if (Implements<UMenuFocusInterface>())
			{
				if (UWidget* ButtonToFocus = IMenuFocusInterface::Execute_GetFirstFocusableWidget(this))
				{
					ButtonToFocus->SetFocus();
				}
			}
		}
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

FReply UBaseMenuWidget::NativeOnAnalogValueChanged(const FGeometry& InGeometry, const FAnalogInputEvent& InAnalogEvent)
{
	if (InAnalogEvent.GetKey().IsGamepadKey())
	{
		if (APlayerController* PC = GetOwningPlayer())
		{
			PC->bShowMouseCursor = false;
		}
	}

	return Super::NativeOnAnalogValueChanged(InGeometry, InAnalogEvent);
}

FReply UBaseMenuWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}
