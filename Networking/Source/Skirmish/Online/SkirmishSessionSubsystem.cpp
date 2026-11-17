// Fill out your copyright notice in the Description page of Project Settings.


#include "Online/SkirmishSessionSubsystem.h"
#include "OnlineSubsystem.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

IOnlineIdentityPtr USkirmishSessionSubsystem::GetIdentityInterface() const
{
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (!OnlineSubsystem)
	{
		return nullptr;
	}
	return OnlineSubsystem->GetIdentityInterface();
}

void USkirmishSessionSubsystem::Login(const FString& CredentialName)
{
	IOnlineIdentityPtr IdentityInterface = GetIdentityInterface();
	if (!IdentityInterface.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("No online identity - is the Online Subsystem EOS plugin enabled ? "));
		return;
	}
	
	if (IsLoggedIn())
	{
		OnLoginComplete.Broadcast(true, GetPlayerName());
		return;
	}
	
	FOnlineAccountCredentials Credentials;
	if (CredentialName.IsEmpty())
	{
		// Opens the Epic account login in a web browser
		Credentials.Type = TEXT("accountportal");
	}
	else
	{
		// Uses an account already logged in to the Developer Authentication Tool
		Credentials.Type = TEXT("developer");
		Credentials.Id = DevAuthAddress;
		Credentials.Token = CredentialName;
	}
	
	LoginCompleteHandle = IdentityInterface->AddOnLoginCompleteDelegate_Handle(0, FOnLoginCompleteDelegate::CreateUObject(this, &USkirmishSessionSubsystem::HandleLoginComplete));
	IdentityInterface->Login(0, Credentials);
}

void USkirmishSessionSubsystem::HandleLoginComplete(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error)
{
	IOnlineIdentityPtr IdentityInterface = GetIdentityInterface();
	if (IdentityInterface.IsValid())
	{
		IdentityInterface->ClearOnLoginCompleteDelegate_Handle(0, LoginCompleteHandle);
	}
	
	const FString Message = bWasSuccessful
		? FString::Printf(TEXT("Logged in as %s"), *GetPlayerName())
		: FString::Printf(TEXT("Login failed : %s"), *Error);
	
	UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, bWasSuccessful ? FColor::Green : FColor::Red, Message);
	}
	
	OnLoginComplete.Broadcast(bWasSuccessful, GetPlayerName());
	if (bWasSuccessful)
	{
		UGameInstance* GameInstance = GetGameInstance();
		APlayerController* PlayerController = GameInstance ? GameInstance -> GetFirstLocalPlayerController() : nullptr;
		
		if (PlayerController)
		{
			// Ask the server to put the Epic name on our Player State (kill feed, scoreboard)
			PlayerController->SetName(GetPlayerName());
		}
	}
}

bool USkirmishSessionSubsystem::IsLoggedIn() const
{
	IOnlineIdentityPtr IdentityInterface = GetIdentityInterface();
	return IdentityInterface.IsValid() && IdentityInterface->GetLoginStatus(0) == ELoginStatus::LoggedIn;
}

FString USkirmishSessionSubsystem::GetPlayerName() const
{
	IOnlineIdentityPtr IdentityInterface = GetIdentityInterface();
	if (!IdentityInterface.IsValid())
	{
		return FString();
	}
	return IdentityInterface->GetPlayerNickname(0);
}