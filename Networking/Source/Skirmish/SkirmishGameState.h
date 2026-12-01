// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Core/SkirmishTypes.h"
#include "SkirmishGameState.generated.h"

UENUM(BlueprintType)
enum class ESkirmishMatchPhase : uint8
{
	Warmup,
	InProgress,
	MatchOver
};

UCLASS()
class SKIRMISH_API ASkirmishGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	/** Server only */
	void SetPhase(ESkirmishMatchPhase NewPhase);
	ESkirmishMatchPhase GetPhase() const { return Phase; }

	// Rules for the current phase - can be checked on any machine
	bool CanDealDamage() const { return Phase == ESkirmishMatchPhase::InProgress; }
	
	bool CanFire() const { return Phase != ESkirmishMatchPhase::MatchOver; }
	
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Match")
	int32 RemainingSeconds = 0;
	
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Match")
	TObjectPtr<APlayerState> Winner;

	/** Server calls this - runs on every machine */
	UFUNCTION(NetMulticast, Reliable)
	void MulticastElimination(const FString& KillerName, const FString& VictimName);

	UFUNCTION(BlueprintPure, Category = "Match")
	FString GetPhaseText() const;

	UFUNCTION(BlueprintPure, Category = "Match")
	FString GetScoreboardText() const;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Match")
	ESkirmishGameType GameType = ESkirmishGameType::AllVsAll;

	/** Kills per team : [0] Red, [1] Blue */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Match")
	TArray<int32> TeamScores;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Match")
	int32 WinningTeam = INDEX_NONE;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Match")
	bool bWaitingForPlayers = false;

	bool IsTeamGame() const { return GameType == ESkirmishGameType::Team; }
	static FString GetTeamName(int32 TeamIndex);

protected:
	
	UPROPERTY(ReplicatedUsing = OnRep_Phase, BlueprintReadOnly, Category = "Match")
	ESkirmishMatchPhase Phase = ESkirmishMatchPhase::Warmup;
	
	UFUNCTION()
	void OnRep_Phase();
	
	/** Runs on every machine when the phase changes */
	void HandlePhaseChanged();
	
};
