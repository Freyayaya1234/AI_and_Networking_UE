// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SkirmishWeapon.generated.h"
#define ECC_Weapon ECC_GameTraceChannel1 // Project Settings ? Collision ? Trace Channel "Weapon"

class UStaticMeshComponent;

UCLASS()
class SKIRMISH_API ASkirmishWeapon : public AActor
{
	GENERATED_BODY()
	
public:
	ASkirmishWeapon();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	/** Can be checked on the server and on the owning client */
	bool CanFire() const;
	
	/** Server only */
	void ConsumeAmmo();
	
	/** Server only */
	void AddAmmo(int32 Amount);
	
	int32 GetAmmo() const { return Ammo; }
	
	USceneComponent* GetMuzzle() const { return Muzzle; }
	
	// FireRate is shots per second - this turns it into seconds between shots
	float GetTimeBetweenShots() const { return 1.f / FMath::Max(FireRate, 0.1f); }
	
	/** Tells the HUD on this machine about the ammo - through the event bus */
	void NotifyAmmoChanged() const;

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	TObjectPtr<UStaticMeshComponent> Mesh;
	
	// Where shots start - move it to the end of the barrel in the Blueprint
	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	TObjectPtr<USceneComponent> Muzzle;
	
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	int32 MagazineSize = 30;
	
	// Shots per second
	UPROPERTY(EditDefaultsOnly, Category = "Weapon", meta = (ClampMin = "0.1"))
	float FireRate = 8.f;
	
	// Only the owning player needs to know the ammo
	UPROPERTY(ReplicatedUsing = OnRep_Ammo, VisibleAnywhere, Category = "Weapon")
	int32 Ammo = 0;
	
	UFUNCTION()
	void OnRep_Ammo();

private:
	// Server only - not replicated
	float LastFireTime = -100.f;

};
