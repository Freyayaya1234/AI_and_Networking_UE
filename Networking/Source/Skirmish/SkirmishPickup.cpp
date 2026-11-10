// Fill out your copyright notice in the Description page of Project Settings.

#include "SkirmishPickup.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "SkirmishCharacter.h"
#include "PickupReceiver.h"
#include "SkirmishWeapon.h"

// Sets default values
ASkirmishPickup::ASkirmishPickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	RootComponent = Mesh;

	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Mesh);
	Trigger->SetSphereRadius(60.0f);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	//Networking stuff
	bReplicates = true;
	SetReplicateMovement(true);

}

// Called when the game starts or when spawned
void ASkirmishPickup::BeginPlay()
{
	Super::BeginPlay();

	// Only the server decides who collects the pickup
	if (HasAuthority())
	{
		Trigger->OnComponentBeginOverlap.AddDynamic(this, &ASkirmishPickup::OnTriggerOverlap);
	}
	
}

void ASkirmishPickup::OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	// Does this Actor implement the interface?
	/*if (IPickupReceiver* Receiver = Cast<IPickupReceiver>(OtherActor))
	{
		Receiver->ReceivePickup(HealthAmount, AmmoAmount);
		Destroy();
	}*/

	IPickupReceiver* PickupReceiver = Cast<IPickupReceiver>(OtherActor);

	if (PickupReceiver)
	{
		if (WeaponClass)
		{
			PickupReceiver->ReceiveWeapon(WeaponClass);
		}
		else
		{
			PickupReceiver->ReceivePickup(HealthAmount, AmmoAmount);
		}
		Destroy();
	}

}


