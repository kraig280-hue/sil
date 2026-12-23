#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ElemiTypes.h"
#include "ElemiEnemyBase.generated.h"

UENUM(BlueprintType)
enum class EForestEnemyTactic : uint8
{
    BlindFaun UMETA(DisplayName="Blind Faun"),
    ShadowStalker UMETA(DisplayName="Shadow Stalker")
};

class UStaticMeshComponent;

UCLASS()
class ELEMI_API AElemiEnemyBase : public ACharacter
{
    GENERATED_BODY()

public:
    AElemiEnemyBase();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy")
    float MaxHealth = 60.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy")
    float Health = 60.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy")
    float DetectionRadius = 1100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy")
    float AttackRange = 180.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy")
    float Damage = 12.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy")
    EForestEnemyTactic Tactic = EForestEnemyTactic::BlindFaun;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    TObjectPtr<UStaticMeshComponent> ArtMesh;

    UFUNCTION(BlueprintCallable, Category="Enemy")
    void ApplyDamage(float Amount);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    TWeakObjectPtr<APawn> TargetPlayer;
    float AttackCooldown = 0.f;
    void UpdateAwareness();
};
