#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ElemiTypes.h"
#include "ElemiCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UElemiBalanceComponent;
class UStaticMeshComponent;
class UStaticMesh;

UCLASS()
class ELEMI_API AElemiCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AElemiCharacter();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    TObjectPtr<UElemiBalanceComponent> BalanceComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    TObjectPtr<UStaticMeshComponent> ArtMesh;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Forms")
    TObjectPtr<UStaticMesh> StandardFormMesh;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Forms")
    TObjectPtr<UStaticMesh> FireFormMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats")
    float MaxHealth = 100.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Stats")
    float Health = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats")
    float MaxStamina = 100.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Stats")
    float Stamina = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
    float StandardAttackDamage = 22.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
    float FireAttackDamage = 38.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
    float AttackRange = 230.f;

    UFUNCTION(BlueprintCallable, Category="Combat")
    void ReceiveDamage(float Damage);

    UFUNCTION(BlueprintCallable, Category="Forms")
    void SwitchForm(EElemiForm NewForm);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void HandleJump();
    void HandleDodge();
    void HandleAttack();
    void SelectStandardForm();
    void SelectFireForm();
    void PerformAttackTrace();
    UFUNCTION()
    void HandleBalanceOverload();
};
