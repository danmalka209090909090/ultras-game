#include "UltrasGameInstance.h"
#include "UltrasSaveGame.h"
#include "Kismet/GameplayStatics.h"

void UUltrasGameInstance::AddReputation(int32 Amount)
{
	Profile.Reputation = FMath::Max(0, Profile.Reputation + Amount);
	RecalculateRank();
}

void UUltrasGameInstance::AddPoliceHeat(int32 Amount)
{
	Profile.PoliceHeat = FMath::Clamp(Profile.PoliceHeat + Amount, 0, 100);

	if (Profile.PoliceHeat >= 100)
	{
		// Arrested: lose some respect, get banned, heat resets.
		Profile.StadiumBanMatches += 3;
		Profile.PoliceHeat = 30;
		AddReputation(-50);
		OnArrested.Broadcast();
	}
}

void UUltrasGameInstance::EndMatchDay()
{
	Profile.PoliceHeat = FMath::Max(0, Profile.PoliceHeat - 10);
	if (Profile.StadiumBanMatches > 0)
	{
		--Profile.StadiumBanMatches;
	}
}

bool UUltrasGameInstance::GetPlayerTeam(FUltrasTeamRow& OutTeam) const
{
	if (!TeamsTable || Profile.TeamId.IsNone())
	{
		return false;
	}
	if (const FUltrasTeamRow* Row = TeamsTable->FindRow<FUltrasTeamRow>(Profile.TeamId, TEXT("GetPlayerTeam")))
	{
		OutTeam = *Row;
		return true;
	}
	return false;
}

bool UUltrasGameInstance::SaveProfile(const FString& Slot)
{
	UUltrasSaveGame* Save = Cast<UUltrasSaveGame>(UGameplayStatics::CreateSaveGameObject(UUltrasSaveGame::StaticClass()));
	Save->Profile = Profile;
	return UGameplayStatics::SaveGameToSlot(Save, Slot, 0);
}

bool UUltrasGameInstance::LoadProfile(const FString& Slot)
{
	if (UUltrasSaveGame* Save = Cast<UUltrasSaveGame>(UGameplayStatics::LoadGameFromSlot(Slot, 0)))
	{
		Profile = Save->Profile;
		return true;
	}
	return false;
}

void UUltrasGameInstance::RecalculateRank()
{
	EUltrasRank NewRank = EUltrasRank::NewFan;
	for (int32 i = RankThresholds.Num() - 1; i >= 0; --i)
	{
		if (Profile.Reputation >= RankThresholds[i])
		{
			NewRank = static_cast<EUltrasRank>(FMath::Min(i, static_cast<int32>(EUltrasRank::Leader)));
			break;
		}
	}

	if (NewRank != Profile.Rank)
	{
		Profile.Rank = NewRank;
		OnRankChanged.Broadcast(NewRank);
	}
}
