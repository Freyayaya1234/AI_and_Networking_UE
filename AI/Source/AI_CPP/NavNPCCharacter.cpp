// Fill out your copyright notice in the Description page of Project Settings.


#include "NavNPCCharacter.h"
#include "NavAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "NavFilters/NavigationQueryFilter.h"

// Sets default values
ANavNPCCharacter::ANavNPCCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	AIControllerClass = ANavAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;

	GetMesh()->SetRelativeLocationAndRotation(FVector(0.f, 0.f, -90.f), FRotator(0.f, -90.f, 0.f));

}

// Called when the game starts or when spawned
void ANavNPCCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Apply RVO avoidance settings
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->AvoidanceConsiderationRadius = AvoidanceRadius;
	MoveComp->SetAvoidanceEnabled(bUseAvoidance);
	
}

// Called every frame
void ANavNPCCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ANavNPCCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

