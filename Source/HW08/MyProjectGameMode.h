#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyProjectGameMode.generated.h"

class UMyHUDWidget;

USTRUCT(BlueprintType)
struct FWaveData
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    int32 WaveIndex;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    float WaveDuration;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    int32 MaxItemSpawnCount;
};

UCLASS()
class HW08_API AMyProjectGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AMyProjectGameMode();
    virtual void Tick(float DeltaTime) override;

    // --- UI 클래스 설정 ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<class UUserWidget> GameOverWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<class UUserWidget> WaveSuccessWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<class UUserWidget> FinalVictoryWidgetClass;

    UPROPERTY(BlueprintReadWrite, Category = "UI")
    UMyHUDWidget* MainHUD;

    // --- 게임 데이터 ---
    UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
    int32 PlayerScore;
    UPROPERTY(BlueprintReadWrite, Category = "Player Stats")
    int32 PlayerHP;
    UPROPERTY(BlueprintReadWrite, Category = "Wave")
    int32 CurrentWaveCollectedCount;
    UPROPERTY(BlueprintReadWrite, Category = "Wave")
    int32 CurrentWaveTargetCount;

    // --- 기능 함수 ---
    UFUNCTION(BlueprintCallable, Category = "Player Stats")
    void AddScore(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Player Stats")
    void DecreaseHP(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Wave")
    void OnItemCollected();

    UFUNCTION(BlueprintCallable, Category = "Wave")
    void MoveToNextWave();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave Settings")
    TArray<FWaveData> WaveDefinitions;

    int32 CurrentWaveIndex;
    FTimerHandle WaveTimerHandle;

    void StartWave();
    void OnWaveFail();
    void OnWaveSuccess();
    void ShowUI(TSubclassOf<class UUserWidget> WidgetClass);
};