// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AITypes.h"
#include "Navigation/PathFollowingComponent.h"
#include "Waypoint_NPC.generated.h"

UCLASS()
class AWaypoint_NPC : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWaypoint_NPC();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// The waypoints this NPC can move to (assigned per instance in the level)
	UPROPERTY(EditInstanceOnly, Category = "Targets")
	TArray<TObjectPtr<AActor>> WaypointTargets;

	// How long to wait after reaching a waypoint
	UPROPERTY(EditAnywhere, Category = "Targets")
	float WaitTimeAtTarget = 2.0f;

	// Short delay before trying again if a move fails
	UPROPERTY(EditAnywhere, Category = "Targets")
	float RetryDelay = 0.2f;

	UPROPERTY(EditAnywhere, Category = "Targets")
	float AcceptanceRadius = 5.0f;

	UPROPERTY(VisibleInstanceOnly, Category = "Targets")
	TObjectPtr<AActor> CurrentTarget = nullptr;

	UPROPERTY(VisibleInstanceOnly, Category = "Targets")
	FVector TargetLocation = FVector::ZeroVector;

	// Equivalent of the MoveAI custom event
	UFUNCTION(BlueprintCallable, Category = "AI")
	void MoveAI();


public:	
	// Called every frame
	//virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	//virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	UFUNCTION()
	void OnMoveCompleted(FAIRequestID RequestID, EPathFollowingResult::Type Result);

	void ScheduleNextMove(float Delay);

	FTimerHandle MoveTimerHandle;

};
