// Fill out your copyright notice in the Description page of Project Settings.


#include "Waypoint_NPC.h"
#include "NPC_AIController.h"
#include "AIController.h"
#include "NavigationData.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "TimerManager.h"

// Sets default values
AWaypoint_NPC::AWaypoint_NPC()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Use our AI Controller and possess the NPC when placed or spawned
	AIControllerClass = ANPC_AIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	// Face the direction of movement
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;

	// Align the mannequin with the capsule
	GetMesh()->SetRelativeLocationAndRotation(FVector(0.f, 0.f, -90.f), FRotator(0.f, -90.f, 0.f));

}

// Called when the game starts or when spawned
void AWaypoint_NPC::BeginPlay()
{
	Super::BeginPlay();
	
	if (AAIController* AIC = Cast<AAIController>(GetController()))
	{
		// Equivalent of the Success / Failure pins on AI MoveTo
		AIC->ReceiveMoveCompleted.AddDynamic(this, &AWaypoint_NPC::OnMoveCompleted);
	}
	MoveAI();

}

void AWaypoint_NPC::MoveAI()
{

	if (WaypointTargets.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no waypoint targets assigned."), *GetName());
		return;
	}
	// Random Integer in Range : 0 to Last Index
	const int32 LastIndex = WaypointTargets.Num() - 1;
	const int32 RandomIndex = FMath::RandRange(0, LastIndex);

	// Get (a copy) and store it as the current target
	CurrentTarget = WaypointTargets[RandomIndex];

	// Is Valid check
	if (!IsValid(CurrentTarget))
	{
		ScheduleNextMove(RetryDelay);
		return;
	}

	TargetLocation = CurrentTarget->GetActorLocation();

	AAIController* AIC = Cast<AAIController>(GetController());
	if (!AIC)
	{
		return;
	}

	// Equivalent of AI MoveTo with an acceptance radius
	const EPathFollowingRequestResult::Type Request = AIC->MoveToLocation(TargetLocation, AcceptanceRadius,/*bStopOnOverlap*/ true,/*bUsePathfinding*/ true,/*bProjectDestinationToNavigation*/ true);

	if (Request == EPathFollowingRequestResult::Failed)
	{
		ScheduleNextMove(RetryDelay);
	}
	else 
	{
		DrawDebugPath(AIC);
	}



}

void AWaypoint_NPC::ScheduleNextMove(float Delay)
{

	if (Delay <= 0.f)
	{
		// Run on the next frame to avoid starting a move inside the move-finished callback
		GetWorldTimerManager().SetTimerForNextTick(this, &AWaypoint_NPC::MoveAI);
		return;
	}

	GetWorldTimerManager().SetTimer(MoveTimerHandle, this, &AWaypoint_NPC::MoveAI, Delay, false);

}

void AWaypoint_NPC::OnMoveCompleted(FAIRequestID RequestID, EPathFollowingResult::Type Result) //Testing
{

	// Success : wait at the waypoint. Failure : retry quickly.
	const float Delay = (Result == EPathFollowingResult::Success) ? WaitTimeAtTarget : RetryDelay;
	ScheduleNextMove(Delay);

}

void AWaypoint_NPC::DrawDebugPath(AAIController* AIC) const
{
	if (!bDrawDebugPath || !AIC)
	{
		return;
	}
	UPathFollowingComponent* PathComp = AIC->GetPathFollowingComponent();
	if (!PathComp || !PathComp->GetPath().IsValid())
	{
		return;
	}
	const TArray<FNavPathPoint>& Points = PathComp->GetPath()->GetPathPoints();
	// Draw a line between each path point
	for (int32 i = 0; i + 1 < Points.Num(); ++i)
	{
		DrawDebugLine(GetWorld(), Points[i].Location, Points[i + 1].Location,
			FColor::Yellow, false, DebugDrawTime, 0, 4.f);
		DrawDebugSphere(GetWorld(), Points[i + 1].Location, 15.f, 8,
			FColor::Orange, false, DebugDrawTime);
	}
	// Show which target was chosen
	if (GEngine && CurrentTarget)
	{
		GEngine->AddOnScreenDebugMessage(-1, DebugDrawTime, FColor::Cyan,
			FString::Printf(TEXT("%s -> %s (%d points)"),
				*GetName(), *CurrentTarget->GetName(), Points.Num()));
	}
}


// Called every frame
//void AWaypoint_NPC::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//
//}

// Called to bind functionality to input
//void AWaypoint_NPC::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
//{
//	Super::SetupPlayerInputComponent(PlayerInputComponent);
//
//}