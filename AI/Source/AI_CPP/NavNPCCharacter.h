// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NavNPCCharacter.generated.h"

class UNavigationQueryFilter;

UCLASS()
class AI_CPP_API ANavNPCCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ANavNPCCharacter();

	// The actor this NPC should move to (assigned per instance)
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Targets")
	TObjectPtr<AActor> GoalTarget;

	// Optional per-NPC cost overrides (class reference)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "NavigationClass")
	TSubclassOf<UNavigationQueryFilter> FilterClass;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Avoidance")
	bool bUseAvoidance = false;

	// How far this NPC looks for others to avoid
	UPROPERTY(EditAnywhere, Category = "Avoidance", meta = (EditCondition = "bUseAvoidance"))
	float AvoidanceRadius = 500.f;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
