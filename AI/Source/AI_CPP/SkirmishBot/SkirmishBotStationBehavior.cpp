// Fill out your copyright notice in the Description page of Project Settings.


#include "SkirmishBot/SkirmishBotStationBehavior.h"
#include "SkirmishBot/SkirmishBotNeedsComponent.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"


bool USkirmishBotStationBehavior::NeedsInstance(const UGameplayBehaviorConfig* Config) const
{
	return true;
}

bool USkirmishBotStationBehavior::Trigger(AActor& Avatar, const UGameplayBehaviorConfig* Config, AActor* SmartObjectOwner)
{
	ACharacter* Character = Cast<ACharacter>(&Avatar);
	if (!IsValid(Character) || !IsValid(StationMontage))
	{
		UE_LOG(LogTemp, Warning, TEXT("%s : needs a Character and a Station Montage"), *GetName());
		return false;
	}

	USkeletalMeshComponent* SkeletalMesh = Character->GetMesh();
	if (!IsValid(SkeletalMesh))
	{
		return false;
	}

	UAnimInstance* AnimInstance = SkeletalMesh->GetAnimInstance();
	if (!IsValid(AnimInstance))
	{
		return false;
	}

	Super::Trigger(Avatar, Config, SmartObjectOwner);
	// Montage_Play returns the montage length, or 0 if it could not play
	if (AnimInstance->Montage_Play(StationMontage) <= 0.f)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s : the Station Montage did not play"), *GetName());
		return false;
	}

	StationCharacter = Character;

	// Call OnMontageEnded when the montage finishes or is interrupted
	FOnMontageEnded MontageEndedDelegate;
	MontageEndedDelegate.BindUObject(this, &USkirmishBotStationBehavior::OnMontageEnded);
	AnimInstance->Montage_SetEndDelegate(MontageEndedDelegate, StationMontage);
	return true;
}

void USkirmishBotStationBehavior::OnMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	// Already ended - for example, the bot left the station early
	ACharacter* Character = StationCharacter;
	if (!IsValid(Character))
	{
		return;
	}

	// Only give health or ammo if the montage played to the end
	if (!bInterrupted)
	{
		USkirmishBotNeedsComponent* SkirmishBotNeeds = Character -> FindComponentByClass<USkirmishBotNeedsComponent>();
		if (IsValid(SkirmishBotNeeds))
		{
			ApplyStation(*SkirmishBotNeeds);
		}
	}
	EndBehavior(*Character, bInterrupted);
}

void USkirmishBotStationBehavior::EndBehavior(AActor& Avatar, const bool bInterrupted)
{
	ACharacter* Character = StationCharacter;

	// Clear it first, so stopping the montage below cannot end the behavior twice
	StationCharacter = nullptr;
	if (bInterrupted && IsValid(Character))
	{
		USkeletalMeshComponent* SkeletalMesh = Character->GetMesh();
		if (IsValid(SkeletalMesh))
		{
			UAnimInstance* AnimInstance = SkeletalMesh->GetAnimInstance();
			if (IsValid(AnimInstance))
			{
				AnimInstance->Montage_Stop(0.2f, StationMontage);
			}
		}
	}

	// Tells the Smart Object the slot is no longer in use
	Super::EndBehavior(Avatar, bInterrupted);
}

void USkirmishBotStationBehavior::ApplyStation(USkirmishBotNeedsComponent& SkirmishBotNeeds) const
{
	//...
}

void USkirmishBotHealthStationBehavior::ApplyStation(USkirmishBotNeedsComponent& SkirmishBotNeeds) const
{
	SkirmishBotNeeds.RestoreHealth();
}

void USkirmishBotAmmoStationBehavior::ApplyStation(USkirmishBotNeedsComponent& SkirmishBotNeeds) const
{
	SkirmishBotNeeds.RefillAmmo();
}
