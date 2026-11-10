// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SkirmishPickup.generated.h"

class ASkirmishWeapon;
class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class SKIRMISH_API ASkirmishPickup : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASkirmishPickup();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")
	TObjectPtr<USphereComponent> Trigger;

	UPROPERTY(EditAnywhere, Category = "Pickup")
	int32 HealthAmount = 0;

	UPROPERTY(EditAnywhere, Category = "Pickup")
	int32 AmmoAmount = 5;

	// protected
	UPROPERTY(EditAnywhere, Category = "Pickup")
	TSubclassOf<ASkirmishWeapon> WeaponClass;

	UFUNCTION()
	void OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,bool bFromSweep, const FHitResult& SweepResult);

};
