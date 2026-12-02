#include "HorrorGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "HorrorGameInstance.h"
#include "Engine/World.h"



AHorrorGameMode::AHorrorGameMode()
{
    RequiredObjectives = 3;                                   
    CurrentObjectivesCollected = 0;
}

void AHorrorGameMode::ObjectiveCollected()
{
    CurrentObjectivesCollected++;
    UE_LOG(LogTemp, Log, TEXT("Objective Tracker Update: %d / %d"), CurrentObjectivesCollected, RequiredObjectives);
}

void AHorrorGameMode::PlayerDied()
{
    UE_LOG(LogTemp, Error, TEXT("PLAYER ELIMINATED - RELOADING ACTIVE HORROR GRID"));
    
    FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());
    UGameplayStatics::OpenLevel(GetWorld(), FName(*CurrentLevelName));
}

void AHorrorGameMode::EscapeComplete()
{
    if (CurrentObjectivesCollected >= RequiredObjectives)
    {
        UE_LOG(LogTemp, Warning, TEXT("VICTORY CONDITIONS REALIZED - ESCAPED PMG BURGAS CAMPUS!"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("THE SCHOOL GATE IS LOCKED. YOU MUST FIND ALL MISSION ITEMS FIRST."));
    }
}

void AHorrorGameMode::BeginPlay()
{
    Super::BeginPlay();

    UHorrorGameInstance* GameInst = Cast<UHorrorGameInstance>(GetWorld()->GetGameInstance());
    if (GameInst)
    {
        if (GameInst->SelectedDifficulty == EGameDifficulty::Easy)
        {
            RequiredObjectives = 1;  
        }
        else if (GameInst->SelectedDifficulty == EGameDifficulty::Masochistic)
        {
            RequiredObjectives = 5;  
        }
    }
}

