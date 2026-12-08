// Fill out your copyright notice in the Description page of Project Settings.


#include "SkirmishBot/SkirmishBotNeedsComponent.h"

// Sets default values for this component's properties
USkirmishBotNeedsComponent::USkirmishBotNeedsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

}


// Called when the game starts
void USkirmishBotNeedsComponent::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;
	Ammo = MaxAmmo;
	
}


// Called every frame
void USkirmishBotNeedsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bDrainForTesting)
	{
		return;
	}
	Health = FMath::Max(Health - HealthDrainPerSecond * DeltaTime, 0.f);
	Ammo = FMath::Max(Ammo - AmmoDrainPerSecond * DeltaTime, 0.f);

}

void USkirmishBotNeedsComponent::RestoreHealth()
{
	Health = MaxHealth;
}

void USkirmishBotNeedsComponent::RefillAmmo()
{
	Ammo = MaxAmmo;
}

float USkirmishBotNeedsComponent::GetHealthPercent() const
{
	return Health / MaxHealth;
}

float USkirmishBotNeedsComponent::GetAmmoPercent() const
{
	return Ammo / MaxAmmo;
}

