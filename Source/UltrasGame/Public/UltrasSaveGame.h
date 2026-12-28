#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "UltrasTypes.h"
#include "UltrasSaveGame.generated.h"

UCLASS()
class ULTRASGAME_API UUltrasSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY() FUltrasPlayerProfile Profile;
};
