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
#include "SkirmishGameMode.h"
#include "Skirmish.h"

void ASkirmishCharacter::BeginPlay()
{
	Super::BeginPlay();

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

}

void ASkirmishCharacter::OnRep_Ammo()
{
	UpdateLabel();
}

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
	if (SkinMaterial)
	{
		GetMesh()->SetMaterial(0, SkinMaterial);
	}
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
		//StatusLabel->SetText(FText::AsNumber(0));

	}

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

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
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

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

void ASkirmishCharacter::AddAmmo(int32 Amount)
{
	if (!HasAuthority()) return;
	Ammo += Amount;
	UpdateLabel();
}

void ASkirmishCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{

	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	/*DOREPLIFETIME(ASkirmishCharacter, Points);*/
	DOREPLIFETIME_CONDITION(ASkirmishCharacter, Ammo, COND_OwnerOnly);
	DOREPLIFETIME(ASkirmishCharacter, Health);
	DOREPLIFETIME(ASkirmishCharacter, SkinMaterial);

}

void ASkirmishCharacter::ReceivePickup(int32 HealthAmount, int32 AmmoAmount)
{
	if (HealthAmount > 0)
	{
		Heal(HealthAmount);
	}
	if (AmmoAmount > 0)
	{
		AddAmmo(AmmoAmount);
	}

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

		// Fire
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &ASkirmishCharacter::Fire);
	}
	else
	{
		UE_LOG(LogSkirmish, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ASkirmishCharacter::Fire()
{

	UKismetSystemLibrary::PrintString(this, TEXT("Fire pressed"), true, true, FLinearColor::Green, 2.f);

	// Local check - instant feedback, saves a pointless request
	if (Ammo <= 0)
	{
		UKismetSystemLibrary::PrintString(this, TEXT("Out of ammo!"), true, false, FLinearColor::Yellow,
			1.f);
		return;
	}
	
	// Ask the server to fire
	ServerFire();

}

void ASkirmishCharacter::HandleProjectileHit(AActor* HitActor, FVector Location)
{
	// Any pawn counts as a hit - players now, AI later
	if (Cast<APawn>(HitActor))
	{
		ClientShowHitMarker(HitActor->GetName());
	}

}

void ASkirmishCharacter::ServerFire_Implementation()
{

	UKismetSystemLibrary::PrintString(this, TEXT("ServerFire running"), true, true, FLinearColor::Yellow, 2.f);

	if (IsDead())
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

	// The server makes the real decision
	const float Now = World->GetTimeSeconds();
	
	if (!ProjectileClass || Ammo <= 0 || Now - LastFireTime < FireCooldown) {
		
		return;
	}
	
	LastFireTime = Now;
	Ammo--;
	UpdateLabel(); // OnRep_Ammo does not run on the server

	const FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 100.f + FVector(0.f, 0.f, 40.f);
	const FRotator SpawnRotation = GetActorRotation();

	FActorSpawnParameters Params;
	Params.Owner = this; // who fired
	Params.Instigator = this; // used for damage later
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	//GetWorld()->SpawnActor<ASkirmishProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, Params);

	ASkirmishProjectile* Projectile = World->SpawnActor<ASkirmishProjectile>(ProjectileClass, SpawnLocation, GetActorRotation(), Params);
	if (Projectile)
	{
		// Equivalent of Bind Event to OnProjectileHit
		Projectile->OnProjectileHit.AddDynamic(this, &ASkirmishCharacter::HandleProjectileHit);
	}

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
	//StatusLabel->SetText(FText::FromString(FString::Printf(TEXT("%d ammo"), Ammo))); //Points, %d pts | -> removed
	if (StatusLabel)
	{
		StatusLabel->SetText(FText::FromString(FString::Printf(TEXT("%.0f HP | %d ammo"), Health, Ammo)));
	}
}

void ASkirmishCharacter::Tick(float DeltaSeconds)
{

	Super::Tick(DeltaSeconds);

	const FString Local = UEnum::GetValueAsString(GetLocalRole());
	const FString Remote = UEnum::GetValueAsString(GetRemoteRole());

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
	
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->DisableMovement();
	}
	
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	
	if (USkeletalMeshComponent* CharacterMesh = GetMesh())
	{
		CharacterMesh->SetCollisionProfileName(TEXT("Ragdoll"));
		CharacterMesh->SetSimulatePhysics(true);
	}
	
	if (StatusLabel)
	{
		StatusLabel->SetVisibility(false);
	}
}