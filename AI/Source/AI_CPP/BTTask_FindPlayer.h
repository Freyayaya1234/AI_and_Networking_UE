// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_FindPlayer.generated.h"

/**
 * 
 */
UCLASS()
class AI_CPP_API UBTTask_FindPlayer : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UBTTask_FindPlayer();
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
		override;
protected:
	// Optional : the class to find (e.g. BP_ThirdPersonCharacter).
	// If empty, the player character is used.
	UPROPERTY(EditAnywhere, Category = "Search")
	TSubclassOf<AActor> PlayerClass;

};
