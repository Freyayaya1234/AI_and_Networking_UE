// Fill out your copyright notice in the Description page of Project Settings.


#include "SkirmishBot/SkirmishBotController.h"
#include "Components/StateTreeAIComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"

ASkirmishBotController::ASkirmishBotController()
{
	// We start the State Tree ourselves when the bot is possessed
	bStartAILogicOnPossess = false;
	StateTreeAI = CreateDefaultSubobject<UStateTreeAIComponent>(TEXT("StateTreeAI"));
	if (IsValid(StateTreeAI))
	{
		StateTreeAI->SetStartLogicAutomatically(false);
	}
	
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	if (!IsValid(AIPerception))
	{
		return;
	}
	
	SetPerceptionComponent(*AIPerception);
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	if (IsValid(SightConfig))
	{
		SightConfig->SightRadius = 2500.f; //2500
		SightConfig->LoseSightRadius = 3000.f; //3000
		SightConfig->PeripheralVisionAngleDegrees = 70.f;
		
		// Arena : everyone is a target
		SightConfig->DetectionByAffiliation.bDetectEnemies = true;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
		SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
		
		AIPerception->ConfigureSense(*SightConfig);
		AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());
	}
}
void ASkirmishBotController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	// The pawn exists now, so the State Tree can find its context
	if (IsValid(StateTreeAI))
	{
		StateTreeAI->StartLogic();
	}
}
void ASkirmishBotController::OnUnPossess()
{
	// The bot was eliminated - stop thinking until it respawns
	if (IsValid(StateTreeAI))
	{
		StateTreeAI->StopLogic(TEXT("Unpossessed"));
	}
	Super::OnUnPossess();
}
