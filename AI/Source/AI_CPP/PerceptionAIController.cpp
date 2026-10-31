// Fill out your copyright notice in the Description page of Project Settings.


#include "PerceptionAIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISense_Sight.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
//#include "Perception/AIPerceptionSystem.h"
#include "Engine/Engine.h"

APerceptionAIController::APerceptionAIController()
{
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	if (!IsValid(AIPerception))
	{
		return;
	}
	SetPerceptionComponent(*AIPerception);
	
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	if (IsValid(SightConfig))
	{
		SightConfig->SightRadius = 1500.f;
		SightConfig->LoseSightRadius = 2000.f;
		SightConfig->PeripheralVisionAngleDegrees = 60.f;
		SightConfig->DetectionByAffiliation.bDetectEnemies = true;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
		SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
		AIPerception->ConfigureSense(*SightConfig);
		AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());
	}
	
	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
	if (IsValid(HearingConfig))
	{
		HearingConfig->HearingRange = 2000.f;
		HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
		HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
		HearingConfig->DetectionByAffiliation.bDetectFriendlies = true;
		AIPerception->ConfigureSense(*HearingConfig);
	}
}

void APerceptionAIController::BeginPlay()
{
	Super::BeginPlay();
	
	// Run Behavior Tree - without this, the tree never starts
	if (IsValid(BehaviorTreeAsset))
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no Behavior Tree assigned."), *GetName());
	}
	
	if (IsValid(AIPerception))
	{
		AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &APerceptionAIController::OnTargetPerceptionUpdated);
	}
}

void APerceptionAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	// Only react to sight, and only to the player
	const APawn* SeenPawn = Cast<APawn>(Actor);
	if (!IsValid(SeenPawn) || !SeenPawn->IsPlayerControlled())
	{
		return;
	}
	
	if (Stimulus.Type != UAISense::GetSenseID<UAISense_Sight>())
	{
		return;
	}
	
	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!IsValid(BB))
	{
		return;
	}
	
	// Branch on Successfully Sensed
	if (Stimulus.WasSuccessfullySensed())
	{
		BB->SetValueAsBool(EnemySpottedKey, true);
		BB->SetValueAsObject(EnemyActorKey, Actor);
	}
}

//void APerceptionAIController::OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors)
//{
//	if (!IsValid(AIPerception))
//	{
//		return;
//	}
//	// For Each Loop : every actor that was updated
//	for (AActor* Actor : UpdatedActors)
//	{
//		if (!IsValid(Actor))
//		{
//			continue;
//		}
//		
//		// Get Actors Perception
//		FActorPerceptionBlueprintInfo Info;
//		AIPerception->GetActorsPerception(Actor, Info);
//		
//		// For Each Loop : every stimulus (one per sense)
//		for (int32 Index = 0; Index < Info.LastSensedStimuli.Num(); ++Index)
//		{
//			const FAIStimulus& Stimulus = Info.LastSensedStimuli[Index];
//			const TSubclassOf<UAISense> SenseClass = UAIPerceptionSystem::GetSenseClassForStimulus(this,Stimulus);
//			
//			// Print : Actor | Index Sense : Successfully Sensed
//			const FString Message = FString::Printf(TEXT("%s | %d %s : %s"), *GetNameSafe(Actor), Index, *GetNameSafe(SenseClass.Get()), Stimulus.WasSuccessfullySensed() ? TEXT("true") : TEXT("false"));
//			
//			if (GEngine)
//			{
//				GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, Message);
//			}
//		}
//	}
//}
