#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "UltrasTypes.generated.h"

/** Career ladder inside the ultras organization. */
UENUM(BlueprintType)
enum class EUltrasRank : uint8
{
	NewFan        UMETA(DisplayName = "אוהד חדש"),
	Youngster     UMETA(DisplayName = "צעיר בארגון"),
	Drummer       UMETA(DisplayName = "מתופף / דגלן"),
	Capo          UMETA(DisplayName = "קאפו"),
	Leader        UMETA(DisplayName = "ראש ארגון")
};

/** Where the story starts. */
UENUM(BlueprintType)
enum class EStartRegion : uint8
{
	Israel        UMETA(DisplayName = "בארץ"),
	Abroad        UMETA(DisplayName = "בחו\"ל")
};

/** First job the boss hands you at the bar meeting. */
UENUM(BlueprintType)
enum class EUltrasRole : uint8
{
	None          UMETA(DisplayName = "ללא"),
	Drums         UMETA(DisplayName = "תופים"),
	Flags         UMETA(DisplayName = "דגלים ובאנרים"),
	March         UMETA(DisplayName = "צעדה"),
	Graffiti      UMETA(DisplayName = "גרפיטי"),
	Social        UMETA(DisplayName = "רשתות חברתיות")
};

/** Everything the game knows about the player's character. */
USTRUCT(BlueprintType)
struct FUltrasPlayerProfile
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Name;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "14", ClampMax = "70")) int32 Age = 18;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Origin;     // מוצא
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Hometown;   // עיר בארץ
	UPROPERTY(EditAnywhere, BlueprintReadWrite) EStartRegion StartRegion = EStartRegion::Israel;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName TeamId;     // row name in DT_Teams
	UPROPERTY(EditAnywhere, BlueprintReadWrite) EUltrasRole Role = EUltrasRole::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite) EUltrasRank Rank = EUltrasRank::NewFan;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 Reputation = 0;  // כבוד בארגון
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 PoliceHeat = 0;  // 0-100, כמה המשטרה עליך
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 StadiumBanMatches = 0; // משחקי הרחקה שנשארו
};

/** One row of DT_Teams (imported from Content/Data/Teams.json). */
USTRUCT(BlueprintType)
struct FUltrasTeamRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText TeamName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText City;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Stadium;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText UltrasGroupName; // fictional group name
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText BarName;         // where the organization meets
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FLinearColor PrimaryColor = FLinearColor::White;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FLinearColor SecondaryColor = FLinearColor::Black;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FName> Rivals;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 DrumBPM = 120;   // tempo of the stand drum
};
