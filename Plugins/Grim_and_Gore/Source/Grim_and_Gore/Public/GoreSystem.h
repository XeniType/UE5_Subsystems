// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GoreSystem.generated.h"

/**
 *
 */
UCLASS()
class GRIM_AND_GORE_API UGoreSystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "Gore")
	void SpawnSplatter(const FHitResult& Hit, FVector Velocity);

protected:

	UPROPERTY(EditAnywhere, Category = "Gore")
	TSoftObjectPtr<class UMaterialInterface> BloodMaterialPath;

	UPROPERTY(EditAnywhere, Category = "Gore")
	TArray<TObjectPtr<class UMaterialInterface>> LoadedBloodMaterials;

	UPROPERTY(EditAnywhere, Category = "Gore")
	TArray<TObjectPtr<class UMaterialInterface>> LoadedDripMaterials;

	UPROPERTY(EditAnywhere, Category = "Gore")
	TObjectPtr<class UNiagaraSystem> LoadedBloodVFX;

private:

};
