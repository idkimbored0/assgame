#include "HorrorEnemyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"          
#include "Kismet/GameplayStatics.h"                             
#include "HorrorGameInstance.h"
#include "FlashlightComponent.h"
#include "Engine/World.h"


AHorrorEnemyCharacter::AHorrorEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = true;                      

    InvestigationSpeed = 200.0f;
    HuntingSprintSpeed = 650.0f;
    
    LightDetectionRadius = 2000.0f;
    VisualSightDistance = 1000.0f;

    bIsHuntingPlayer = false;
    bInvestigatingLight = false;

    GetCharacterMovement()->MaxWalkSpeed = InvestigationSpeed;
}

void AHorrorEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();

    UHorrorGameInstance* GameInst = Cast<UHorrorGameInstance>(GetWorld()->GetGameInstance());
    if (GameInst)
    {
        if (GameInst->SelectedDifficulty == EGameDifficulty::Easy)
        {
            LightDetectionRadius = 800.0f;   
            HuntingSprintSpeed = 400.0f;
            FieldOfViewDegrees = 75.0f;
        }
        else if (GameInst->SelectedDifficulty == EGameDifficulty::Masochistic)
        {
            LightDetectionRadius = 5000.0f;  
            HuntingSprintSpeed = 1100.0f;    
            VisualSightDistance = 2500.0f;
            FieldOfViewDegrees = 140.0f;
        }
    }
}

void AHorrorEnemyCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    ProcessSensoryOverhaul(DeltaTime);
}

bool AHorrorEnemyCharacter::IsTargetInsideVisionCone(const FVector& TargetLocation) const
{
    const FVector ToTarget = TargetLocation - GetActorLocation();
    const float DistanceSquared = ToTarget.SizeSquared();

    if (DistanceSquared <= PeripheralRadius * PeripheralRadius)
    {
        return true;
    }

    if (DistanceSquared > VisualSightDistance * VisualSightDistance)
    {
        return false;
    }

    const FVector ForwardUnit = GetActorForwardVector().GetSafeNormal();
    const FVector DirectionToTargetUnit = ToTarget.GetSafeNormal();
    const float DotProduct = FVector::DotProduct(ForwardUnit, DirectionToTargetUnit);

    const float HalfConeRadians = FMath::DegreesToRadians(FieldOfViewDegrees * 0.5f);
    const float MinCosineThreshold = FMath::Cos(HalfConeRadians);

    return DotProduct >= MinCosineThreshold;
}

void AHorrorEnemyCharacter::ProcessSensoryOverhaul(float DeltaTime)
{
    APawn* PlayerChar = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    if (!PlayerChar) return;

    const FVector EnemyLocation = GetActorLocation();
    const FVector PlayerLocation = PlayerChar->GetActorLocation();
    const float DistanceToPlayer = FVector::Dist(EnemyLocation, PlayerLocation);

    if (IsTargetInsideVisionCone(PlayerLocation))
    {
        FHitResult SightHit;
        FCollisionQueryParams TraceParams(FName(TEXT("AIVisionTrace")), true, this);
        
        bool bBlocked = GetWorld()->LineTraceSingleByChannel(SightHit, EnemyLocation + FVector(0,0,60), PlayerLocation, ECC_Visibility, TraceParams);
        
        if (bBlocked && SightHit.GetActor() == PlayerChar)
        {
            if (!bIsHuntingPlayer)
            {
                bIsHuntingPlayer = true;
                bInvestigatingLight = false;
                HuntElapsedTime = 0.0f;
                UE_LOG(LogTemp, Error, TEXT("AI VISUAL CONFIRMATION: SPRINTING AT PLAYER!"));
            }

            HuntElapsedTime += DeltaTime;
            const float NormalizedDistance = FMath::Clamp(DistanceToPlayer / FMath::Max(VisualSightDistance, 1.0f), 0.0f, 1.0f);
            const float DistanceBoost = (1.0f - NormalizedDistance * NormalizedDistance) * 120.0f;
            const float StrideWave = StalkPulseAmplitude * FMath::Sin(HuntElapsedTime * 6.0f);

            GetCharacterMovement()->MaxWalkSpeed = HuntingSprintSpeed + DistanceBoost + StrideWave;
            return; 
        }
    }


    UFlashlightComponent* PlayerFlashlight = PlayerChar->FindComponentByClass<UFlashlightComponent>();
    const bool bIsPlayerLightOn = PlayerFlashlight && PlayerFlashlight->IsFlashlightOn();
if (bIsPlayerLightOn && DistanceToPlayer <= LightDetectionRadius)
    {
        const FVector PlayerLookDir = PlayerChar->GetActorForwardVector().GetSafeNormal();
        const FVector PlayerToEnemyDir = (EnemyLocation - PlayerLocation).GetSafeNormal();
        const float BeamAlignment = FVector::DotProduct(PlayerLookDir, PlayerToEnemyDir);

        const float EffectiveDetectionRange = (BeamAlignment >= 0.819f) ? LightDetectionRadius : (LightDetectionRadius * 0.45f);

        if (DistanceToPlayer <= EffectiveDetectionRange)
        {
            LastKnownLightLocation = PlayerLocation;
            
            if (!bInvestigatingLight && !bIsHuntingPlayer)
            {
                bInvestigatingLight = true;
                GetCharacterMovement()->MaxWalkSpeed = InvestigationSpeed;
                UE_LOG(LogTemp, Warning, TEXT("AI SPOTTED LIGHT FLASH! INVESTIGATING COORD VECTOR..."));
            }
        }
    }
else if (!bIsPlayerLightOn && bInvestigatingLight)
    {
        bInvestigatingLight = false;
        UE_LOG(LogTemp, Log, TEXT("Light cut! AI tracking lost in pitch blackness."));
    }
}
