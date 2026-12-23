#include "ElemiEnemyBase.h"
#include "Kismet/GameplayStatics.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ElemiCharacter.h"
#include "Components/StaticMeshComponent.h"

AElemiEnemyBase::AElemiEnemyBase()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();
    ArtMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ArtMesh"));
    ArtMesh->SetupAttachment(RootComponent);
    ArtMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ArtMesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
}

void AElemiEnemyBase::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
}

void AElemiEnemyBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AttackCooldown = FMath::Max(0.f, AttackCooldown - DeltaSeconds);
    UpdateAwareness();
}

void AElemiEnemyBase::UpdateAwareness()
{
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player) return;

    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    const float DetectRange = Tactic == EForestEnemyTactic::BlindFaun
        ? DetectionRadius * (Player->GetVelocity().Size() > 100.f ? 1.35f : 0.70f)
        : DetectionRadius * 0.82f;

    if (Distance <= DetectRange)
    {
        TargetPlayer = Player;
        if (AAIController* AI = Cast<AAIController>(GetController()))
        {
            AI->MoveToActor(Player, AttackRange * 0.8f);
            if (Tactic == EForestEnemyTactic::ShadowStalker)
            {
                // The shadow closes distance more aggressively once it has acquired the player.
                GetCharacterMovement()->MaxWalkSpeed = 520.f;
            }
            else
            {
                // The blind faun relies on vibration: it detects running/jumping more readily.
                GetCharacterMovement()->MaxWalkSpeed = 360.f;
            }
        }

        if (Distance <= AttackRange && AttackCooldown <= 0.f)
        {
            if (AElemiCharacter* Elemi = Cast<AElemiCharacter>(Player))
            {
                Elemi->ReceiveDamage(Damage);
                AttackCooldown = 1.6f;
            }
        }
    }
    else
    {
        TargetPlayer.Reset();
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
    }
}

void AElemiEnemyBase::ApplyDamage(float Amount)
{
    Health = FMath::Clamp(Health - FMath::Max(0.f, Amount), 0.f, MaxHealth);
    if (Health <= 0.f) Destroy();
}
