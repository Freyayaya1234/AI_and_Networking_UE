// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SkirmishWeapon.generated.h"

#define ECC_Weapon ECC_GameTraceChannel1 // Project Settings ? Collision ? Trace Channel "Weapon"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWeaponHit, AActor*, HitActor, FVector, Location);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponFired);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponReloadStarted);

class UStaticMeshComponent;
class USoundBase; //Added in lesson 3 W5
class UAnimMontage; //Added in lesson 4 W5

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

	/** Server only. Traces from the muzzle towards the target. */
	void Fire(const FVector& AimTarget, bool bAiming);

	bool IsAutomatic() const { return bAutomatic; }

	/** Server only - something was hit */
	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnWeaponHit OnWeaponHit;

	/** Every machine - the weapon fired (cosmetic) */
	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnWeaponFired OnWeaponFired;

	UAnimMontage* GetFireMontage() const { return FireMontage; }

	/** Server only */
	void StartReload();
	void CancelReload();

	bool CanReload() const;
	bool IsReloading() const { return bIsReloading; }
	int32 GetReserveAmmo() const { return ReserveAmmo; }
	int32 GetMagazineSize() const { return MagazineSize; }

	UAnimMontage* GetReloadMontage() const { return ReloadMontage; }
	UAnimMontage* GetEquipMontage() const { return EquipMontage; }

	/** Every machine - a reload has started (cosmetic) */
	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnWeaponReloadStarted OnReloadStarted;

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

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	bool bAutomatic = true;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float Damage = 15.f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float Range = 10000.f;

	// Spread in degrees
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float HipSpread = 2.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float AimSpread = 0.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Effects")
	TObjectPtr<USoundBase> FireSound;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Effects")
	TObjectPtr<USoundBase> ImpactSound;

	// Cosmetic only - Unreliable is fine
	UFUNCTION(NetMulticast, Unreliable)
	void MulticastFireEffects(FVector_NetQuantize TraceEnd, bool bHit);

	// Played on the character's upper body when this weapon fires
	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Animation")
	TObjectPtr<UAnimMontage> FireMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	int32 StartingReserveAmmo = 90;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	int32 MaxReserveAmmo = 180;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	float ReloadTime = 1.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Animation")
	TObjectPtr<UAnimMontage> ReloadMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Animation")
	TObjectPtr<UAnimMontage> EquipMontage;

	UPROPERTY(ReplicatedUsing = OnRep_ReserveAmmo, VisibleAnywhere, Category = "Weapon")
	int32 ReserveAmmo = 0;

	UPROPERTY(ReplicatedUsing = OnRep_IsReloading, VisibleAnywhere, Category = "Weapon")
	bool bIsReloading = false;

	UFUNCTION()
	void OnRep_ReserveAmmo();

	UFUNCTION()
	void OnRep_IsReloading();

private:
	// Server only - not replicated
	float LastFireTime = -100.f;

	void FinishReload();
	FTimerHandle ReloadTimer;
};
