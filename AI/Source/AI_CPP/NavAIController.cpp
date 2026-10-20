// Fill out your copyright notice in the Description page of Project Settings.


#include "NavAIController.h"
#include "NavNPCCharacter.h"
#include "Navigation/PathFollowingComponent.h"
#include "TimerManager.h"

void ANavAIController::BeginPlay()
{
	Super::BeginPlay();
	// NPCs placed in the level are already possessed here
	if (GetPawn())
	{
		MoveToGoal();
	}
}
void ANavAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	// NPCs spawned at runtime are possessed after BeginPlay
	if (HasActorBegunPlay())
	{
		MoveToGoal();
	}
}
void ANavAIController::MoveToGoal()
{
	// Get Controlled Pawn -> Cast To NavNPCCharacter
	ANavNPCCharacter* NPC = Cast<ANavNPCCharacter>(GetPawn());
	if (!NPC || !IsValid(NPC->GoalTarget))
	{
		UE_LOG(LogTemp, Warning, TEXT("%s : no NPC or Goal Target."), *GetName());
		return;
	}
	// Equivalent of Move To Actor
	const EPathFollowingRequestResult::Type Request = MoveToActor(NPC->GoalTarget, /*AcceptanceRadius*/ -1.f, /*bStopOnOverlap*/ true, /*bUsePathfinding*/ true, /*bCanStrafe*/ true, NPC->FilterClass);
	if (Request == EPathFollowingRequestResult::Failed)
	{
		GetWorldTimerManager().SetTimer(RetryTimerHandle, this, &ANavAIController::MoveToGoal,
			RetryDelay, false);
	}
}
void ANavAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);
	// If the route was blocked (for example by a moving platform), keep trying
	if (!Result.IsSuccess())
	{
		GetWorldTimerManager().SetTimer(RetryTimerHandle, this, &ANavAIController::MoveToGoal,
			RetryDelay, false);
	}
}

