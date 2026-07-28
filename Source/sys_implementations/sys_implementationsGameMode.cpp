// Copyright Epic Games, Inc. All Rights Reserved.

#include "sys_implementationsGameMode.h"
#include "sys_implementationsCharacter.h"
#include "UObject/ConstructorHelpers.h"

Asys_implementationsGameMode::Asys_implementationsGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}
