// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayBehavior.h"
#include "SkirmishBotStationBehavior.generated.h"

class ACharacter;
class UAnimMontage;
class USkirmishBotNeedsComponent;

// Plays the station montage, applies the station, then ends the behavior
UCLASS(Abstract)
class AI_CPP_API USkirmishBotStationBehavior : public UGameplayBehavior
{
	GENERATED_BODY()
	
public:
	virtual bool Trigger(AActor& Avatar, const UGameplayBehaviorConfig* Config, AActor* SmartObjectOwner) override;

	virtual void EndBehavior(AActor& Avatar, const bool bInterrupted) override;

protected:
	// Each use gets its own behavior object, so it can remember who is using it
	virtual bool NeedsInstance(const UGameplayBehaviorConfig* Config) const override;

	// What the station gives - each station type overrides this
	virtual void ApplyStation(USkirmishBotNeedsComponent& SkirmishBotNeeds) const;

	void OnMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UPROPERTY(EditDefaultsOnly, Category = "Station")
	TObjectPtr<UAnimMontage> StationMontage;

	// The character using the station - cleared when the behavior ends
	UPROPERTY()
	TObjectPtr<ACharacter> StationCharacter;

};

UCLASS()
class AI_CPP_API USkirmishBotHealthStationBehavior : public USkirmishBotStationBehavior
{
	GENERATED_BODY()

protected:
	virtual void ApplyStation(USkirmishBotNeedsComponent& SkirmishBotNeeds) const override;

};

UCLASS()
class AI_CPP_API USkirmishBotAmmoStationBehavior : public USkirmishBotStationBehavior
{
	GENERATED_BODY()

protected:
	virtual void ApplyStation(USkirmishBotNeedsComponent& SkirmishBotNeeds) const override;

};
