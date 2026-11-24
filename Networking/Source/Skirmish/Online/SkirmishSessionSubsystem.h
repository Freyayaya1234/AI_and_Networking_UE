// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Core/SkirmishTypes.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "SkirmishSessionSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSkirmishLoginComplete, bool, bWasSuccessful, const FString&, PlayerName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSkirmishSessionsFound, const TArray<FSkirmishSessionResult>&, Results);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSkirmishSessionAction, bool, bWasSuccessful);

/** Every online feature of Skirmish : login, hosting, finding and joining games */
UCLASS()
class SKIRMISH_API USkirmishSessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Developer Authentication Tool login, or the Epic account web page when CredentialName is empty */
	UFUNCTION(BlueprintCallable, Category = "Online")
	void Login(const FString& CredentialName);

	UFUNCTION(BlueprintPure, Category = "Online")
	bool IsLoggedIn() const;

	UFUNCTION(BlueprintPure, Category = "Online")
	FString GetPlayerName() const;

	/** The menus listen to this - the subsystem never knows about any widget */
	UPROPERTY(BlueprintAssignable, Category = "Online")
	FOnSkirmishLoginComplete OnLoginComplete;

	UFUNCTION(BlueprintCallable, Category = "Online")
	void HostGame(ESkirmishGameType GameType, int32 MaxPlayers = 8);

	UFUNCTION(BlueprintCallable, Category = "Online")
	void FindGames();

	UFUNCTION(BlueprintCallable, Category = "Online")
	void JoinGame(int32 Index);

	UFUNCTION(BlueprintPure, Category = "Online")
	ESkirmishGameType GetHostedGameType() const { return HostedGameType; }

	UPROPERTY(BlueprintAssignable, Category = "Online")
	FOnSkirmishSessionsFound OnSessionsFound;

	UPROPERTY(BlueprintAssignable, Category = "Online")
	FOnSkirmishSessionAction OnHostComplete;

	UPROPERTY(BlueprintAssignable, Category = "Online")
	FOnSkirmishSessionAction OnJoinComplete;

	/** Joins a game of this type with a free slot, or hosts one */
	UFUNCTION(BlueprintCallable, Category = "Online")
	void QuickMatch(ESkirmishGameType GameType);

	/** Leaves the session and returns to the main menu (the host takes everyone back) */
	UFUNCTION(BlueprintCallable, Category = "Online")
	void LeaveGame();


private:

	IOnlineIdentityPtr GetIdentityInterface() const;

	void HandleLoginComplete(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error);
	FDelegateHandle LoginCompleteHandle;

	/** Address and port of the Developer Authentication Tool */
	const FString DevAuthAddress = TEXT("localhost:6300");

	IOnlineSessionPtr GetSessionInterface() const;

	/** Destroys an old session first (if there is one), then runs Next */
	void ClearSessionThen(TFunction<void()> Next);

	void HandleDestroySessionComplete(FName SessionName, bool bWasSuccessful);
	void HandleCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void HandleFindSessionsComplete(bool bWasSuccessful);
	void HandleJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);

	TSharedPtr<FOnlineSessionSearch> SessionSearch;
	TFunction<void()> AfterDestroy;
	ESkirmishGameType HostedGameType = ESkirmishGameType::AllVsAll;
	
	FDelegateHandle DestroySessionHandle;
	FDelegateHandle CreateSessionHandle;
	FDelegateHandle FindSessionsHandle;
	FDelegateHandle JoinSessionHandle;

	/** Where the host goes after creating the session */
	const FString HostMapPath = TEXT("/Game/Maps/Lvl_Lobby");

	/** Starts a search, optionally only for one game type */
	void StartSearch(bool bFilterGameType, ESkirmishGameType GameType);
	
	void FinishQuickMatch();

	bool bQuickMatchPending = false;
	ESkirmishGameType QuickMatchGameType = ESkirmishGameType::AllVsAll;
};
