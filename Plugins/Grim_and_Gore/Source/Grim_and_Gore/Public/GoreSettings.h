// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "NiagaraSystem.h"
#include "GoreSettings.generated.h"

/**
 *
 */
UCLASS(Config = Game, defaultconfig, meta = (DisplayName = "Gore System Settings"))
class GRIM_AND_GORE_API UGoreSettings : public UDeveloperSettings
{
	GENERATED_BODY()
public:
	UPROPERTY(Config, EditAnywhere, Category = "Gore")
	TArray<TSoftObjectPtr<UMaterialInterface>> BloodMaterials;

	UPROPERTY(Config, EditAnywhere, Category = "Gore")
	TArray<TSoftObjectPtr<UMaterialInterface>> DripMaterials;

	UPROPERTY(Config, EditAnywhere, Category = "Gore")
	TSoftObjectPtr<UNiagaraSystem> BloodVFX;

};
