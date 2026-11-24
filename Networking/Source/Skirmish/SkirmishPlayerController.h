// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SkirmishPlayerController.generated.h"

class UInputMappingContext;
class USkirmishSessionSubsystem;
class UUserWidget;

/**
 *  Basic PlayerController class for a third person game
 *  Manages input mappings
 */
UCLASS(abstract)
class ASkirmishPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category ="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the mobile controls widget */
	UPROPERTY()
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** If true, the player will use UMG touch controls even if not playing on mobile platforms */
	UPROPERTY(EditAnywhere, Config, Category = "Input|Touch Controls")
	bool bForceTouchControls = false;

	/** Console : EOSLogin Player1 */
	UFUNCTION(Exec)
	void EOSLogin(const FString& CredentialName);

	/** Console : HostGame Team or HostGame AllVsAll */
	UFUNCTION(Exec)
	void HostGame(const FString& GameTypeName);

	/** Console : FindGames */
	UFUNCTION(Exec)
	void FindGames();

	/** Console : JoinGame 0 */
	UFUNCTION(Exec)
	void JoinGame(int32 Index);

	USkirmishSessionSubsystem* GetSkirmishSession() const;

	/** Console : Ready (switches between ready and not ready) */
	UFUNCTION(Exec)
	void Ready();

	UFUNCTION(Server, Reliable)
	void ServerSetReady(bool bReady);

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;

	/** Returns true if the player should use UMG touch controls */
	bool ShouldUseTouchControls() const;

	/** Console : QuickMatch Team or QuickMatch AllVsAll */
	UFUNCTION(Exec)
	void QuickMatch(const FString& GameTypeName);

	/** Console : LeaveGame */
	UFUNCTION(Exec)
	void LeaveGame();
};
