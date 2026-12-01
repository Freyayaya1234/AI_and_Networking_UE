// Copyright Epic Games, Inc. All Rights Reserved.

#include "SkirmishCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Engine/DamageEvents.h" //Added from week 4 task 1
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "SkirmishGameState.h" //Do not add core here
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Net/UnrealNetwork.h" //Added from week 2 task 4
#include "Components/TextRenderComponent.h" //Added from task 2
#include "Kismet/KismetSystemLibrary.h" //Added from week 3 task 1
#include "Animation/AnimInstance.h"//Added in W5 lesson 4
#include "Animation/AnimMontage.h"//Added in W5 lesson 4 - Animation (not plural)
#include "SkirmishGameMode.h"
#include "SkirmishWeapon.h"
#include "Skirmish.h"

void ASkirmishCharacter::BeginPlay()
{
	Super::BeginPlay();

	USkeletalMeshComponent* CharacterMesh = GetMesh(); // A custom character is set : hide the mannequin that drives it
	if (CharacterMesh && VisualMesh && VisualMesh->GetSkeletalMeshAsset())
	{
		CharacterMesh->SetVisibility(false);
		// Copy the mannequin's pose only after it has been updated this frame
		VisualMesh->AddTickPrerequisiteComponent(CharacterMesh);
	}

	if (HasAuthority())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s : BeginPlay on SERVER"), *GetName());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("%s : BeginPlay on CLIENT"), *GetName());
	}
	
	if (IsLocallyControlled())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s : I am the local player"), *GetName());
	}

	if (HasAuthority())
	{
		for (const TSubclassOf<ASkirmishWeapon>& WeaponClass : DefaultWeapons)
		{
			GiveWeapon(WeaponClass);
		}
		
		EquipWeapon(0);
	}

}

void ASkirmishCharacter::GiveWeapon(TSubclassOf<ASkirmishWeapon> WeaponClass)
{
	UWorld* World = GetWorld();
	if (!HasAuthority() || !World || !WeaponClass)
	{
		return;
	}
	// Already carrying this weapon? Give ammo instead
	for (ASkirmishWeapon* Weapon : Weapons)
	{
		if (Weapon && Weapon->GetClass() == WeaponClass)
		{
			Weapon->AddAmmo(Weapon->GetMagazineSize());
			return;
		}
	}
	// Inventory full? Replace the weapon in our hands
	if (Weapons.Num() >= MaxWeapons && CurrentWeapon)
	{
		Weapons.Remove(CurrentWeapon);
		CurrentWeapon->Destroy();
		CurrentWeapon = nullptr;
	}

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.Instigator = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ASkirmishWeapon* NewWeapon = World->SpawnActor<ASkirmishWeapon>(WeaponClass, GetActorTransform(), Params);
	
	if (!NewWeapon)
	{
		return;
	}
	NewWeapon->OnWeaponHit.AddDynamic(this, &ASkirmishCharacter::HandleWeaponHit);
	NewWeapon->SetActorHiddenInGame(true);
	const int32 Index = Weapons.Add(NewWeapon);
	EquipWeapon(Index);
}

void ASkirmishCharacter::EquipWeapon(int32 Index)
{
	// The client sends the index - always check it
	if (!HasAuthority() || !Weapons.IsValidIndex(Index))
	{
		return;
	}
	ASkirmishWeapon* NewWeapon = Weapons[Index];
	if (!NewWeapon || NewWeapon == CurrentWeapon)
	{
		return;
	}
	// Put the old weapon away
	if (CurrentWeapon)
	{
		CurrentWeapon->CancelReload();
		CurrentWeapon->SetActorHiddenInGame(true);
	}
	CurrentWeapon = NewWeapon;
	CurrentWeapon->SetActorHiddenInGame(false);
	AttachWeapon(); // server does not get OnRep_CurrentWeapon
}

void ASkirmishCharacter::ServerEquipWeapon_Implementation(int32 Index)
{
	if (IsDead())
	{
		return;
	}
	EquipWeapon(Index);
}

void ASkirmishCharacter::SelectWeaponOne()
{
	StopFire();
	ServerEquipWeapon(0);
}

void ASkirmishCharacter::SelectWeaponTwo()
{
	StopFire();
	ServerEquipWeapon(1);
}

void ASkirmishCharacter::Reload()
{
	// Local check with the owner-only ammo values
	if (CurrentWeapon && CurrentWeapon->CanReload())
	{
		StopFire();
		ServerReload();
	}
}

