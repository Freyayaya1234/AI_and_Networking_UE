// Fill out your copyright notice in the Description page of Project Settings.


#include "NoiseBottle.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Perception/AISense_Hearing.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
ANoiseBottle::ANoiseBottle()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	BottleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BottleMesh"));
	if (IsValid(BottleMesh))
	{
		RootComponent = BottleMesh;
		static ConstructorHelpers::FObjectFinder<UStaticMesh>CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
		
		if (CylinderMesh.Succeeded())
		{
			BottleMesh->SetStaticMesh(CylinderMesh.Object);
		}
		BottleMesh->SetRelativeScale3D(FVector(0.2f, 0.2f, 0.4f));
		
		// Simulate Physics + Simulation Generates Hit Events
		BottleMesh->SetMobility(EComponentMobility::Movable);
		BottleMesh->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
		BottleMesh->SetSimulatePhysics(true);
		BottleMesh->SetNotifyRigidBodyCollision(true);
	}
	
	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("StimuliSource"));

}

// Called when the game starts or when spawned
void ANoiseBottle::BeginPlay()
{
	Super::BeginPlay();

	// Register as a hearing source
	if (IsValid(StimuliSource))
	{
		StimuliSource->RegisterForSense(UAISense_Hearing::StaticClass());
		StimuliSource->RegisterWithPerceptionSystem();
	}
	if (IsValid(BottleMesh))
	{
		BottleMesh->OnComponentHit.AddDynamic(this, &ANoiseBottle::OnBottleHit);
	}
	
}

void ANoiseBottle::OnBottleHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent*OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return;
	}
	
	const float Now = World->GetTimeSeconds();
	if (Now - LastNoiseTime < NoiseCooldown)
	{
		return;
	}
	LastNoiseTime = Now;
	
	// Break Hit Result -> Location, Instigator = self
	UAISense_Hearing::ReportNoiseEvent(this, Hit.Location, Loudness, this);
}


