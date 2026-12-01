// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SkirmishGameState.h" //do not put core in front or you get an error (week 4 l4)
#include "Core/SkirmishTypes.h"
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

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

	/** Runs for new players (PostLogin) AND players arriving by seamless travel */
	virtual void GenericPlayerInitialization(AController* NewPlayer) override;

	/** Friendly fire check, asked by the character before taking damage */
	bool CanDamage(AController* InstigatorController, AController* VictimController) const;

	virtual void Logout(AController* Exiting) override;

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

	/** Used when the map is opened without ?GameType= (for example, Play in the editor) */
	UPROPERTY(EditDefaultsOnly, Category = "Match")
	ESkirmishGameType DefaultGameType = ESkirmishGameType::AllVsAll;

	/** Team outlines : [0] Red, [1] Blue */
	UPROPERTY(EditDefaultsOnly, Category = "Players")
	TArray<TObjectPtr<UMaterialInterface>> TeamOutlineMaterials;

	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 TeamKillLimit = 20;

	/** The warmup waits until this many players have joined */
	UPROPERTY(EditDefaultsOnly, Category = "Match")
	int32 MinPlayersToStart = 2;

private:

	void RespawnPlayer(TWeakObjectPtr<AController> Controller);

	int32 SkinCount = 0;

	void EnterPhase(ESkirmishMatchPhase NewPhase);
	void TickMatchTimer();
	void EndMatch(APlayerState* Winner);
	void ResetMatch();

	APlayerState* GetTopPlayer() const;
	FTimerHandle MatchTimer;

	ESkirmishGameType GameType = ESkirmishGameType::AllVsAll;
	bool IsTeamGame() const { return GameType == ESkirmishGameType::Team; }
	int32 PickTeam() const;
	int32 GetLeadingTeam() const;
	void EndTeamMatch(int32 WinningTeam);

};



