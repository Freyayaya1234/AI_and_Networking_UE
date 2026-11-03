// Fill out your copyright notice in the Description page of Project Settings.


#include "SkirmishAnimInstance.h"
#include "WeaponHolder.h"
#include "GameFramework/PawnMovementComponent.h"

void USkirmishAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (!OwnerPawn)
	{
		OwnerPawn = TryGetPawnOwner();
	}
	
	if (!OwnerPawn)
	{
		return;
	}
	
	// Movement - every machine has the replicated velocity
	Velocity = OwnerPawn->GetVelocity();
	GroundSpeed = Velocity.Size2D();
	
	bShouldMove = GroundSpeed > 3.f;
	if (bShouldMove)
	{
		// Equivalent of Calculate Direction
		const float MoveYaw = Velocity.ToOrientationRotator().Yaw;
		Direction = FRotator::NormalizeAxis(MoveYaw - OwnerPawn->GetActorRotation().Yaw);
	}
	
	UPawnMovementComponent* MovementComponent = OwnerPawn->GetMovementComponent();
	if (MovementComponent)
	{
		bIsFalling = MovementComponent->IsFalling();
	}
	
	// Works for the local player AND for other players - every APawn has it
	const FRotator AimRotation = OwnerPawn->GetBaseAimRotation();
	AimPitch = FMath::Clamp(FRotator::NormalizeAxis(AimRotation.Pitch), -90.f, 90.f);
	AimOffsetPitch = AimPitch / 90.f;
	
	// Weapon data comes through the interface, not the character class
	const IWeaponHolder* WeaponHolder = Cast<IWeaponHolder>(OwnerPawn);
	if (WeaponHolder)
	{
		bIsAiming = WeaponHolder->IsAiming();
		bHasWeapon = WeaponHolder->GetCurrentWeapon() != nullptr;
	}
}