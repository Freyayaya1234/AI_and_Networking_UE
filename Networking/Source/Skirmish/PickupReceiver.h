// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PickupReceiver.generated.h"

class ASkirmishWeapon;

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UPickupReceiver : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class SKIRMISH_API IPickupReceiver
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	// Server only. Any Actor that can collect pickups implements this.
	virtual void ReceivePickup(int32 HealthAmount, int32 AmmoAmount) = 0;

	// In IPickupReceiver, public section
	virtual void ReceiveWeapon(TSubclassOf<ASkirmishWeapon> WeaponClass) = 0;

};
