// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

class UPawnSensingComponent;

UCLASS()
class AI_CPP_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	TObjectPtr<UPawnSensingComponent> PawnSensing;
	
	// Must match the Bool key in BB_Enemy
	UPROPERTY(EditAnywhere, Category = "AI")
	FName PlayerSpottedKey = TEXT("IsPlayerSpotted");

private:
	// Equivalent of the On See Pawn event
	UFUNCTION()
	void OnSeePawn(APawn* SeenPawn);

};
