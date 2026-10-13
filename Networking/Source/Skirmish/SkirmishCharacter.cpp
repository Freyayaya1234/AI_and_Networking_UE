// Copyright Epic Games, Inc. All Rights Reserved.

#include "SkirmishCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Net/UnrealNetwork.h" //Added from week 2 task 4
#include "Components/TextRenderComponent.h" //Added from task 2
#include "Kismet/KismetSystemLibrary.h" //Added from week 3 task 1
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

ASkirmishCharacter::ASkirmishCharacter()
{
	//Role Label
	RoleLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("RoleLabel"));
	RoleLabel->SetupAttachment(RootComponent);
	RoleLabel->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
	RoleLabel->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));
	RoleLabel->SetHorizontalAlignment(EHTA_Center);
	RoleLabel->SetWorldSize(18.f);

	//Points label
	PointsLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("PointsLabel"));
	PointsLabel->SetupAttachment(RootComponent);
	PointsLabel->SetRelativeLocation(FVector(0.f, 0.f, 110.f));
	PointsLabel->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));
	PointsLabel->SetHorizontalAlignment(EHTA_Center);
	PointsLabel->SetTextRenderColor(FColor::Yellow);
	PointsLabel->SetText(FText::AsNumber(0));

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

void ASkirmishCharacter::AddPoints(int32 Value)
{

	if (!HasAuthority()) {

		return;
	}

	Points += Value;
	// OnRep is NOT called automatically on the server in C++
	UpdateLabel();

}

void ASkirmishCharacter::AddAmmo(int32 Amount)
{
	if (!HasAuthority()) return;
	Ammo += Amount;
	UpdateLabel();
}

void ASkirmishCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{

	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ASkirmishCharacter, Points);
	DOREPLIFETIME_CONDITION(ASkirmishCharacter, Ammo, COND_OwnerOnly);

}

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

void ASkirmishCharacter::ServerFire_Implementation()
{

	UKismetSystemLibrary::PrintString(this, TEXT("ServerFire running"), true, true, FLinearColor::Yellow, 2.f);

	// The server makes the real decision
	const float Now = GetWorld()->GetTimeSeconds();
	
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
	GetWorld()->SpawnActor<ASkirmishProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, Params);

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

void ASkirmishCharacter::OnRep_Points()
{
	UpdateLabel();
}

void ASkirmishCharacter::UpdateLabel()
{
	PointsLabel->SetText(FText::FromString(FString::Printf(TEXT("%d pts | %d ammo"), Points, Ammo)));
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
