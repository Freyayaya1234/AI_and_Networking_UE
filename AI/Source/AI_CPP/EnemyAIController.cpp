// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();

	if (!BehaviorTreeAsset)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no Behavior Tree assigned."), *GetName());
		return;
	}

	RunBehaviorTree(BehaviorTreeAsset);

	//Get the Blackboard Component -> Set the PlayerPawn Value as Object
	if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
	{
		APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
		BlackboardComponent->SetValueAsObject(TargetActorKey, PlayerPawn);
	}
}
