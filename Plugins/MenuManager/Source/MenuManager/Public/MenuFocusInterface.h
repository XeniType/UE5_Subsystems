// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Components/Widget.h"
#include "MenuFocusInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UMenuFocusInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 *
 */
class MENUMANAGER_API IMenuFocusInterface
{
	GENERATED_BODY()

public:
	// BlueprintNativeEvent allows the user to implement this directly in their Widget Blueprint
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "UI|Focus")
	UWidget* GetFirstFocusableWidget();
};
