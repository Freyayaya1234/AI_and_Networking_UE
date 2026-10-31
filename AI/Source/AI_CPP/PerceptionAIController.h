// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "PerceptionAIController.generated.h"

class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UAISenseConfig_Hearing;
class UBehaviorTree;

UCLASS()
class AI_CPP_API APerceptionAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	APerceptionAIController();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> AIPerception;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	TObjectPtr<UAISenseConfig_Sight> SightConfig;
	
	UPROPERTY(VisibleAnywhere, Category = "AI")
	TObjectPtr<UAISenseConfig_Hearing> HearingConfig;

	// Assigned in the Blueprint child
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;

	// Must match the keys in BB_PerceptionEnemy exactly
	UPROPERTY(EditAnywhere, Category = "AI")
	FName EnemySpottedKey = TEXT("EnemySpotted");

	UPROPERTY(EditAnywhere, Category = "AI")
	FName EnemyActorKey = TEXT("EnemyActor");

	// Called once per actor, each time its perception changes
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
	
	// Equivalent of the On Perception Updated event
	/*UFUNCTION()
	void OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors);*/

};
