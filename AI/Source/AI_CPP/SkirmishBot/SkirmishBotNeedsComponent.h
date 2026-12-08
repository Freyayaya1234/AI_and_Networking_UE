// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SkirmishBotNeedsComponent.generated.h"


UCLASS( ClassGroup=(AI), meta=(BlueprintSpawnableComponent) )
class AI_CPP_API USkirmishBotNeedsComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USkirmishBotNeedsComponent();

	UFUNCTION(BlueprintCallable, Category = "Needs")
	void RestoreHealth();

	UFUNCTION(BlueprintCallable, Category = "Needs")
	void RefillAmmo();

	// 0 = empty, 1 = full
	UFUNCTION(BlueprintPure, Category = "Needs")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintPure, Category = "Needs")
	float GetAmmoPercent() const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, Category = "Needs", meta = (ClampMin = "1.0"))
	float MaxHealth = 100.f;

	UPROPERTY(VisibleAnywhere, Category = "Needs")
	float Health = 0.f;

	UPROPERTY(EditAnywhere, Category = "Needs", meta = (ClampMin = "1.0"))
	float MaxAmmo = 30.f;

	UPROPERTY(VisibleAnywhere, Category = "Needs")
	float Ammo = 0.f;

	// Testing only : health and ammo go down over time until combat is added
	UPROPERTY(EditAnywhere, Category = "Needs|Testing")
	bool bDrainForTesting = true;

	UPROPERTY(EditAnywhere, Category = "Needs|Testing", meta = (EditCondition = "bDrainForTesting"))
	float HealthDrainPerSecond = 4.f;

	UPROPERTY(EditAnywhere, Category = "Needs|Testing", meta = (EditCondition = "bDrainForTesting"))
	float AmmoDrainPerSecond = 1.f;

};
