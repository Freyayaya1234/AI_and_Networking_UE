// Fill out your copyright notice in the Description page of Project Settings.


#include "SkirmishBot/SkirmishBotStateTreeTasks.h"
#include "StateTreeExecutionContext.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISense_Sight.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

//SkirmishBotStateTreeTasks::SkirmishBotStateTreeTasks()
//{
//}
//
//SkirmishBotStateTreeTasks::~SkirmishBotStateTreeTasks()
//{
//}

// Finds the closest living pawn the bot can see
static void UpdateSenseTarget(FSkirmishBotSenseTargetInstanceData& InstanceData)
{
	InstanceData.TargetActor = nullptr;
	InstanceData.bHasTarget = false;
	InstanceData.DistanceToTarget = 0.f;
	
	AAIController* AIController = InstanceData.AIController;
	if (!IsValid(AIController))
	{
		return;
	}
	
	APawn* BotPawn = AIController->GetPawn();
	UAIPerceptionComponent* AIPerception = AIController->GetPerceptionComponent();
	if (!IsValid(BotPawn) || !IsValid(AIPerception))
	{
		return;
	}
	
	TArray<AActor*> SeenActors;
	AIPerception->GetCurrentlyPerceivedActors(UAISense_Sight::StaticClass(), SeenActors);
	
	float ClosestDistance = TNumericLimits<float>::Max();
	for (AActor* SeenActor : SeenActors)
	{
		APawn* SeenPawn = Cast<APawn>(SeenActor);
		if (!IsValid(SeenPawn) || SeenPawn == BotPawn)
		{
			continue;
		}
		
		// An eliminated pawn is detached from its controller
		if (!IsValid(SeenPawn->GetController()))
		{
			continue;
		}
		
		const float Distance = FVector::Dist(BotPawn->GetActorLocation(), SeenPawn->GetActorLocation());
		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			InstanceData.TargetActor = SeenPawn;
		}
	}
	
	if (IsValid(InstanceData.TargetActor))
	{
		InstanceData.bHasTarget = true;
		InstanceData.DistanceToTarget = ClosestDistance;
	}
}

EStateTreeRunStatus FSkirmishBotSenseTargetTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	UpdateSenseTarget(InstanceData);
	
	// A global task keeps running for as long as the tree runs
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSkirmishBotSenseTargetTask::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	UpdateSenseTarget(InstanceData);
	
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSkirmishBotFindPatrolPointTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	AAIController* AIController = InstanceData.AIController;
	if (!IsValid(AIController))
	{
		return EStateTreeRunStatus::Failed;
	}
	
	APawn* BotPawn = AIController->GetPawn();
	if (!IsValid(BotPawn))
	{
		return EStateTreeRunStatus::Failed;
	}
	
	UNavigationSystemV1* NavigationSystem = UNavigationSystemV1::GetCurrent(BotPawn->GetWorld());
	if (!IsValid(NavigationSystem))
	{
		return EStateTreeRunStatus::Failed;
	}
	
	FNavLocation RandomPoint;
	if (!NavigationSystem->GetRandomReachablePointInRadius(BotPawn->GetActorLocation(),
		InstanceData.SearchRadius, RandomPoint))
	{
		return EStateTreeRunStatus::Failed;
	}
	InstanceData.PatrolLocation = RandomPoint.Location;
	
	// Keep running so the output stays available to the child state
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSkirmishBotMoveToTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	AAIController* AIController = InstanceData.AIController;
	if (!IsValid(AIController))
	{
		return EStateTreeRunStatus::Failed;
	}
	
	EPathFollowingRequestResult::Type Result;
	if (IsValid(InstanceData.TargetActor))
	{
		Result = AIController->MoveToActor(InstanceData.TargetActor, InstanceData.AcceptanceRadius);
	}
	else
	{
		Result = AIController->MoveToLocation(InstanceData.Destination, InstanceData.AcceptanceRadius);
	}
	
	if (Result == EPathFollowingRequestResult::Failed)
	{
		return EStateTreeRunStatus::Failed;
	}
	
	if (Result == EPathFollowingRequestResult::AlreadyAtGoal)
	{
		return EStateTreeRunStatus::Succeeded;
	}
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSkirmishBotMoveToTask::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	AAIController* AIController = InstanceData.AIController;
	if (!IsValid(AIController))
	{
		return EStateTreeRunStatus::Failed;
	}
	
	UPathFollowingComponent* PathFollowingComponent = AIController->GetPathFollowingComponent();
	if (!IsValid(PathFollowingComponent))
	{
		return EStateTreeRunStatus::Failed;
	}
	
	// Idle means the move has finished
	if (PathFollowingComponent->GetStatus() == EPathFollowingStatus::Idle)
	{
		return EStateTreeRunStatus::Succeeded;
	}
	
	return EStateTreeRunStatus::Running;
}

void FSkirmishBotMoveToTask::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	AAIController* AIController = InstanceData.AIController;
	if (!IsValid(AIController))
	{
		return;
	}
	
	// Leaving the state early (for example, a player was spotted) - stop walking
	UPathFollowingComponent* PathFollowingComponent = AIController->GetPathFollowingComponent();
	if (IsValid(PathFollowingComponent) && PathFollowingComponent->GetStatus() != EPathFollowingStatus::Idle)
	{
		AIController->StopMovement();
	}
}

EStateTreeRunStatus FSkirmishBotFocusTargetTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	AAIController* AIController = InstanceData.AIController;
	if (!IsValid(AIController) || !IsValid(InstanceData.TargetActor))
	{
		return EStateTreeRunStatus::Failed;
	}
	
	AIController->SetFocus(InstanceData.TargetActor);
	ACharacter* Character = InstanceData.Character;
	if (IsValid(Character))
	{
		UCharacterMovementComponent* CharacterMovement = Character->GetCharacterMovement();
		if (IsValid(CharacterMovement))
		{
			// Turn towards the focus, not the movement direction
			CharacterMovement->bOrientRotationToMovement = false;
			CharacterMovement->bUseControllerDesiredRotation = true;
		}
	}
	
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSkirmishBotFocusTargetTask::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	AAIController* AIController = InstanceData.AIController;
	if (!IsValid(AIController))
	{
		return EStateTreeRunStatus::Failed;
	}
	
	// The closest target can change - keep the focus up to date
	if (IsValid(InstanceData.TargetActor) && AIController->GetFocusActor() != InstanceData.TargetActor)
	{
		AIController->SetFocus(InstanceData.TargetActor);
	}
	
	return EStateTreeRunStatus::Running;
}

void FSkirmishBotFocusTargetTask::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	AAIController* AIController = InstanceData.AIController;
	if (IsValid(AIController))
	{
		AIController->ClearFocus(EAIFocusPriority::Gameplay);
	}
	
	ACharacter* Character = InstanceData.Character;
	if (!IsValid(Character))
	{
		return;
	}
	
	UCharacterMovementComponent* CharacterMovement = Character->GetCharacterMovement();
	if (IsValid(CharacterMovement))
	{
		CharacterMovement->bOrientRotationToMovement = true;
		CharacterMovement->bUseControllerDesiredRotation = false;
	}
}