// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SkirmishGameState.h"
#include "SkirmishEventSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEliminationEvent, const FString&, KillerName, const FString&, VictimName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPhaseChangedEvent, ESkirmishMatchPhase, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnLocalAmmoChangedEvent, int32, Ammo, int32, ReserveAmmo, bool, bIsReloading);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLobbyChangedEvent);
//DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLocalAmmoChangedEvent, int32, Ammo);


UCLASS()
class SKIRMISH_API USkirmishEventSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnEliminationEvent OnElimination;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnPhaseChangedEvent OnPhaseChanged;

	// Local only - the ammo of the player on this machine
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnLocalAmmoChangedEvent OnLocalAmmoChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnLobbyChangedEvent OnLobbyChanged;

};
