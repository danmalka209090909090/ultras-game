#include "BarDialogueComponent.h"
#include "UltrasGameInstance.h"

UUltrasGameInstance* UBarDialogueComponent::GetUltrasGI() const
{
	const UWorld* World = GetWorld();
	return World ? Cast<UUltrasGameInstance>(World->GetGameInstance()) : nullptr;
}

const FBarDialogueRow* UBarDialogueComponent::GetRow(FName RowName) const
{
	if (!DialogueTable || RowName.IsNone())
	{
		return nullptr;
	}
	return DialogueTable->FindRow<FBarDialogueRow>(RowName, TEXT("BarDialogue"));
}

void UBarDialogueComponent::StartDialogue()
{
	GoTo(StartRow);
}

void UBarDialogueComponent::GoTo(FName RowName)
{
	const FBarDialogueRow* Row = GetRow(RowName);
	if (!Row)
	{
		CurrentRowName = NAME_None;
		if (UUltrasGameInstance* GI = GetUltrasGI())
		{
			GI->SaveProfile();
		}
		OnFinished.Broadcast();
		return;
	}

	CurrentRowName = RowName;
	OnLine.Broadcast(FormatLine(Row->Speaker), FormatLine(Row->Line), *Row);
}

void UBarDialogueComponent::Continue()
{
	if (const FBarDialogueRow* Row = GetRow(CurrentRowName))
	{
		if (Row->InputType == EDialogueInput::None)
		{
			GoTo(Row->NextRow);
		}
	}
}

bool UBarDialogueComponent::SubmitInput(const FText& Answer)
{
	const FBarDialogueRow* Row = GetRow(CurrentRowName);
	UUltrasGameInstance* GI = GetUltrasGI();
	if (!Row || !GI)
	{
		return false;
	}

	const FString Trimmed = Answer.ToString().TrimStartAndEnd();
	if (Trimmed.IsEmpty())
	{
		return false;
	}

	FUltrasPlayerProfile& P = GI->Profile;
	switch (Row->ProfileField)
	{
	case EProfileField::Name:     P.Name = FText::FromString(Trimmed); break;
	case EProfileField::Origin:   P.Origin = FText::FromString(Trimmed); break;
	case EProfileField::Hometown: P.Hometown = FText::FromString(Trimmed); break;
	case EProfileField::Age:
	{
		if (!Trimmed.IsNumeric()) return false;
		const int32 Age = FCString::Atoi(*Trimmed);
		if (Age < 14 || Age > 70) return false;
		P.Age = Age;
		break;
	}
	default: break;
	}

	GoTo(Row->NextRow);
	return true;
}

void UBarDialogueComponent::SubmitChoice(int32 ChoiceIndex)
{
	const FBarDialogueRow* Row = GetRow(CurrentRowName);
	UUltrasGameInstance* GI = GetUltrasGI();
	if (!Row || !GI || !Row->Choices.IsValidIndex(ChoiceIndex))
	{
		return;
	}

	const FBarDialogueChoice& Choice = Row->Choices[ChoiceIndex];
	FUltrasPlayerProfile& P = GI->Profile;

	if (Choice.GivesRole != EUltrasRole::None)
	{
		P.Role = Choice.GivesRole;
	}
	if (!Choice.ProfileValue.IsEmpty())
	{
		switch (Row->ProfileField)
		{
		case EProfileField::Origin:   P.Origin = Choice.ProfileValue; break;
		case EProfileField::Hometown: P.Hometown = Choice.ProfileValue; break;
		case EProfileField::Name:     P.Name = Choice.ProfileValue; break;
		default: break;
		}
	}
	if (Choice.ReputationDelta != 0)
	{
		GI->AddReputation(Choice.ReputationDelta);
	}

	GoTo(Choice.NextRow);
}

FText UBarDialogueComponent::FormatLine(const FText& Raw) const
{
	FFormatNamedArguments Args;
	if (const UUltrasGameInstance* GI = GetUltrasGI())
	{
		const FUltrasPlayerProfile& P = GI->Profile;
		Args.Add(TEXT("Name"), P.Name);
		Args.Add(TEXT("Age"), FText::AsNumber(P.Age));
		Args.Add(TEXT("Origin"), P.Origin);
		Args.Add(TEXT("Hometown"), P.Hometown);

		FUltrasTeamRow Team;
		if (GI->GetPlayerTeam(Team))
		{
			Args.Add(TEXT("Team"), Team.TeamName);
			Args.Add(TEXT("Group"), Team.UltrasGroupName);
			Args.Add(TEXT("Bar"), Team.BarName);
		}
	}
	return FText::Format(Raw, Args);
}
