// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NoiseBottle.generated.h"

class UStaticMeshComponent;
class UAIPerceptionStimuliSourceComponent;

UCLASS()
class AI_CPP_API ANoiseBottle : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ANoiseBottle();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BottleMesh;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UAIPerceptionStimuliSourceComponent> StimuliSource;

	UPROPERTY(EditAnywhere, Category = "Noise")
	float Loudness = 1.f;

	// Stops one bounce reporting many noises
	UPROPERTY(EditAnywhere, Category = "Noise")
	float NoiseCooldown = 0.5f;

private:
	// Equivalent of On Component Hit
	UFUNCTION()
	void OnBottleHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	float LastNoiseTime = -1000.f;

};
