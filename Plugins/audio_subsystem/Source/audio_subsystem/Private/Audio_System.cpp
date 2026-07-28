// Fill out your copyright notice in the Description page of Project Settings.

#include "Audio_System.h"
#include "Audio_Settings.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

void UAudioSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	const UAudio_Settings* settings = GetDefault<UAudio_Settings>();

	if (settings)
	{
		if (!settings->Master.IsNull())
			LoadedMasterClass = settings->Master.LoadSynchronous();
		else LoadedMasterClass = NULL;

		if (!settings->Music.IsNull())
			LoadedMusicClass = settings->Music.LoadSynchronous();
		else LoadedMusicClass = NULL;

		if (!settings->SFX.IsNull())
			LoadedSFXClass = settings->SFX.LoadSynchronous();
		else LoadedSFXClass = NULL;

		if (!settings->AudioMixer.IsNull())
			LoadedMainMix = settings->AudioMixer.LoadSynchronous();
		else LoadedMainMix = NULL;
	}
}

void UAudioSystem::Deinitialize()
{
	if (LoadedMainMix && GetWorld())
	{
		UGameplayStatics::PopSoundMixModifier(GetWorld(), LoadedMainMix);
	}
}

void UAudioSystem::PlayMusic(USoundBase* NewMusic, float FadeInTime)
{

	if (!NewMusic || !GetWorld()) return;

	if (ActiveMusicComponent && ActiveMusicComponent->IsPlaying())
	{
		ActiveMusicComponent->Stop();
	}

	UAudioComponent* NewMusicComp = UGameplayStatics::SpawnSound2D(
		GetWorld(),
		NewMusic,
		1.0f,
		1.0f,
		0.0f,
		nullptr,
		false,
		false
	);

	if (NewMusicComp) 
	{
		ActiveMusicComponent = NewMusicComp;

		if (FadeInTime > 0.0f)
		{
			ActiveMusicComponent->FadeIn(FadeInTime, 1.0f);
		}
		else
		{
			ActiveMusicComponent->Play();
		}
	}

}

void UAudioSystem::StopMusic(float FadeOutTime)
{
	if (ActiveMusicComponent && ActiveMusicComponent->IsPlaying())
	{
	
		if (FadeOutTime > 0.0f) 
		{
			ActiveMusicComponent->FadeOut(FadeOutTime, 0.0f);
		}
		else 
		{
			ActiveMusicComponent->Stop();
		}
		ActiveMusicComponent = nullptr;
	}


}

USoundBase* UAudioSystem::GetCurrentAudio() const
{

	if(ActiveMusicComponent && ActiveMusicComponent->IsPlaying())
	{
		return ActiveMusicComponent->GetSound();
	}

	return nullptr;
}

void UAudioSystem::CrossfadeMusic(USoundBase* NewMusic, float FadeTime)
{

	if (!NewMusic || !GetWorld()) return;

	if (ActiveMusicComponent && ActiveMusicComponent->IsPlaying()) 
	{
		ActiveMusicComponent->FadeOut(FadeTime, 0.0f);
	}

	UAudioComponent* NewMusicComp = UGameplayStatics::SpawnSound2D(
		GetWorld(),
		NewMusic,
		1.0f,
		1.0f,
		0.0f,
		nullptr,
		false,
		false
	);

	if (NewMusicComp) 
	{
		NewMusicComp->FadeIn(FadeTime, 1.0f);

		ActiveMusicComponent = NewMusicComp;
	}

}

void UAudioSystem::EnsureMixIsActive()
{
	if (LoadedMainMix && GetWorld())
	{
		UGameplayStatics::PushSoundMixModifier(GetWorld(), LoadedMainMix);
	}
}

void UAudioSystem::SetMasterVol(float volume)
{
	MasterVolume = FMath::Clamp(volume, 0.001f, 1.0f);

	if (LoadedMainMix && LoadedMasterClass && GetWorld())
	{

		EnsureMixIsActive();

		UGameplayStatics::SetSoundMixClassOverride(
			GetWorld(),
			LoadedMainMix,
			LoadedMasterClass,
			MasterVolume,
			1.0f,
			0.1f,
			true
		);
	}
}

void UAudioSystem::SetMusicVol(float volume)
{
	MusicVolume = FMath::Clamp(volume, 0.001f, 1.0f);

	if (LoadedMainMix && LoadedMusicClass && GetWorld())
	{

		EnsureMixIsActive();

		UGameplayStatics::SetSoundMixClassOverride(
			GetWorld(),
			LoadedMainMix,
			LoadedMusicClass,
			MusicVolume,
			1.0f,
			0.1f,
			true
		);
	}
}

void UAudioSystem::SetSFXVol(float volume)
{
	SFXVolume = FMath::Clamp(volume, 0.001f, 1.0f);

	if (LoadedMainMix && LoadedSFXClass && GetWorld())
	{

		EnsureMixIsActive();

		UGameplayStatics::SetSoundMixClassOverride(
			GetWorld(),
			LoadedMainMix,
			LoadedSFXClass,
			SFXVolume,
			1.0f,
			0.1f,
			true
		);
	}
}