void ASkirmishCharacter::ServerReload_Implementation()
{
	if (IsDead() || !CurrentWeapon)
	{
		return;
	}
	CurrentWeapon->StartReload();
}



//void ASkirmishCharacter::SpawnDefaultWeapon()
//{
//	UWorld* World = GetWorld();
//	if (!World || !DefaultWeaponClass)
//	{
//		return;
//	}
//	
//	FActorSpawnParameters Params;
//	Params.Owner = this; // ownership chain : Controller ? Character ? Weapon
//	Params.Instigator = this;
//	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
//	
//	CurrentWeapon = World->SpawnActor<ASkirmishWeapon>(DefaultWeaponClass, GetActorTransform(), Params);
//	AttachWeapon(); // server does not get OnRep_CurrentWeapon
//
//	CurrentWeapon = World->SpawnActor<ASkirmishWeapon>(DefaultWeaponClass, GetActorTransform(), Params);
//	if (CurrentWeapon)
//	{
//		// Same Observer pattern as the projectile in Week 3
//		CurrentWeapon->OnWeaponHit.AddDynamic(this, &ASkirmishCharacter::HandleWeaponHit);
//	}
//	AttachWeapon(); // server does not get OnRep_CurrentWeapon
//}

void ASkirmishCharacter::OnRep_CurrentWeapon()
{
	AttachWeapon();
}

void ASkirmishCharacter::AttachWeapon()
{
	USkeletalMeshComponent* DisplayMesh = GetDisplayMesh();
	if (!CurrentWeapon || !DisplayMesh)
	{
		return;
	}
	
	CurrentWeapon->AttachToComponent(DisplayMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, WeaponSocketName);
	CurrentWeapon->NotifyAmmoChanged();
	CurrentWeapon->OnWeaponFired.AddUniqueDynamic(this, &ASkirmishCharacter::PlayFireAnimation);
	CurrentWeapon->OnReloadStarted.AddUniqueDynamic(this, &ASkirmishCharacter::PlayReloadAnimation);
	
	PlayWeaponMontage(CurrentWeapon->GetEquipMontage());
}

void ASkirmishCharacter::PlayFireAnimation()
{
	if (!CurrentWeapon)
	{
		return;
	}
	PlayWeaponMontage(CurrentWeapon->GetFireMontage());
}

void ASkirmishCharacter::PlayWeaponMontage(UAnimMontage* Montage)
{
	// Montages play on the hidden mannequin - the VisualMesh copies its pose
	USkeletalMeshComponent* CharacterMesh = GetMesh();
	if (!Montage || !CharacterMesh)
	{
		return;
	}
	
	UAnimInstance* AnimInstance = CharacterMesh->GetAnimInstance();
	if (!AnimInstance)
	{
		return;
	}
	AnimInstance->Montage_Play(Montage);
}

void ASkirmishCharacter::PlayReloadAnimation()
{
	if (!CurrentWeapon)
	{
		return;
	}
	
	PlayWeaponMontage(CurrentWeapon->GetReloadMontage());
}

void ASkirmishCharacter::Destroyed()
{
	if (HasAuthority())
	{
		for (ASkirmishWeapon* Weapon : Weapons)
		{
			if (Weapon)
			{
				Weapon->Destroy();
			}
		}
	}

	Super::Destroyed();
}

//void ASkirmishCharacter::OnRep_Ammo()
//{
//	UpdateLabel();
//}

void ASkirmishCharacter::SetSkinMaterial(UMaterialInterface* NewMaterial)
{
	if (!HasAuthority())
	{
		return;
	}
	SkinMaterial = NewMaterial;
	ApplySkin(); // server does not receive OnRep
}

void ASkirmishCharacter::OnRep_SkinMaterial()
{
	ApplySkin();
}


void ASkirmishCharacter::ApplySkin()
{
	USkeletalMeshComponent* DisplayMesh = GetDisplayMesh();
	if (SkinMaterial && DisplayMesh)
	{
		DisplayMesh->SetMaterial(0, SkinMaterial);
	}
}

void ASkirmishCharacter::SetOutlineMaterial(UMaterialInterface* NewMaterial)
{
	if (!HasAuthority())
	{
		return;
	}
	
	OutlineMaterial = NewMaterial;
	ApplyOutline(); // OnRep_OutlineMaterial does not run on the server
}

