// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "NavAIController.generated.h"

/**
 * 
 */
UCLASS()
class AI_CPP_API ANavAIController : public AAIController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;

	// If the path is blocked, try again after this delay
	UPROPERTY(EditAnywhere, Category = "AI")
	float RetryDelay = 0.5f;

private:
	void MoveToGoal();
	FTimerHandle RetryTimerHandle;

};
