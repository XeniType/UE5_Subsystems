// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/Subsystem.h"
#include "Audio_System.generated.h"

class USoundMix;
class USoundClass;
class UAudioComponent;

/**
 *
 */
UCLASS()
class AUDIO_SUBSYSTEM_API UAudioSystem : public UGameInstanceSubsystem
{

	GENERATED_BODY()

public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const { return true; };

	virtual void Initialize(FSubsystemCollectionBase& Collection);

	virtual void Deinitialize();

	/* Audio Settings */

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem | Volume")
	void SetMasterVol(float volume);

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem | Volume")
	void SetMusicVol(float volume);

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem | Volume")
	void SetSFXVol(float volume);

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem | Volume")
	float MasterVol() const { return MasterVolume; };

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem | Volume")
	float MusicVol() const { return MusicVolume; };

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem | Volume")
	float SFXVol() const { return SFXVolume; };

	/* Music Settings */

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem|Music")
	void PlayMusic(USoundBase* NewMusic, float FadeInTime = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem|Music")
	void StopMusic(float FadeOutTime = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem|Music")
	USoundBase* GetCurrentAudio() const;

	UFUNCTION(BlueprintCallable, Category = "Audio Subsystem|Music")
	void CrossfadeMusic(USoundBase* NewMusic, float FadeTime = 2.0f);

private:

	void EnsureMixIsActive();

	float MasterVolume = 1.0f;
	float MusicVolume = 1.0f;
	float SFXVolume = 1.0f;

	UPROPERTY()
	TObjectPtr<USoundMix> LoadedMainMix;

	UPROPERTY()
	TObjectPtr<USoundClass> LoadedMasterClass;

	UPROPERTY()
	TObjectPtr<USoundClass> LoadedMusicClass;

	UPROPERTY()
	TObjectPtr<USoundClass> LoadedSFXClass;

	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> ActiveMusicComponent;
};
