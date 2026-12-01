// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "SkirmishProjectile.h"
#include "PickupReceiver.h"
#include "WeaponHolder.h" //Added in week 5 L1
#include "SkirmishCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UTextRenderComponent; //Added from task 2
class ASkirmishProjectile; //Added from week 3 task 2
class ASkirmishWeapon;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A simple player-controllable third person character
 *  Implements a controllable orbiting camera
 */
UCLASS(abstract, config = Game)
class ASkirmishCharacter : public ACharacter, public IPickupReceiver, public IWeaponHolder
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	/** The visible character - copies the hidden mannequin's pose every frame */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USkeletalMeshComponent> VisualMesh;

public:

	/** Constructor */
	ASkirmishCharacter();

	// Runs only on the client that owns this character
	UFUNCTION(Client, Reliable)
	void ClientShowHitMarker(const FString& TargetName);

	/** Server only. Adds points to this player. */
	//void AddPoints(int32 Value);

	//void AddAmmo(int32 Amount);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// IPickupReceiver
	//virtual void ReceivePickup(int32 NewAmmo); //int32 NewPoints + Override removed

	// IPickupReceiver
	virtual void ReceivePickup(int32 HealthAmount, int32 AmmoAmount) override;

	virtual void ReceiveWeapon(TSubclassOf<ASkirmishWeapon> WeaponClass) override;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,AController* EventInstigator, AActor* DamageCauser) override;
	
	/** Server only */
	void Heal(int32 Amount);

	bool IsDead() const { return Health <= 0.f; }

	/** Server only. */
	void SetSkinMaterial(UMaterialInterface* NewMaterial);

	void SetOutlineMaterial(UMaterialInterface* NewMaterial);

	/** Team outline, drawn over the mesh as an Overlay Material (works with any mesh) */
	UPROPERTY(ReplicatedUsing = OnRep_OutlineMaterial)
	TObjectPtr<UMaterialInterface> OutlineMaterial;

	virtual void Destroyed() override;

	// IWeaponHolder
	virtual ASkirmishWeapon* GetCurrentWeapon() const override { return CurrentWeapon; }

	virtual bool IsAiming() const override { return bIsAiming; }

	virtual void Tick(float DeltaSeconds) override; //Added from Task 2

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpEnd();

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	/** Server only */
	void GiveWeapon(TSubclassOf<ASkirmishWeapon> WeaponClass);

	/** The mesh players see : the custom character if one is set, otherwise the mannequin */
	USkeletalMeshComponent* GetDisplayMesh() const;

protected:

	virtual void BeginPlay() override;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MouseLookAction;

	//Fire Input Action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* FireAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> AimAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ReloadAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> WeaponOneAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> WeaponTwoAction;

	void Reload();
	void SelectWeaponOne();
	void SelectWeaponTwo();

	UFUNCTION(Server, Reliable)
	void ServerReload();

	UFUNCTION(Server, Reliable)
	void ServerEquipWeapon(int32 Index);

	/** Server only */
	void EquipWeapon(int32 Index);

	/*UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<ASkirmishProjectile> ProjectileClass;*/

	/*UPROPERTY(ReplicatedUsing = OnRep_Ammo, VisibleAnywhere, Category = "Weapon")
	int32 Ammo = 10;*/

	//UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	//float FireCooldown = 0.25f;
	// Server only - not replicated
	//float LastFireTime = -100.f;

	/*UPROPERTY(ReplicatedUsing = OnRep_Points, VisibleAnywhere, BlueprintReadOnly, Category = "Score")
	int32 Points = 0;*/

	/*UFUNCTION()
	void OnRep_Ammo();*/

	/** Initialize input action bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Called locally when the player presses Fire */
	void Fire();

	UFUNCTION()
	void PlayFireAnimation();

	/** Every machine - plays a montage on this character */
	void PlayWeaponMontage(UAnimMontage* Montage);

	// Runs on the server
	UFUNCTION(Server, Reliable)
	void ServerFire(FVector_NetQuantize AimTarget);

	// Called when one of our projectiles hits something (server only)
	/*UFUNCTION()
	void HandleProjectileHit(AActor* HitActor, FVector Location);*/

	// Called on the server when our weapon hits something
	UFUNCTION()
	void HandleWeaponHit(AActor* HitActor, FVector Location);
	
	void StartFire();
	
	void StopFire();
	
	FTimerHandle AutoFireTimer;

	/** Runs on every machine. Turns the character into a ragdoll. */
	void HandleDeath();

	// Local only - stops HandleDeath running twice
	bool bDeathHandled = false;

	UPROPERTY(ReplicatedUsing = OnRep_SkinMaterial)
	TObjectPtr<UMaterialInterface> SkinMaterial;

	UFUNCTION()
	void OnRep_SkinMaterial();

	UFUNCTION()
	void OnRep_OutlineMaterial();

	void ApplySkin();

	void ApplyOutline();

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TArray<TSubclassOf<ASkirmishWeapon>> DefaultWeapons;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	int32 MaxWeapons = 2;

	// Only the owner needs the whole inventory
	UPROPERTY(Replicated, VisibleAnywhere, Category = "Weapon")
	TArray<TObjectPtr<ASkirmishWeapon>> Weapons;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	FName WeaponSocketName = TEXT("WeaponSocket");

	// Everyone needs to know which weapon this character holds
	UPROPERTY(ReplicatedUsing = OnRep_CurrentWeapon, VisibleAnywhere, Category = "Weapon")
	TObjectPtr<ASkirmishWeapon> CurrentWeapon;

	UFUNCTION()
	void OnRep_CurrentWeapon();

	/** Server only */
	/*void SpawnDefaultWeapon();*/

	/** Runs on every machine */
	void AttachWeapon();

	UPROPERTY(VisibleAnywhere, Category = "Debug")
	TObjectPtr<UTextRenderComponent> RoleLabel;

	UPROPERTY(VisibleAnywhere, Category = "Status")
	TObjectPtr<UTextRenderComponent> StatusLabel;

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float MaxHealth = 100.f;

	UPROPERTY(ReplicatedUsing = OnRep_Health, VisibleAnywhere, Category = "Health")
	float Health = 100.f;

	UFUNCTION()
	void OnRep_Health();

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	//UFUNCTION()
	//void OnRep_Points();
	
	void UpdateLabel();

	virtual void NotifyControllerChanged() override;

	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	float WalkSpeed = 500.f;

	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	float AimWalkSpeed = 250.f;

	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	float DefaultFOV = 90.f;

	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	float AimFOV = 60.f;

	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	float FOVInterpSpeed = 10.f;

	UPROPERTY(ReplicatedUsing = OnRep_IsAiming, VisibleAnywhere, Category = "Aiming")
	bool bIsAiming = false;

	UFUNCTION()
	void OnRep_IsAiming();
	void StartAiming();
	void StopAiming();
	void SetAiming(bool bNewAiming);

	UFUNCTION(Server, Reliable)
	void ServerSetAiming(bool bNewAiming);

	/** Runs on every machine - applies the effects of bIsAiming */
	void ApplyAimingState();

	/** Owning client only - where the crosshair points */
	FVector GetAimTarget() const;

	UFUNCTION()
	void PlayReloadAnimation();
};

