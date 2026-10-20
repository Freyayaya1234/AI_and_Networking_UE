// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyAIController.generated.h"

class UBehaviorTree;

UCLASS()
class AI_CPP_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	
	// The Behavior Tree asset to run (assigned in the Blueprint child)
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;
	
	// Blackboard key name - must match the key in the Blackboard exactly
	UPROPERTY(EditAnywhere, Category = "AI")
	FName TargetActorKey = TEXT("TargetActor");

};
