#include "ElemiCharacter.h"
#include "ElemiBalanceComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "DrawDebugHelpers.h"
#include "ElemiEnemyBase.h"

AElemiCharacter::AElemiCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.f;
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    BalanceComponent = CreateDefaultSubobject<UElemiBalanceComponent>(TEXT("BalanceComponent"));

    ArtMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ArtMesh"));
    ArtMesh->SetupAttachment(RootComponent);
    ArtMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ArtMesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
    GetCharacterMovement()->bOrientRotationToMovement = true;
    bUseControllerRotationYaw = false;
}

void AElemiCharacter::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
    Stamina = MaxStamina;
    BalanceComponent->OnBalanceOverload.AddDynamic(this, &AElemiCharacter::HandleBalanceOverload);
}

void AElemiCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &AElemiCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &AElemiCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &AElemiCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &AElemiCharacter::LookUp);
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &AElemiCharacter::HandleJump);
    PlayerInputComponent->BindAction("Dodge", IE_Pressed, this, &AElemiCharacter::HandleDodge);
    PlayerInputComponent->BindAction("Attack", IE_Pressed, this, &AElemiCharacter::HandleAttack);
    PlayerInputComponent->BindAction("FormStandard", IE_Pressed, this, &AElemiCharacter::SelectStandardForm);
    PlayerInputComponent->BindAction("FormFire", IE_Pressed, this, &AElemiCharacter::SelectFireForm);
}

void AElemiCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Stamina < MaxStamina) Stamina = FMath::Min(MaxStamina, Stamina + 18.f * DeltaSeconds);
}

void AElemiCharacter::MoveForward(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator Yaw(0.f, Controller->GetControlRotation().Yaw, 0.f);
    AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), Value);
}

void AElemiCharacter::MoveRight(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator Yaw(0.f, Controller->GetControlRotation().Yaw, 0.f);
    AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), Value);
}

void AElemiCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AElemiCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
void AElemiCharacter::HandleJump() { Jump(); }

void AElemiCharacter::HandleDodge()
{
    if (Stamina < 20.f) return;
    Stamina -= 20.f;
    // Animation montage and invulnerability window are added with the character asset pass.
    LaunchCharacter(GetActorForwardVector() * 650.f, true, false);
}

void AElemiCharacter::HandleAttack()
{
    if (Stamina < 12.f || Health <= 0.f) return;
    Stamina -= 12.f;
    PerformAttackTrace();
}

void AElemiCharacter::SelectStandardForm() { SwitchForm(EElemiForm::Standard); }
void AElemiCharacter::SelectFireForm() { SwitchForm(EElemiForm::Fire); }

void AElemiCharacter::PerformAttackTrace()
{
    const FVector Start = FollowCamera->GetComponentLocation();
    const FVector End = Start + FollowCamera->GetForwardVector() * AttackRange;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(ElemiAttack), false, this);
    FHitResult Hit;
    if (GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity,
        ECC_Pawn, FCollisionShape::MakeSphere(62.f), Params))
    {
        if (AElemiEnemyBase* Enemy = Cast<AElemiEnemyBase>(Hit.GetActor()))
        {
            const float Damage = BalanceComponent->ActiveForm == EElemiForm::Fire
                ? FireAttackDamage : StandardAttackDamage;
            Enemy->ApplyDamage(Damage);
        }
    }
}

void AElemiCharacter::ReceiveDamage(float Damage)
{
    Health = FMath::Clamp(Health - FMath::Max(0.f, Damage), 0.f, MaxHealth);
    if (Health <= 0.f) DisableInput(nullptr); // Death/respawn flow is a later vertical-slice task.
}

void AElemiCharacter::SwitchForm(EElemiForm NewForm)
{
    if (BalanceComponent) BalanceComponent->SetForm(NewForm);
    if (ArtMesh)
    {
        UStaticMesh* TargetMesh = (NewForm == EElemiForm::Fire) ? FireFormMesh : StandardFormMesh;
        if (TargetMesh) ArtMesh->SetStaticMesh(TargetMesh);
    }
}

void AElemiCharacter::HandleBalanceOverload()
{
    ReceiveDamage(MaxHealth);
}
