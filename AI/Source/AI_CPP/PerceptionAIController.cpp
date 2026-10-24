// Fill out your copyright notice in the Description page of Project Settings.


#include "PerceptionAIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AIPerceptionSystem.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Engine/Engine.h"

APerceptionAIController::APerceptionAIController()
{
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	if (!IsValid(AIPerception))
	{
		return;
	}

	SetPerceptionComponent(*AIPerception);
	
	// ---- Sight ----
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	if (IsValid(SightConfig))
	{
		SightConfig->SightRadius = 1500.f; // can see
		SightConfig->LoseSightRadius = 2000.f; // gradually loses the target
		SightConfig->PeripheralVisionAngleDegrees = 60.f; // 60 each side = 120 in total
		SightConfig->DetectionByAffiliation.bDetectEnemies = true;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
		SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
		AIPerception->ConfigureSense(*SightConfig);
		AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());
	}
	
	// ---- Hearing ----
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
	if (IsValid(AIPerception))
	{
		AIPerception->OnPerceptionUpdated.AddDynamic(this, &APerceptionAIController::OnPerceptionUpdated);
	}
}

void APerceptionAIController::OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors)
{
	if (!IsValid(AIPerception))
	{
		return;
	}
	// For Each Loop : every actor that was updated
	for (AActor* Actor : UpdatedActors)
	{
		if (!IsValid(Actor))
		{
			continue;
		}
		
		// Get Actors Perception
		FActorPerceptionBlueprintInfo Info;
		AIPerception->GetActorsPerception(Actor, Info);
		
		// For Each Loop : every stimulus (one per sense)
		for (int32 Index = 0; Index < Info.LastSensedStimuli.Num(); ++Index)
		{
			const FAIStimulus& Stimulus = Info.LastSensedStimuli[Index];
			const TSubclassOf<UAISense> SenseClass = UAIPerceptionSystem::GetSenseClassForStimulus(this,Stimulus);
			
			// Print : Actor | Index Sense : Successfully Sensed
			const FString Message = FString::Printf(TEXT("%s | %d %s : %s"), *GetNameSafe(Actor), Index, *GetNameSafe(SenseClass.Get()), Stimulus.WasSuccessfullySensed() ? TEXT("true") : TEXT("false"));
			
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, Message);
			}
		}
	}
}
