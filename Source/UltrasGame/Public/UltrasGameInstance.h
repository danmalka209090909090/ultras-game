#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "UltrasTypes.h"
#include "UltrasGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRankChanged, EUltrasRank, NewRank);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnArrested);

/**
 * Lives for the whole session. Holds the player profile and the career rules
 * (reputation -> rank, police heat -> arrest / stadium ban).
 */
UCLASS()
class ULTRASGAME_API UUltrasGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Ultras") FUltrasPlayerProfile Profile;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ultras") TObjectPtr<UDataTable> TeamsTable;

	/** Reputation needed to reach each rank, indexed by EUltrasRank. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ultras")
	TArray<int32> RankThresholds = { 0, 100, 300, 700, 1500 };

	UPROPERTY(BlueprintAssignable) FOnRankChanged OnRankChanged;
	UPROPERTY(BlueprintAssignable) FOnArrested OnArrested;

	UFUNCTION(BlueprintCallable, Category = "Ultras") void AddReputation(int32 Amount);

	/** Adds police heat; above 100 the player is arrested and banned. */
	UFUNCTION(BlueprintCallable, Category = "Ultras") void AddPoliceHeat(int32 Amount);

	/** Call after each match day: heat cools down, bans count down. */
	UFUNCTION(BlueprintCallable, Category = "Ultras") void EndMatchDay();

	UFUNCTION(BlueprintPure, Category = "Ultras") bool IsBannedFromStadium() const { return Profile.StadiumBanMatches > 0; }

	UFUNCTION(BlueprintPure, Category = "Ultras") bool GetPlayerTeam(FUltrasTeamRow& OutTeam) const;

	UFUNCTION(BlueprintCallable, Category = "Ultras|Save") bool SaveProfile(const FString& Slot = TEXT("Main"));
	UFUNCTION(BlueprintCallable, Category = "Ultras|Save") bool LoadProfile(const FString& Slot = TEXT("Main"));

private:
	void RecalculateRank();
};
