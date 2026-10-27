// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SkirmishGameState.h" //do not put core in front or you get an error (week 4 l4)
#include "GameFramework/GameModeBase.h"
#include "SkirmishGameMode.generated.h"

/**
 *  Simple GameMode for a third person game
 */
UCLASS(abstract)
class ASkirmishGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	
	/** Constructor */
	ASkirmishGameMode();

	virtual void BeginPlay() override;

	/** Called by a character when it reaches 0 health (server only) */
	void PlayerEliminated(APawn* Victim, AController* VictimController, AController* KillerController);

	virtual void RestartPlayer(AController* NewPlayer) override;

	virtual void PostLogin(APlayerController* NewPlayer) override;

protected:

	UPROPERTY(EditDefaultsOnly, Category = "Players")
	float RespawnDelay = 3.f;

	UPROPERTY(EditDefaultsOnly, Category = "Players")
	TArray<TObjectPtr<UMaterialInterface>> SkinMaterials;

	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 WarmupTime = 10;

	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 MatchTime = 180;

	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 MatchOverTime = 10;

	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 KillLimit = 10;

private:

	void RespawnPlayer(TWeakObjectPtr<AController> Controller);

	int32 SkinCount = 0;

	void EnterPhase(ESkirmishMatchPhase NewPhase);

	void TickMatchTimer();

	void EndMatch(APlayerState* Winner);

	void ResetMatch();

	APlayerState* GetTopPlayer() const;
	FTimerHandle MatchTimer;

};



