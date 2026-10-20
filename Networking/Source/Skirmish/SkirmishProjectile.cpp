// Fill out your copyright notice in the Description page of Project Settings.


#include "SkirmishProjectile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
//#include "SkirmishCharacter.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
ASkirmishProjectile::ASkirmishProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));

	if (Collision) {

		Collision->InitSphereRadius(10.f);
		Collision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
		RootComponent = Collision;
	}

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));

	if (Mesh) {

		Mesh->SetupAttachment(Collision);
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));

	if (Movement) {

		Movement->InitialSpeed = 2500.f;
		Movement->MaxSpeed = 2500.f;
		Movement->ProjectileGravityScale = 0.f;
		Movement->bRotationFollowsVelocity = true;
	}

	// Destroy automatically after 3 seconds
	InitialLifeSpan = 3.f;
	// Networking
	bReplicates = true;
	SetReplicateMovement(true);


}

// Called when the game starts or when spawned
void ASkirmishProjectile::BeginPlay()
{
	Super::BeginPlay();

	// Never hit the player who fired
	if (GetOwner()) {

		if (Collision)
		{
			Collision->IgnoreActorWhenMoving(GetOwner(), true);
		}
	}
	// Only the server reacts to hits
	if (HasAuthority()) {

		if (Collision)
		{
			Collision->OnComponentHit.AddDynamic(this, &ASkirmishProjectile::OnHit);
		}
	}

}

void ASkirmishProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{

	UE_LOG(LogTemp, Warning, TEXT("Projectile hit %s"), *GetNameSafe(OtherActor));

	if (OtherActor && OtherActor != GetOwner())
	{
		// Instigator controller = the player who fired (set in ServerFire)
		UGameplayStatics::ApplyDamage(OtherActor, Damage, GetInstigatorController(), this, nullptr);
	}
	
	// Tell any listeners - the projectile does not care who they are
	OnProjectileHit.Broadcast(OtherActor, Hit.ImpactPoint);
	
	MulticastImpact(Hit.ImpactPoint);

	// Stop hitting things, then remove the projectile shortly after
	if (Collision)
	{
		Collision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	SetLifeSpan(0.2f);

}

void ASkirmishProjectile::MulticastImpact_Implementation(FVector_NetQuantize Location)
{

	// Temporary impact effect
	DrawDebugSphere(GetWorld(), Location, 30.f, 12, FColor::Orange, false, 1.f);
	if (ImpactSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, Location);
	}
	// Hide the projectile on every machine
	Mesh->SetVisibility(false);

}

// Called every frame
void ASkirmishProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

