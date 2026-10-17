// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TimelineComponent.h"
#include "MovingNavPlatform.generated.h"

class UStaticMeshComponent;
class UCurveFloat;

UCLASS()
class AI_CPP_API AMovingNavPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovingNavPlatform();
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	// The 0 -> 1 -> 0 curve asset
	UPROPERTY(EditAnywhere, Category = "Movement")
	TObjectPtr<UCurveFloat> MovementCurve;

	// How far to move up on Z
	UPROPERTY(EditAnywhere, Category = "Movement")
	float Offset = 100.f;

private:

	UFUNCTION()
	void HandleTimelineProgress(float Value);

	FTimeline MoveTimeline;
	FVector StartLocation = FVector::ZeroVector;

};
