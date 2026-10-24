// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCharacter.h"
#include "EnemyAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Perception/PawnSensingComponent.h" //Added week 3 lesson 3
#include "BehaviorTree/BlackboardComponent.h" //Added week 3 lesson 3

// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	
	bUseControllerRotationYaw = false;

	if (UCharacterMovementComponent* CharacterMC = GetCharacterMovement())
	{
		GetCharacterMovement()->bOrientRotationToMovement = true;
	}
	
	if (USkeletalMeshComponent* MeshComponent = GetMesh())
	{
		MeshComponent->SetRelativeLocationAndRotation(FVector(0.f, 0.f, -90.f), FRotator(0.f, -90.f, 0.f));
	}

	PawnSensing = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));
	if (PawnSensing)
	{
		PawnSensing->SightRadius = 1500.f; // default is much larger
		PawnSensing->SetPeripheralVisionAngle(45.f); // default is 90
		PawnSensing->HearingThreshold = 0.f;
		PawnSensing->LOSHearingThreshold = 0.f;
		PawnSensing->bHearNoises = false;
	}

}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	PawnSensing->OnSeePawn.AddDynamic(this, &AEnemyCharacter::OnSeePawn);

}

void AEnemyCharacter::OnSeePawn(APawn* SeenPawn)
{
	// Only react to the player
	if (!SeenPawn || !SeenPawn->IsPlayerControlled())
	{
		return;
	}
	
	// Get Blackboard -> Set Value as Bool
	if (AAIController* AIC = Cast<AAIController>(GetController()))
	{
		if (UBlackboardComponent* BlackBoardC = AIC->GetBlackboardComponent())
		{
			BlackBoardC->SetValueAsBool(PlayerSpottedKey, true);
		}
	}
}
