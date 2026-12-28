#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/DataTable.h"
#include "UltrasTypes.h"
#include "BarDialogueComponent.generated.h"

/** What kind of answer the current line expects from the player. */
UENUM(BlueprintType)
enum class EDialogueInput : uint8
{
	None,     // just "continue"
	Text,     // free text (name, origin, city)
	Number,   // number (age)
	Choice    // pick one of Choices
};

/** Which profile field the player's answer fills. */
UENUM(BlueprintType)
enum class EProfileField : uint8
{
	None, Name, Age, Origin, Hometown
};

USTRUCT(BlueprintType)
struct FBarDialogueChoice
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Text;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName NextRow;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) EUltrasRole GivesRole = EUltrasRole::None;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 ReputationDelta = 0;
	/** Optional value written to the line's ProfileField (e.g. origin picked from a list). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText ProfileValue;
};

/**
 * One line of the bar meeting (DT_BarDialogue, imported from Content/Data/BarDialogue.json).
 * Line text may use {Name} {Age} {Origin} {Hometown} {Group} {Bar} {Team}.
 */
USTRUCT(BlueprintType)
struct FBarDialogueRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Speaker;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (MultiLine = true)) FText Line;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) EDialogueInput InputType = EDialogueInput::None;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) EProfileField ProfileField = EProfileField::None;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) TArray<FBarDialogueChoice> Choices;
	/** Used when InputType is None/Text/Number. Empty = conversation ends. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName NextRow;
	/** Name of the animation/emote the NPC plays (looked up in Blueprint). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly) FName NpcEmote;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnDialogueLine, const FText&, Speaker, const FText&, Line, const FBarDialogueRow&, Row);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDialogueFinished);

/**
 * Put this on the organization boss NPC in the bar.
 * The UI widget listens to OnLine, shows text/choices, and calls Submit*.
 * Answers are written straight into the player profile — this replaces the boring questionnaire.
 */
UCLASS(ClassGroup = (Ultras), meta = (BlueprintSpawnableComponent))
class ULTRASGAME_API UBarDialogueComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dialogue") TObjectPtr<UDataTable> DialogueTable;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dialogue") FName StartRow = TEXT("Intro_01");

	UPROPERTY(BlueprintAssignable) FOnDialogueLine OnLine;
	UPROPERTY(BlueprintAssignable) FOnDialogueFinished OnFinished;

	UFUNCTION(BlueprintCallable, Category = "Dialogue") void StartDialogue();

	/** For InputType None. */
	UFUNCTION(BlueprintCallable, Category = "Dialogue") void Continue();

	/** For InputType Text / Number. Returns false if the answer is invalid (e.g. empty name). */
	UFUNCTION(BlueprintCallable, Category = "Dialogue") bool SubmitInput(const FText& Answer);

	/** For InputType Choice. */
	UFUNCTION(BlueprintCallable, Category = "Dialogue") void SubmitChoice(int32 ChoiceIndex);

	UFUNCTION(BlueprintPure, Category = "Dialogue") bool IsActive() const { return !CurrentRowName.IsNone(); }

private:
	FName CurrentRowName;

	const FBarDialogueRow* GetRow(FName RowName) const;
	void GoTo(FName RowName);
	FText FormatLine(const FText& Raw) const;
	class UUltrasGameInstance* GetUltrasGI() const;
};