void ASkirmishCharacter::OnRep_OutlineMaterial()
{
	ApplyOutline();
}

void ASkirmishCharacter::ApplyOutline()
{
	USkeletalMeshComponent* DisplayMesh = GetDisplayMesh();
	if (!DisplayMesh)
	{
		return;
	}
	
	// Null removes the outline (All vs All)
	DisplayMesh->SetOverlayMaterial(OutlineMaterial);
}

USkeletalMeshComponent* ASkirmishCharacter::GetDisplayMesh() const
{
	if (VisualMesh && VisualMesh->GetSkeletalMeshAsset())
	{
		return VisualMesh;
	}
	return GetMesh();
}

ASkirmishCharacter::ASkirmishCharacter()
{
	//Role Label
	RoleLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("RoleLabel"));
	RoleLabel->SetupAttachment(RootComponent);
	RoleLabel->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
	RoleLabel->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));
	RoleLabel->SetHorizontalAlignment(EHTA_Center);
	RoleLabel->SetWorldSize(18.f);

	//Points/Status label depending on the lesson
	StatusLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("StatusLabel"));

	if (StatusLabel) {

		StatusLabel->SetupAttachment(RootComponent);
		StatusLabel->SetRelativeLocation(FVector(0.f, 0.f, 110.f));
		StatusLabel->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));
		StatusLabel->SetHorizontalAlignment(EHTA_Center);
		StatusLabel->SetTextRenderColor(FColor::Yellow);
		StatusLabel->SetText(FText::AsNumber(0)); //Testing this for lesson 1 w5

	}

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true; // Face the camera direction instead of the movement direction
	bUseControllerRotationRoll = false;

	// Configure character movement
	/*GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);*/

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	//CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	if (Movement)
	{
		Movement->bOrientRotationToMovement = false;
	}
	// Closer camera, offset over the right shoulder
	if (CameraBoom)
	{
		CameraBoom->TargetArmLength = 250.f;
		CameraBoom->SocketOffset = FVector(0.f, 60.f, 60.f);
	}

	USkeletalMeshComponent* CharacterMesh = GetMesh();
	if (CharacterMesh)
	{
		// The hidden mannequin must keep updating its bones, or there is no pose to copy
		CharacterMesh->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
	}

	VisualMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("VisualMesh"));
	if (VisualMesh && CharacterMesh)
	{
		VisualMesh->SetupAttachment(CharacterMesh);
		
		// Hits are still checked against the capsule and the mannequin
		VisualMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		
		// The weapon is attached to this mesh, so the server needs it animated too
		VisualMesh->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
	}

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void ASkirmishCharacter::ClientShowHitMarker_Implementation(const FString& TargetName)
{
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("HIT %s!"), *TargetName), true, false, FLinearColor::Red, 2.f);

}

//void ASkirmishCharacter::AddPoints(int32 Value)
//{
//	if (!HasAuthority()) {
//
//		return;
//	}
//
//	Points += Value;
//	// OnRep is NOT called automatically on the server in C++
//	UpdateLabel();
//
//}

//void ASkirmishCharacter::AddAmmo(int32 Amount)
//{
//	if (!HasAuthority()) return;
//	Ammo += Amount;
//	UpdateLabel();
//}

void ASkirmishCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{

	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	/*DOREPLIFETIME(ASkirmishCharacter, Points);*/
	//DOREPLIFETIME_CONDITION(ASkirmishCharacter, Ammo, COND_OwnerOnly);
	DOREPLIFETIME(ASkirmishCharacter, Health);
	DOREPLIFETIME(ASkirmishCharacter, SkinMaterial);
	DOREPLIFETIME(ASkirmishCharacter, CurrentWeapon);
	DOREPLIFETIME(ASkirmishCharacter, OutlineMaterial);
	DOREPLIFETIME_CONDITION(ASkirmishCharacter, bIsAiming, COND_SkipOwner);
	DOREPLIFETIME_CONDITION(ASkirmishCharacter, Weapons, COND_SkipOwner);

}

void ASkirmishCharacter::ReceivePickup(int32 HealthAmount, int32 AmmoAmount)
{
	if (HealthAmount > 0)
	{
		Heal(HealthAmount);
	}
	if (AmmoAmount > 0 && CurrentWeapon)
	{
		CurrentWeapon->AddAmmo(AmmoAmount);
	}
}

