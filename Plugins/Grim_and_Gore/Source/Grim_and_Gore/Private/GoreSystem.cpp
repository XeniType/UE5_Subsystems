// Fill out your copyright notice in the Description page of Project Settings.


#include "GoreSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Components/DecalComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "GoreSettings.h"

void UGoreSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	const UGoreSettings* Settings = GetDefault<UGoreSettings>();
	if (Settings)
	{
		for (int i = 0; i < Settings->BloodMaterials.Num(); i++) {
			LoadedBloodMaterials.Add(Settings->BloodMaterials[i].LoadSynchronous());
		}

		for (int y = 0; y < Settings->DripMaterials.Num(); y++) {
			LoadedDripMaterials.Add(Settings->DripMaterials[y].LoadSynchronous());
		}

		LoadedBloodVFX = Settings->BloodVFX.LoadSynchronous();
	}
}

void UGoreSystem::SpawnSplatter(const FHitResult& Hit, FVector Velocity)
{

	// Make sure we actually hit a component before trying to attach anything
	if (!Hit.GetComponent() || LoadedBloodMaterials.Num() <= 0) return;

	float speed = Velocity.Size();
	float Stretch = FMath::GetMappedRangeValueClamped(FVector2D(0.0f, 4000.0f), FVector2D(1.0f, 4.0f), speed);
	float BaseSize = FMath::RandRange(20.0f, 40.0f);

	float DecalDepth = 5.0f;

	// X (Depth) is fixed to 30cm, Y & Z are scaled
	FVector DecalSize = FVector(DecalDepth, BaseSize * Stretch, BaseSize * Stretch);

	// Get location and rotation directly from the Hit Result
	FVector DecalLocation = Hit.ImpactPoint;
	FRotator DecalRotation = (-Hit.ImpactNormal).Rotation();
	DecalRotation.Roll = FMath::RandRange(0.0f, 360.0f);
	float DecalLifeSpan = 15.0f;

	// Spawn and attach the decal
	UDecalComponent* SpawnedDecalComponent = UGameplayStatics::SpawnDecalAttached(
		LoadedBloodMaterials[FMath::RandRange(0, LoadedBloodMaterials.Num() - 1)],                 // The material
		DecalSize,                           // Size in cm
		Hit.GetComponent(),                  // The component we hit (e.g., the enemy's mesh)
		Hit.BoneName,                        // The specific bone we hit (vital for skeletal meshes!)
		DecalLocation,                       // Spawn location
		DecalRotation,                       // Spawn rotation
		EAttachLocation::KeepWorldPosition,  // Keep the decal exactly where the bullet hit
		DecalLifeSpan                        // Lifespan
	);

	if (LoadedBloodVFX)
	{
		FRotator BloodFlyDirection = Velocity.Rotation();

		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			LoadedBloodVFX,
			Hit.ImpactPoint,      // Spawn exactly on the bullet hole
			BloodFlyDirection,    // Blast outward
			FVector(1.0f),        // Scale
			true,                 // bAutoDestroy (cleans up memory automatically)
			true,                 // bAutoActivate
			ENCPoolMethod::None,
			true
		);
	}


	FVector TraceStart = Hit.ImpactPoint;

	FVector TraceDirection = Velocity.GetSafeNormal();

	FVector TraceEnd = TraceStart + (TraceDirection * 300.0f);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Hit.GetActor());

	FHitResult EnvironmentHit;

	if (GetWorld()->LineTraceSingleByChannel(EnvironmentHit, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
	{
		FVector EnvDecalSize = FVector(30.0f, BaseSize * 3.0f, BaseSize * 3.0f);
		FRotator EnvDecalRot = (-EnvironmentHit.ImpactNormal).Rotation();
		EnvDecalRot.Roll = FMath::RandRange(0.0f, 360.0f);

		UGameplayStatics::SpawnDecalAtLocation(
			GetWorld(),
			LoadedBloodMaterials[FMath::RandRange(0, LoadedBloodMaterials.Num() - 1)],
			EnvDecalSize,
			EnvironmentHit.ImpactPoint,
			EnvDecalRot,
			15.0f
		);
	}

	if (FMath::Abs(EnvironmentHit.ImpactNormal.Z) < 0.2f)
	{

		FRotator DripRotation = FRotationMatrix::MakeFromXZ(-EnvironmentHit.ImpactNormal, FVector::UpVector).Rotator();

		float DripWidth = FMath::RandRange(5.0f, 15.0f);
		float DripLength = FMath::RandRange(60.0f, 120.0f);
		FVector DripSize = FVector(30.0f, DripWidth, DripLength);

		FVector DripLocation = EnvironmentHit.ImpactPoint - FVector(0.0f, 0.0f, DripLength * 0.5f);

		UGameplayStatics::SpawnDecalAttached(
			LoadedDripMaterials[FMath::RandRange(0, LoadedDripMaterials.Num() - 1)],
			DripSize,
			EnvironmentHit.GetComponent(),
			NAME_None,
			DripLocation,
			DripRotation,
			EAttachLocation::KeepWorldPosition,
			15.0f
		);
	}

}
