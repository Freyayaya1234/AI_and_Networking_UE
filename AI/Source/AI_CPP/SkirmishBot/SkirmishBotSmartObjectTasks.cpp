// Fill out your copyright notice in the Description page of Project Settings.


#include "SkirmishBot/SkirmishBotSmartObjectTasks.h"
#include "StateTreeExecutionContext.h"
#include "AIController.h"
#include "SmartObjectSubsystem.h"
#include "SmartObjectRequestTypes.h"
#include "GameplayBehaviorSmartObjectBehaviorDefinition.h"
#include "AI/AITask_UseGameplayBehaviorSmartObject.h"
#include "SkirmishBot/SkirmishBotNeedsComponent.h"

static void UpdateSenseNeeds(FSkirmishBotSenseNeedsInstanceData& InstanceData)
{
	// A bot without the needs component never needs a station
	InstanceData.HealthPercent = 1.f;
	InstanceData.AmmoPercent = 1.f;
	
	AAIController* AIController = InstanceData.AIController;
	if (!IsValid(AIController))
	{
		return;
	}
	
	APawn* BotPawn = AIController->GetPawn();
	if (!IsValid(BotPawn))
	{
		return;
	}
	
	USkirmishBotNeedsComponent* SkirmishBotNeeds = BotPawn -> FindComponentByClass<USkirmishBotNeedsComponent>();
	if (!IsValid(SkirmishBotNeeds))
	{
		return;
	}

	InstanceData.HealthPercent = SkirmishBotNeeds->GetHealthPercent();
	InstanceData.AmmoPercent = SkirmishBotNeeds->GetAmmoPercent();
}

EStateTreeRunStatus FSkirmishBotSenseNeedsTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	UpdateSenseNeeds(InstanceData);
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSkirmishBotSenseNeedsTask::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	UpdateSenseNeeds(InstanceData);
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSkirmishBotFindSmartObjectTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	InstanceData.ClaimHandle = FSmartObjectClaimHandle();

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

	USmartObjectSubsystem* SmartObjectSubsystem = USmartObjectSubsystem::GetCurrent(BotPawn->GetWorld());
	if (!IsValid(SmartObjectSubsystem))
	{
		return EStateTreeRunStatus::Failed;
	}

	// Only stations with the right Activity Tag that use a Gameplay Behavior
	FSmartObjectRequestFilter Filter;
	Filter.ActivityRequirements = FGameplayTagQuery::MakeQuery_MatchAnyTags(FGameplayTagContainer(InstanceData.ActivityTag));
	Filter.BehaviorDefinitionClasses.Add(UGameplayBehaviorSmartObjectBehaviorDefinition::StaticClass());

	// The search area : a box around the bot
	const FVector BotLocation = BotPawn->GetActorLocation();
	FSmartObjectRequest Request;
	Request.QueryBox = FBox::BuildAABB(BotLocation, FVector(InstanceData.SearchRadius, InstanceData.SearchRadius, 500.f));
	Request.Filter = Filter;

	// Claimed slots are left out, so other bots' stations are not found
	TArray<FSmartObjectRequestResult> Results;
	SmartObjectSubsystem->FindSmartObjects(Request, Results, BotPawn);

	// Pick the closest slot
	FSmartObjectSlotHandle ClosestSlot;
	float ClosestDistance = TNumericLimits<float>::Max();

	for (const FSmartObjectRequestResult& Result : Results)
	{
		const TOptional<FVector> SlotLocation = SmartObjectSubsystem->GetSlotLocation(Result);
		if (!SlotLocation.IsSet())
		{
			continue;
		}

		const float Distance = FVector::Dist(BotLocation, SlotLocation.GetValue());
		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			ClosestSlot = Result.SlotHandle;
		}

	}

	if (!ClosestSlot.IsValid())
	{
		return EStateTreeRunStatus::Failed;
	}

	// Claim it so no other bot uses it
	InstanceData.ClaimHandle = SmartObjectSubsystem->MarkSlotAsClaimed(ClosestSlot, ESmartObjectClaimPriority::Normal, FConstStructView());
	if (!InstanceData.ClaimHandle.IsValid())
	{
		return EStateTreeRunStatus::Failed;
	}

	// Keep running so the claim stays valid while the child state uses it
	return EStateTreeRunStatus::Running;

}

void FSkirmishBotFindSmartObjectTask::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (!InstanceData.ClaimHandle.IsValid())
	{
		return;
	}

	AAIController* AIController = InstanceData.AIController;
	if (IsValid(AIController))
	{
		USmartObjectSubsystem* SmartObjectSubsystem = USmartObjectSubsystem::GetCurrent(AIController -> GetWorld());
		if (IsValid(SmartObjectSubsystem))
		{
			// Release the slot however the state ended - used, interrupted or failed
			if (SmartObjectSubsystem->GetSlotState(InstanceData.ClaimHandle.SlotHandle) != ESmartObjectSlotState::Free)
			{
				SmartObjectSubsystem->MarkSlotAsFree(InstanceData.ClaimHandle);
			}

		}

	}
	InstanceData.ClaimHandle = FSmartObjectClaimHandle();
}

EStateTreeRunStatus FSkirmishBotUseSmartObjectTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	
	AAIController* AIController = InstanceData.AIController;
	if (!IsValid(AIController) || !InstanceData.ClaimHandle.IsValid())
	{
		return EStateTreeRunStatus::Failed;
	}

	// Walk to the slot, then run the slot's Gameplay Behavior.
	// false = do not lock the bot's brain, so the State Tree keeps running.
	UAITask_UseGameplayBehaviorSmartObject* UseGameplayBehaviorSmartObject = UAITask_UseGameplayBehaviorSmartObject::MoveToAndUseSmartObjectWithGameplayBehavior(AIController, InstanceData.ClaimHandle, false, ESmartObjectClaimPriority::Normal);
	if (!IsValid(UseGameplayBehaviorSmartObject))
	{
		return EStateTreeRunStatus::Failed;
	}

	// Blueprint starts AI Tasks for you - in C++ you start them yourself
	UseGameplayBehaviorSmartObject->ReadyForActivation();
	InstanceData.UseGameplayBehaviorSmartObject = UseGameplayBehaviorSmartObject;

	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FSkirmishBotUseSmartObjectTask::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);

	// A finished AI Task is cleaned up, so it is no longer valid
	UAITask_UseGameplayBehaviorSmartObject* UseGameplayBehaviorSmartObject = InstanceData.UseGameplayBehaviorSmartObject;
	if (!IsValid(UseGameplayBehaviorSmartObject) || UseGameplayBehaviorSmartObject->IsFinished())
	{
		return EStateTreeRunStatus::Succeeded;
	}

	return EStateTreeRunStatus::Running;
}

void FSkirmishBotUseSmartObjectTask::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);

	// Leaving early - stop walking and stop the behavior
	UAITask_UseGameplayBehaviorSmartObject* UseGameplayBehaviorSmartObject = InstanceData.UseGameplayBehaviorSmartObject;
	if (IsValid(UseGameplayBehaviorSmartObject) && !UseGameplayBehaviorSmartObject->IsFinished())
	{
		UseGameplayBehaviorSmartObject->ExternalCancel();
	}

	InstanceData.UseGameplayBehaviorSmartObject = nullptr;
}