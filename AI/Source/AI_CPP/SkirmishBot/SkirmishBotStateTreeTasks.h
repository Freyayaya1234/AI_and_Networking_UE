// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "StateTreeTaskBase.h"
#include "SkirmishBotStateTreeTasks.generated.h"

class AAIController;
class ACharacter;

// ---------- Sense Target (global task) ----------
USTRUCT()
struct FSkirmishBotSenseTargetInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<AAIController> AIController;

	UPROPERTY(VisibleAnywhere, Category = "Output")
	TObjectPtr<AActor> TargetActor;

	UPROPERTY(VisibleAnywhere, Category = "Output")
	bool bHasTarget = false;

	UPROPERTY(VisibleAnywhere, Category = "Output")
	float DistanceToTarget = 0.f;
};

USTRUCT(meta = (DisplayName = "SkirmishBot Sense Target", Category = "SkirmishBot"))
struct AI_CPP_API FSkirmishBotSenseTargetTask : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()
	
	using FInstanceDataType = FSkirmishBotSenseTargetInstanceData;
	virtual const UStruct* GetInstanceDataType() const override 
	{
		return FInstanceDataType::StaticStruct();
	}
	
	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;
};

// ---------- Find Patrol Point ----------
USTRUCT()
struct FSkirmishBotFindPatrolPointInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<AAIController> AIController;

	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "100.0", Units = "cm"))
	float SearchRadius = 2000.f;

	UPROPERTY(VisibleAnywhere, Category = "Output")
	FVector PatrolLocation = FVector::ZeroVector;
};

USTRUCT(meta = (DisplayName = "SkirmishBot Find Patrol Point", Category = "SkirmishBot"))
struct AI_CPP_API FSkirmishBotFindPatrolPointTask : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()
	
	FSkirmishBotFindPatrolPointTask()
	{
		bShouldCallTick = false;
	}
	
	using FInstanceDataType = FSkirmishBotFindPatrolPointInstanceData;
	virtual const UStruct* GetInstanceDataType() const override 
	{
		return FInstanceDataType::StaticStruct();
	}
	
	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
};

// ---------- Move To ----------
USTRUCT()
struct FSkirmishBotMoveToInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<AAIController> AIController;

	// Used when no Target Actor is bound
	UPROPERTY(EditAnywhere, Category = "Parameter")
	FVector Destination = FVector::ZeroVector;

	// If bound, the bot follows this actor instead
	UPROPERTY(EditAnywhere, Category = "Parameter")
	TObjectPtr<AActor> TargetActor;

	UPROPERTY(EditAnywhere, Category = "Parameter", meta = (ClampMin = "0.0", Units = "cm"))
	float AcceptanceRadius = 100.f;
};

USTRUCT(meta = (DisplayName = "SkirmishBot Move To", Category = "SkirmishBot"))
struct AI_CPP_API FSkirmishBotMoveToTask : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FSkirmishBotMoveToInstanceData;
	virtual const UStruct* GetInstanceDataType() const override 
	{
		return FInstanceDataType::StaticStruct();
	}
	
	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
};

// ---------- Focus Target ----------
USTRUCT()
struct FSkirmishBotFocusTargetInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<AAIController> AIController;

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ACharacter> Character;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> TargetActor;
};

USTRUCT(meta = (DisplayName = "SkirmishBot Focus Target", Category = "SkirmishBot"))
struct AI_CPP_API FSkirmishBotFocusTargetTask : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FSkirmishBotFocusTargetInstanceData;
	virtual const UStruct* GetInstanceDataType() const override 
	{
		return FInstanceDataType::StaticStruct();
	}
	
	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
};