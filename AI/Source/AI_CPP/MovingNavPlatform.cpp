// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingNavPlatform.h"
#include "Components/StaticMeshComponent.h"
#include "Curves/CurveFloat.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
AMovingNavPlatform::AMovingNavPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	Mesh->SetMobility(EComponentMobility::Movable); // must be Movable

	static ConstructorHelpers::FObjectFinder<UStaticMesh>CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

}

// Called when the game starts or when spawned
void AMovingNavPlatform::BeginPlay()
{
	Super::BeginPlay();
	
	// Store the start location
	StartLocation = GetActorLocation();

	if (MovementCurve)
	{
		FOnTimelineFloat ProgressFunction;
		ProgressFunction.BindUFunction(this, FName("HandleTimelineProgress"));
		MoveTimeline.AddInterpFloat(MovementCurve, ProgressFunction);
		MoveTimeline.SetTimelineLengthMode(ETimelineLengthMode::TL_LastKeyFrame);
		MoveTimeline.SetLooping(true); // up and down continuously
		MoveTimeline.PlayFromStart();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no Movement Curve assigned."), *GetName());
	}
	
}

void AMovingNavPlatform::HandleTimelineProgress(float Value)
{
	// Keep X and Y, change only Z : Start Z + (Curve Value * Offset)
	FVector NewLocation = StartLocation;
	NewLocation.Z += Value * Offset;
	SetActorLocation(NewLocation);

}

// Called every frame
void AMovingNavPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	MoveTimeline.TickTimeline(DeltaTime);

}



