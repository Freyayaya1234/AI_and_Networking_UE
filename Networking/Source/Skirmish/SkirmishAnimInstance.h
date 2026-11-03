// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "SkirmishAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class SKIRMISH_API USkirmishAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

protected:

	// Equivalent of Event Blueprint Update Animation
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadOnly, Category = "Skirmish")
	FVector Velocity = FVector::ZeroVector;

	// Speed along the ground - picks idle, walk or jog
	UPROPERTY(BlueprintReadOnly, Category = "Skirmish")
	float GroundSpeed = 0.f;

	// Where we move compared to where we face (-180 to 180)
	UPROPERTY(BlueprintReadOnly, Category = "Skirmish")
	float Direction = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Skirmish")
	bool bShouldMove = false;

	UPROPERTY(BlueprintReadOnly, Category = "Skirmish")
	bool bIsFalling = false;

	// Up / down aim (-90 to 90) - drives the Aim Offset
	UPROPERTY(BlueprintReadOnly, Category = "Skirmish")
	float AimPitch = 0.f;

	// Aim Offset input - AO_Rifle's axes go from -1 to 1
	UPROPERTY(BlueprintReadOnly, Category = "Skirmish")
	float AimOffsetPitch = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Skirmish")
	bool bIsAiming = false;

	UPROPERTY(BlueprintReadOnly, Category = "Skirmish")
	bool bHasWeapon = false;

private:

	UPROPERTY()
	TObjectPtr<APawn> OwnerPawn;
};

