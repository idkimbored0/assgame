#include "SurveillanceCameraActor.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ASurveillanceCameraActor::ASurveillanceCameraActor()
{
    PrimaryActorTick.bCanEverTick = true;

    BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
    RootComponent = BaseMesh;

    TrackingLensMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrackingLensMesh"));
    TrackingLensMesh->SetupAttachment(BaseMesh);
}

void ASurveillanceCameraActor::BeginPlay()
{
    Super::BeginPlay();
    if (IsValid(TrackingLensMesh))
    {
        BaseLensRotation = TrackingLensMesh->GetRelativeRotation();
    }
    ElapsedTime = FMath::FRandRange(0.0f, TWO_PI);
}

bool ASurveillanceCameraActor::IsTargetInCameraCone(const FVector& TargetLocation) const
{
    if (!IsValid(TrackingLensMesh))
    {
        return false;
    }

    const FVector LensLocation = TrackingLensMesh->GetComponentLocation();
    const FVector ToTarget = TargetLocation - LensLocation;

    if (ToTarget.SizeSquared() > DetectionRadius * DetectionRadius)
    {
        return false;
    }

    const FVector LensForward = TrackingLensMesh->GetForwardVector().GetSafeNormal();
    const FVector ToTargetUnit = ToTarget.GetSafeNormal();
    const float Dot = FVector::DotProduct(LensForward, ToTargetUnit);

    const float HalfConeRad = FMath::DegreesToRadians(FieldOfViewDegrees * 0.5f);
    if (Dot < FMath::Cos(HalfConeRad))
    {
        return false;
    }

    if (UWorld* World = GetWorld())
    {
        FHitResult Hit;
        FCollisionQueryParams Params(FName(TEXT("CameraSightTrace")), true, this);
        if (World->LineTraceSingleByChannel(Hit, LensLocation, TargetLocation, ECC_Visibility, Params))
        {
            if (Hit.GetActor() != UGameplayStatics::GetPlayerPawn(World, 0))
            {
                return false;
            }
        }
    }

    return true;
}

FRotator ASurveillanceCameraActor::ComputeTrigLookAtRotation(const FVector& TargetLocation) const
{
    if (!IsValid(TrackingLensMesh))
    {
        return BaseLensRotation;
    }

    const FVector LocalTarget = GetActorTransform().InverseTransformPosition(TargetLocation);
    const FVector LocalLens = TrackingLensMesh->GetRelativeLocation();
    const FVector Delta = LocalTarget - LocalLens;

    const float YawRadians = FMath::Atan2(Delta.Y, Delta.X);
    const float HorizontalDistance = FMath::Sqrt((Delta.X * Delta.X) + (Delta.Y * Delta.Y));
    const float PitchRadians = FMath::Atan2(Delta.Z, FMath::Max(HorizontalDistance, KINDA_SMALL_NUMBER));

    const float YawDegrees = FMath::RadiansToDegrees(YawRadians);
    const float PitchDegrees = FMath::Clamp(FMath::RadiansToDegrees(PitchRadians), -75.0f, 75.0f);

    return FRotator(PitchDegrees, YawDegrees, 0.0f);
}

float ASurveillanceCameraActor::GetDetectionConfidence(const FVector& TargetLocation) const
{
    if (!IsTargetInCameraCone(TargetLocation) || !IsValid(TrackingLensMesh))
    {
        return 0.0f;
    }

    const FVector LensLocation = TrackingLensMesh->GetComponentLocation();
    const FVector ToTarget = TargetLocation - LensLocation;
    const float Distance = ToTarget.Size();

    const float DistanceFactor = 1.0f - FMath::Clamp(Distance / FMath::Max(DetectionRadius, 1.0f), 0.0f, 1.0f);
    const float Dot = FVector::DotProduct(TrackingLensMesh->GetForwardVector().GetSafeNormal(), ToTarget.GetSafeNormal());
    const float CenterAlignment = FMath::Clamp(Dot, 0.0f, 1.0f);

    return (DistanceFactor * DistanceFactor) * CenterAlignment;
}

void ASurveillanceCameraActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!IsValid(TrackingLensMesh))
    {
        return;
    }

    ElapsedTime += DeltaTime;
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

    FRotator DesiredRotation = BaseLensRotation;

    if (IsValid(PlayerPawn) && IsTargetInCameraCone(PlayerPawn->GetActorLocation()))
    {
        bIsPlayerDetected = true;
        DesiredRotation = ComputeTrigLookAtRotation(PlayerPawn->GetActorLocation());
    }
    else
    {
        bIsPlayerDetected = false;
        const float SweepOffset = PatrolSweepAngle * FMath::Sin(ElapsedTime * PatrolSweepFrequency);
        DesiredRotation = BaseLensRotation + FRotator(0.0f, SweepOffset, 0.0f);
    }

    const FRotator SmoothRotation = FMath::RInterpTo(TrackingLensMesh->GetRelativeRotation(), DesiredRotation, DeltaTime, TrackingTurnSpeed);
    TrackingLensMesh->SetRelativeRotation(SmoothRotation);
}
