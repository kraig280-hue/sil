#include "ElemiBalanceComponent.h"

UElemiBalanceComponent::UElemiBalanceComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UElemiBalanceComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentBalance = 0.f;
    Broadcast();
}

void UElemiBalanceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (ActiveForm == EElemiForm::Standard)
    {
        CurrentBalance = FMath::Max(0.f, CurrentBalance - StandardRecoveryPerSecond * DeltaTime);
        bOverloadTriggered = false;
    }
    else
    {
        const float Drain = ActiveForm == EElemiForm::Fire ? FireDrainPerSecond : OtherFormDrainPerSecond;
        CurrentBalance = FMath::Min(MaxBalance, CurrentBalance + Drain * DeltaTime);
    }

    if (CurrentBalance >= MaxBalance && !bOverloadTriggered)
    {
        bOverloadTriggered = true;
        if (Difficulty == EElemiDifficulty::Hardcore)
        {
            OnBalanceOverload.Broadcast();
        }
        else
        {
            // Normal difficulty intentionally does not kill the player.
            CurrentBalance = MaxBalance;
        }
    }

    Broadcast();
}

bool UElemiBalanceComponent::SetForm(EElemiForm NewForm)
{
    if (NewForm == ActiveForm) return true;
    ActiveForm = NewForm;
    if (ActiveForm == EElemiForm::Standard) bOverloadTriggered = false;
    Broadcast();
    return true;
}

void UElemiBalanceComponent::SetDifficulty(EElemiDifficulty NewDifficulty)
{
    Difficulty = NewDifficulty;
}

void UElemiBalanceComponent::AddBalance(float Amount)
{
    CurrentBalance = FMath::Clamp(CurrentBalance + Amount, 0.f, MaxBalance);
    Broadcast();
}

float UElemiBalanceComponent::GetBalancePercent() const
{
    return MaxBalance > 0.f ? CurrentBalance / MaxBalance : 0.f;
}

void UElemiBalanceComponent::Broadcast()
{
    OnBalanceChanged.Broadcast(CurrentBalance, ActiveForm);
}
