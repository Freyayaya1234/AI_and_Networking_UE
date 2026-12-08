// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StateTreeTaskBase.h"
#include "GameplayTagContainer.h"
#include "SmartObjectSubsystem.h"
#include "SkirmishBotSmartObjectTasks.generated.h"

class AAIController;
class UAITask_UseGameplayBehaviorSmartObject;

// ---------- Sense Needs (global task) ----------
USTRUCT()
struct FSkirmishBotSenseNeedsInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<AAIController> AIController;

	// 0 = empty, 1 = full
	UPROPERTY(VisibleAnywhere, Category = "Output")
	float HealthPercent = 1.f;

	UPROPERTY(VisibleAnywhere, Category = "Output")
	float AmmoPercent = 1.f;

};

USTRUCT(meta = (DisplayName = "SkirmishBot Sense Needs", Category = "SkirmishBot"))
struct AI_CPP_API FSkirmishBotSenseNeedsTask : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FSkirmishBotSenseNeedsInstanceData;

	virtual const UStruct* GetInstanceDataType() const override {
		return
			FInstanceDataType::StaticStruct();
	}

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;
};

// ---------- Find Smart Object ----------
USTRUCT()
struct FSkirmishBotFindSmartObjectInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<AAIController> AIController;

	// Only stations with this Activity Tag are found
	UPROPERTY(EditAnywhere, Category = "Parameter")
	FGameplayTag ActivityTag;

	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "100.0", Units = "cm"))
	float SearchRadius = 5000.f;

	UPROPERTY(VisibleAnywhere, Category = "Output")
	FSmartObjectClaimHandle ClaimHandle;

};

USTRUCT(meta = (DisplayName = "SkirmishBot Find Smart Object", Category = "SkirmishBot"))
struct AI_CPP_API FSkirmishBotFindSmartObjectTask : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	FSkirmishBotFindSmartObjectTask()
	{
		bShouldCallTick = false;
	}

	using FInstanceDataType = FSkirmishBotFindSmartObjectInstanceData;

	virtual const UStruct* GetInstanceDataType() const override {
		return
			FInstanceDataType::StaticStruct();
	}

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

};

// ---------- Use Smart Object ----------
USTRUCT()
struct FSkirmishBotUseSmartObjectInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<AAIController> AIController;

	UPROPERTY(EditAnywhere, Category = "Input")
	FSmartObjectClaimHandle ClaimHandle;

	// The AI Task that walks to the slot and runs the Gameplay Behavior
	UPROPERTY()
	TObjectPtr<UAITask_UseGameplayBehaviorSmartObject> UseGameplayBehaviorSmartObject;

};

USTRUCT(meta = (DisplayName = "SkirmishBot Use Smart Object", Category = "SkirmishBot"))
struct AI_CPP_API FSkirmishBotUseSmartObjectTask : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FSkirmishBotUseSmartObjectInstanceData;

	virtual const UStruct* GetInstanceDataType() const override {
		return
			FInstanceDataType::StaticStruct();
	}

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

};

