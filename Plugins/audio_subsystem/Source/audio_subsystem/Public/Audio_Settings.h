// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"
#include "Audio_Settings.generated.h"

/**
 * 
 */
UCLASS(Config = Game, defaultconfig, meta = (DisplayName = "Audio System Settings"))
class AUDIO_SUBSYSTEM_API UAudio_Settings : public UDeveloperSettings
{
	GENERATED_BODY()
public:
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Audio Mixer")
	TSoftObjectPtr<USoundMix> AudioMixer;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Audio Class")
	TSoftObjectPtr<USoundClass> Master;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Audio Class")
	TSoftObjectPtr<USoundClass> Music;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Audio Class")
	TSoftObjectPtr<USoundClass> SFX;
};
