// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "SkirmishSessionSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSkirmishLoginComplete, bool, bWasSuccessful, const FString&, PlayerName);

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

private:

	IOnlineIdentityPtr GetIdentityInterface() const;

	void HandleLoginComplete(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error);
	FDelegateHandle LoginCompleteHandle;

	/** Address and port of the Developer Authentication Tool */
	const FString DevAuthAddress = TEXT("localhost:6300");
};
