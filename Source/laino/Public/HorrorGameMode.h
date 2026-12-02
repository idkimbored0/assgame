#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HorrorGameMode.generated.h"

UCLASS()
class LAINO_API AHorrorGameMode : public AGameModeBase
{
    GENERATED_BODY()

    protected:
	virtual void BeginPlay() override;


public:
    AHorrorGameMode();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Rules")
    int32 RequiredObjectives;                                   

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Rules")
    int32 CurrentObjectivesCollected;                          

    UFUNCTION(BlueprintCallable, Category = "Horror Rules")
    void ObjectiveCollected();                                  

    UFUNCTION(BlueprintCallable, Category = "Horror Rules")
    void PlayerDied();                                          

    UFUNCTION(BlueprintCallable, Category = "Horror Rules")
    void EscapeComplete();                                      
};
