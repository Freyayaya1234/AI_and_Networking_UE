// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_GetRandomLocation.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "NavigationSystem.h"

UBTTask_GetRandomLocation::UBTTask_GetRandomLocation()
{
	NodeName = TEXT("Get Random Location");
	// Only allow Vector keys in the dropdown
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_GetRandomLocation,BlackboardKey));
}

EBTNodeResult::Type UBTTask_GetRandomLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8*NodeMemory)
{
	// Get the pawn this AI controls
	AAIController* AIC = OwnerComp.GetAIOwner();
	APawn* Pawn = AIC ? AIC->GetPawn() : nullptr;
	
	if (!Pawn)
	{
		return EBTNodeResult::Failed;
	}
	
	// Get Random Reachable Point in Radius around the pawn
	//UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent<UNavigationSystemV1>(Pawn->GetWorld());

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(Pawn->GetWorld());

	FNavLocation RandomPoint;
	
	if (NavSys && NavSys->GetRandomReachablePointInRadius(Pawn->GetActorLocation(), SearchRadius, RandomPoint))
	{
		// Set Blackboard Value as Vector
		OwnerComp.GetBlackboardComponent()->SetValueAsVector(GetSelectedBlackboardKey(), RandomPoint.Location);
		
		// Equivalent of Finish Execute (Success = true)
		return EBTNodeResult::Succeeded;
	}
	
	return EBTNodeResult::Failed;
}