// Fill out your copyright notice in the Description page of Project Settings.


#include "SkirmishWeapon.h"
#include "SkirmishEventSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Net/UnrealNetwork.h"

// Sets default values
ASkirmishWeapon::ASkirmishWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	
	if (Mesh)
	{
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		RootComponent = Mesh;
	}
	
	Muzzle = CreateDefaultSubobject<USceneComponent>(TEXT("Muzzle"));
	if (Muzzle)
	{
		Muzzle->SetupAttachment(RootComponent);
	}

}

void ASkirmishWeapon::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION(ASkirmishWeapon, Ammo, COND_OwnerOnly);
} 

// Called when the game starts or when spawned
void ASkirmishWeapon::BeginPlay()
{
	Super::BeginPlay();
	
	// Start with a full magazine
	if (HasAuthority())
	{
		Ammo = MagazineSize;
		NotifyAmmoChanged();
	}
	
}

bool ASkirmishWeapon::CanFire() const
{
	const UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}
	return Ammo > 0 && World->GetTimeSeconds() - LastFireTime >= GetTimeBetweenShots();
}

void ASkirmishWeapon::ConsumeAmmo()
{
	UWorld* World = GetWorld();
	
	if (!HasAuthority() || !World)
	{
		return;
	}
	
	Ammo = FMath::Max(Ammo - 1, 0);
	LastFireTime = World->GetTimeSeconds();
	NotifyAmmoChanged(); // server does not get OnRep_Ammo
}

void ASkirmishWeapon::AddAmmo(int32 Amount)
{
	if (!HasAuthority())
	{
		return;
	}
	Ammo = FMath::Min(Ammo + Amount, MagazineSize);
	NotifyAmmoChanged();
}

void ASkirmishWeapon::OnRep_Ammo()
{
	// Owning client - the new value has arrived
	NotifyAmmoChanged();
}

void ASkirmishWeapon::NotifyAmmoChanged() const
{
	// Only the weapon held by the player on THIS machine updates the HUD.
	// A listen server also has everyone else's weapons.
	const APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn || !OwnerPawn->IsLocallyControlled())
	{
		return;
	}
	
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	
	USkirmishEventSubsystem* SkirmishEvent = World->GetSubsystem<USkirmishEventSubsystem>();
	if (SkirmishEvent)
	{
		SkirmishEvent->OnLocalAmmoChanged.Broadcast(Ammo);
	}
}

// Called every frame
//void ASkirmishWeapon::Tick(float DeltaTime)
//{
//	Super::Tick(DeltaTime);
//
//}

