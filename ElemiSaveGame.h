#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ElemiTypes.h"
#include "ElemiSaveGame.generated.h"

UCLASS()
class ELEMI_API UElemiSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, Category="Save")
    FVector PlayerLocation = FVector::ZeroVector;

    UPROPERTY(VisibleAnywhere, Category="Save")
    float PlayerHealth = 100.f;

    UPROPERTY(VisibleAnywhere, Category="Save")
    float PlayerBalance = 0.f;

    UPROPERTY(VisibleAnywhere, Category="Save")
    TArray<EElemiForm> UnlockedForms;

    UPROPERTY(VisibleAnywhere, Category="Save")
    TArray<FInventoryEntry> Inventory;
};
