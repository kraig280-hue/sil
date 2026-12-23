#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ElemiTypes.h"
#include "ElemiBalanceComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBalanceChanged, float, NewBalance, EElemiForm, ActiveForm);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBalanceOverload);

UCLASS(ClassGroup=(Elemi), meta=(BlueprintSpawnableComponent))
class ELEMI_API UElemiBalanceComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UElemiBalanceComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Balance")
    float MaxBalance = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Balance")
    float FireDrainPerSecond = 8.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Balance")
    float OtherFormDrainPerSecond = 5.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Balance")
    float StandardRecoveryPerSecond = 12.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Balance")
    EElemiDifficulty Difficulty = EElemiDifficulty::Normal;

    UPROPERTY(BlueprintReadOnly, Category="Balance")
    float CurrentBalance = 0.f;

    UPROPERTY(BlueprintReadOnly, Category="Balance")
    EElemiForm ActiveForm = EElemiForm::Standard;

    UPROPERTY(BlueprintAssignable, Category="Balance")
    FOnBalanceChanged OnBalanceChanged;

    UPROPERTY(BlueprintAssignable, Category="Balance")
    FOnBalanceOverload OnBalanceOverload;

    UFUNCTION(BlueprintCallable, Category="Balance")
    bool SetForm(EElemiForm NewForm);

    UFUNCTION(BlueprintCallable, Category="Balance")
    void SetDifficulty(EElemiDifficulty NewDifficulty);

    UFUNCTION(BlueprintCallable, Category="Balance")
    void AddBalance(float Amount);

    UFUNCTION(BlueprintCallable, Category="Balance")
    float GetBalancePercent() const;

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
    bool bOverloadTriggered = false;
    void Broadcast();
};
