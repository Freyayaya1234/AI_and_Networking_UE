#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SkirmishHUDWidget.generated.h"

class UTextBlock;

UCLASS()
class SKIRMISH_API USkirmishHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:

	// Equivalent of Event Construct / Event Destruct
	virtual void NativeConstruct() override;

	virtual void NativeDestruct() override;

	// BindWidget : these names must match the widgets in the Designer
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PhaseText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ScoreboardText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> KillFeedText;

	UPROPERTY(EditDefaultsOnly, Category = "Kill Feed")
	int32 MaxFeedLines = 5;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> AmmoText;

private:

	/** Reads the GameState and updates the phase and scoreboard */
	void UpdateMatchInfo();

	/** Subscriber for the event bus - must be a UFUNCTION */
	UFUNCTION()
	void HandleElimination(const FString& KillerName, const FString& VictimName);

	/** Subscriber for OnLocalAmmoChanged - must be a UFUNCTION */
	UFUNCTION()
	void HandleAmmoChanged(int32 Ammo, int32 ReserveAmmo, bool bIsReloading);

	TArray<FString> FeedLines;

	FTimerHandle RefreshTimer;
};