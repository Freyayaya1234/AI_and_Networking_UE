// Fill out your copyright notice in the Description page of Project Settings.


#include "NoiseMakerComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AISense_Hearing.h"

// Sets default values for this component's properties
UNoiseMakerComponent::UNoiseMakerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

}


// Called when the game starts
void UNoiseMakerComponent::BeginPlay()
{
	Super::BeginPlay();
	
}

void UNoiseMakerComponent::MakeTestNoise()
{
	AActor* Owner = GetOwner();
	if (!IsValid(Owner))
	{
		return;
	}
	const FVector NoiseLocation = Owner->GetActorLocation();
	// Play Sound
	if (IsValid(NoiseSound))
	{
		UGameplayStatics::PlaySoundAtLocation(this, NoiseSound, NoiseLocation);
	}
	// Report Noise Event : location + instigator (the owner)
	UAISense_Hearing::ReportNoiseEvent(this, NoiseLocation, Loudness, Owner);
}

