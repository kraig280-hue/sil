#pragma once

#include "CoreMinimal.h"
#include "ElemiTypes.generated.h"

UENUM(BlueprintType)
enum class EElemiForm : uint8
{
    Standard UMETA(DisplayName="Standard"),
    Fire     UMETA(DisplayName="Fire"),
    Earth    UMETA(DisplayName="Earth"),
    Air      UMETA(DisplayName="Air"),
    Water    UMETA(DisplayName="Water")
};

UENUM(BlueprintType)
enum class EElemiDifficulty : uint8
{
    Normal  UMETA(DisplayName="Normal"),
    Hardcore UMETA(DisplayName="Hardcore")
};

USTRUCT(BlueprintType)
struct FInventoryEntry
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame)
    FName ItemId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame)
    int32 Quantity = 0;
};
