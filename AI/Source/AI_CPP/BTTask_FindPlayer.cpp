// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_FindPlayer.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "GameFramework/Character.h" //added for fixing errors
#include "Kismet/GameplayStatics.h"

UBTTask_FindPlayer::UBTTask_FindPlayer()
{
	NodeName = TEXT("Find Player");
	// Only allow Object (Actor) keys in the dropdown
	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_FindPlayer, BlackboardKey), AActor::StaticClass());
}

EBTNodeResult::Type UBTTask_FindPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// Get Actor of Class (or the player character)
	AActor* Player;
	if (PlayerClass)
	{
		Player = UGameplayStatics::GetActorOfClass(&OwnerComp, PlayerClass);
	}
	else
	{
		Player = UGameplayStatics::GetPlayerCharacter(&OwnerComp, 0);
		//Player = Cast<AActor>(UGameplayStatics::GetPlayerCharacter(&OwnerComp, 0)); caused errors
	}
	
	if (!IsValid(Player))
	{
		return EBTNodeResult::Failed;
	}
	
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!IsValid(BB))
	{
		return EBTNodeResult::Failed;
	}
	
	// Set Blackboard Value as Object
	BB->SetValueAsObject(GetSelectedBlackboardKey(), Player);
	// Finish Execute (Success)
	return EBTNodeResult::Succeeded;
}