void ASkirmishCharacter::ReceiveWeapon(TSubclassOf<ASkirmishWeapon> WeaponClass)
{
	if (IsDead())
	{
		return;
	}
	
	GiveWeapon(WeaponClass);
}

float ASkirmishCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{

	// Only the server changes health
	if (!HasAuthority() || IsDead())
	{
		return 0.f;
	}

	UWorld* World = GetWorld();
	const ASkirmishGameState* SkirmishGameState = World ? World->GetGameState<ASkirmishGameState>() :nullptr;
	
	if (SkirmishGameState && !SkirmishGameState->CanDealDamage())
	{
		return 0.f;
	}

	const ASkirmishGameMode* SkirmishGameMode = World ? World -> GetAuthGameMode<ASkirmishGameMode>() : nullptr;
	if (SkirmishGameMode && !SkirmishGameMode->CanDamage(EventInstigator, GetController()))
	{
		return 0.f;
	}

	const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	
	Health = FMath::Clamp(Health - Applied, 0.f, MaxHealth);
	UpdateLabel(); // OnRep_Health does not run on the server
	
	if (IsDead())
	{
		HandleDeath(); // server does not get OnRep_Health

		// GameMode only exists on the server
		//UWorld* World = GetWorld();
		if (World)
		{
			if (ASkirmishGameMode* GameMode = World->GetAuthGameMode<ASkirmishGameMode>())
			{
				GameMode->PlayerEliminated(this, GetController(), EventInstigator);
			}
		}
	}
	
	return Applied;
	
}

void ASkirmishCharacter::Heal(int32 Amount)
{

	if (!HasAuthority() || IsDead())
	{
		return;
	}
	
	Health = FMath::Min(Health + Amount, MaxHealth);
	UpdateLabel();

}

//void ASkirmishCharacter::ReceivePickup(int32 NewAmmo) /*int32 NewPoints,*/
//{
//	//AddPoints(NewPoints);
//	AddAmmo(NewAmmo);
//
//}

void ASkirmishCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASkirmishCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ASkirmishCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ASkirmishCharacter::Look);

		// Fire - press to fire, hold for automatic weapons
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &ASkirmishCharacter::StartFire);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &ASkirmishCharacter::StopFire);

		// Aim - hold Right Mouse Button
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &ASkirmishCharacter::StartAiming);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &ASkirmishCharacter::StopAiming);

		// Reload + Weapon Switch - 1 and 2
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &ASkirmishCharacter::Reload);
		EnhancedInputComponent->BindAction(WeaponOneAction, ETriggerEvent::Started, this, &ASkirmishCharacter::SelectWeaponOne);
		EnhancedInputComponent->BindAction(WeaponTwoAction, ETriggerEvent::Started, this, &ASkirmishCharacter::SelectWeaponTwo);
	}
	else
	{
		UE_LOG(LogSkirmish, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ASkirmishCharacter::Fire()
{
	if (!CurrentWeapon)
	{
		return;
	}
	
	// Local check - instant feedback (the ammo is replicated to the owner)
	if (CurrentWeapon->GetAmmo() <= 0)
	{
		UKismetSystemLibrary::PrintString(this, TEXT("Out of ammo!"), true, false, FLinearColor::Yellow, 1.f);
		Reload();
		return;
	}
	ServerFire(GetAimTarget());
}

void ASkirmishCharacter::StartFire()
{
	Fire();
	// Keep firing while the button is held - at the weapon's own rate
	if (CurrentWeapon && CurrentWeapon->IsAutomatic())
	{
		GetWorldTimerManager().SetTimer(AutoFireTimer, this, &ASkirmishCharacter::Fire,
			CurrentWeapon->GetTimeBetweenShots(), true);
	}
}

void ASkirmishCharacter::StopFire()
{
	GetWorldTimerManager().ClearTimer(AutoFireTimer);
}

void ASkirmishCharacter::HandleWeaponHit(AActor* HitActor, FVector Location)
{
	// Any pawn counts as a hit - players now, AI later
	if (Cast<APawn>(HitActor))
	{
		ClientShowHitMarker(HitActor->GetName());
	}

}

void ASkirmishCharacter::ServerFire_Implementation(FVector_NetQuantize AimTarget)
{
	if (IsDead() || !CurrentWeapon)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const ASkirmishGameState* SkirmishGameState = World->GetGameState<ASkirmishGameState>();
	if (SkirmishGameState && !SkirmishGameState->CanFire())
	{
		return;
	}

	// Never trust the client : the target must be roughly where this player is looking
	const FVector ToTarget = (FVector(AimTarget) - GetActorLocation()).GetSafeNormal();
	if (FVector::DotProduct(ToTarget, GetBaseAimRotation().Vector()) < 0.5f)
	{
		return;
	}
	CurrentWeapon->Fire(AimTarget, bIsAiming);
}

void ASkirmishCharacter::OnRep_Health()
{

	UpdateLabel();

	if (IsDead())
	{
		HandleDeath();
	}

}

void ASkirmishCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void ASkirmishCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

//void ASkirmishCharacter::OnRep_Points()
//{
//	UpdateLabel();
//}

void ASkirmishCharacter::UpdateLabel()
{
	if (StatusLabel)
	{
		StatusLabel->SetText(FText::FromString(FString::Printf(TEXT("%.0f HP"), Health))); //it works but only after picking up a health pickup. Need to fix this so it works on spawn as well
	}
}

void ASkirmishCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Possession has finished - now the HUD can be told about our ammo
	if (CurrentWeapon)
	{
		CurrentWeapon->NotifyAmmoChanged();
	}

}

void ASkirmishCharacter::Tick(float DeltaSeconds)
{

	Super::Tick(DeltaSeconds);

	const FString Local = UEnum::GetValueAsString(GetLocalRole());
	const FString Remote = UEnum::GetValueAsString(GetRemoteRole());

	if (IsLocallyControlled() && FollowCamera)
	{
		const float TargetFOV = bIsAiming ? AimFOV : DefaultFOV;
		FollowCamera->SetFieldOfView(FMath::FInterpTo(FollowCamera->FieldOfView, TargetFOV, DeltaSeconds, FOVInterpSpeed));
	}

	RoleLabel->SetText(FText::FromString(FString::Printf(TEXT("Local: %s\nRemote: %s"), *Local, *Remote)));

}

void ASkirmishCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void ASkirmishCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ASkirmishCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void ASkirmishCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void ASkirmishCharacter::HandleDeath()
{
	if (bDeathHandled)
	{
		return;
	}
	bDeathHandled = true;
	GetWorldTimerManager().ClearTimer(AutoFireTimer);
	
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->DisableMovement();
	}
	
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	
	USkeletalMeshComponent* DisplayMesh = GetDisplayMesh();
	// Physics on a server nobody can see is wasted work
	if (DisplayMesh && GetNetMode() != NM_DedicatedServer)
	{
		DisplayMesh->SetCollisionProfileName(TEXT("Ragdoll"));
		DisplayMesh->SetSimulatePhysics(true);
	}
	
	if (StatusLabel)
	{
		StatusLabel->SetVisibility(false);
	}
}

void ASkirmishCharacter::StartAiming()
{
	SetAiming(true);
}

void ASkirmishCharacter::StopAiming()
{
	SetAiming(false);
}

void ASkirmishCharacter::SetAiming(bool bNewAiming)
{
	if (IsDead())
	{
		return;
	}
	// 1. Change it locally straight away - no waiting for the server
	bIsAiming = bNewAiming;
	ApplyAimingState();
	// 2. Tell the server
	if (!HasAuthority())
	{
		ServerSetAiming(bNewAiming);
	}
}

void ASkirmishCharacter::ServerSetAiming_Implementation(bool bNewAiming)
{
	bIsAiming = bNewAiming;
	ApplyAimingState();
}

void ASkirmishCharacter::OnRep_IsAiming()
{
	ApplyAimingState();
}

void ASkirmishCharacter::ApplyAimingState()
{
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = bIsAiming ? AimWalkSpeed : WalkSpeed;
	}
}

FVector ASkirmishCharacter::GetAimTarget() const
{
	UWorld* World = GetWorld();
	if (!World || !FollowCamera)
	{
		return GetActorLocation() + GetActorForwardVector() * 10000.f;
	}
	const FVector Start = FollowCamera->GetComponentLocation();
	const FVector End = Start + FollowCamera->GetForwardVector() * 10000.f;
	
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	if (CurrentWeapon)
	{
		Params.AddIgnoredActor(CurrentWeapon);
	}

	FHitResult Hit;
	if (World->LineTraceSingleByChannel(Hit, Start, End, ECC_Weapon, Params))
	{
		return Hit.ImpactPoint;
	}
	return End;
}