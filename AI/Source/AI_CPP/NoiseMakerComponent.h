// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NoiseMakerComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class AI_CPP_API UNoiseMakerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UNoiseMakerComponent();

	// Plays a sound and reports a noise event at the owner's location
	UFUNCTION(BlueprintCallable, Category = "AI")
	void MakeTestNoise();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<USoundBase> NoiseSound;

	UPROPERTY(EditAnywhere, Category = "AI")
	float Loudness = 1.f;
		
};
