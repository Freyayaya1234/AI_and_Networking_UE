// Fill out your copyright notice in the Description page of Project Settings.


#include "PerceptionEnemy.h"
#include "PerceptionAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"

// Sets default values
APerceptionEnemy::APerceptionEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	AIControllerClass = APerceptionAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	bUseControllerRotationYaw = false;
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	
	if (IsValid(MoveComp))
	{
		MoveComp->bOrientRotationToMovement = true;
	}
	
	USkeletalMeshComponent* MeshComp = GetMesh();
	if (IsValid(MeshComp))
	{
		MeshComp->SetRelativeLocationAndRotation(FVector(0.f, 0.f, -90.f), FRotator(0.f, -90.f, 0.f));
	}

}

// Called when the game starts or when spawned
void APerceptionEnemy::BeginPlay()
{
	Super::BeginPlay();
	
}


