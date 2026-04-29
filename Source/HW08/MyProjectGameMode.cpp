#include "MyProjectGameMode.h"
#include "MyBaseItem.h"
#include "MyHUDWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "TimerManager.h"
#include "GameFramework/Pawn.h"
#include "Engine/Engine.h"

AMyProjectGameMode::AMyProjectGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    PlayerScore = 0;
    PlayerHP = 100;
    CurrentWaveIndex = 0;
}

void AMyProjectGameMode::BeginPlay()
{
    Super::BeginPlay();
    StartWave();
}

void AMyProjectGameMode::StartWave()
{
    // 1. 게임 상태 초기화 및 입력 모드 설정
    UGameplayStatics::SetGamePaused(GetWorld(), false);
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (PC) {
        PC->bShowMouseCursor = false;
        FInputModeGameOnly InputMode;
        PC->SetInputMode(InputMode);
    }

    // 2. 플레이어 위치 초기화 (지정 좌표: 900.0, 1110.0, 92.012604)
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    if (PlayerPawn)
    {
        FVector StartLocation(900.0f, 1110.0f, 92.012604f);
        FRotator StartRotation(0.0f, 0.0f, 0.0f);
        PlayerPawn->SetActorLocationAndRotation(StartLocation, StartRotation);
    }

    // 3. 맵 내 모든 아이템 활성화 (리스폰)
    TArray<AActor*> FoundItems;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AMyBaseItem::StaticClass(), FoundItems);
    for (AActor* Actor : FoundItems) {
        if (AMyBaseItem* Item = Cast<AMyBaseItem>(Actor))
        {
            Item->SetItemActive(true);
        }
    }

    // 4. 웨이브 데이터 설정 및 타이머 시작
    if (WaveDefinitions.IsValidIndex(CurrentWaveIndex))
    {
        CurrentWaveTargetCount = WaveDefinitions[CurrentWaveIndex].MaxItemSpawnCount;
        CurrentWaveCollectedCount = 0;

        GetWorldTimerManager().SetTimer(WaveTimerHandle, this, &AMyProjectGameMode::OnWaveFail, WaveDefinitions[CurrentWaveIndex].WaveDuration, false);

        if (GEngine)
        {
            FString WaveMsg = FString::Printf(TEXT("WAVE %d 시작! (목표: %d개)"), WaveDefinitions[CurrentWaveIndex].WaveIndex, CurrentWaveTargetCount);
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, WaveMsg);
        }
    }
}

void AMyProjectGameMode::AddScore(int32 Amount)
{
    PlayerScore += Amount;

    // 화면에 실시간 점수 증가 알림 출력
    if (GEngine)
    {
        FString ScoreMsg = FString::Printf(TEXT("점수 증가! +%d (총점: %d)"), Amount, PlayerScore);
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan, ScoreMsg);
    }
}

void AMyProjectGameMode::OnItemCollected()
{
    CurrentWaveCollectedCount++;
    if (CurrentWaveCollectedCount >= CurrentWaveTargetCount)
    {
        GetWorldTimerManager().ClearTimer(WaveTimerHandle);
        OnWaveSuccess();
    }
}

void AMyProjectGameMode::OnWaveFail()
{
    ShowUI(GameOverWidgetClass);
}

void AMyProjectGameMode::OnWaveSuccess()
{
    if (CurrentWaveIndex >= 2) {
        ShowUI(FinalVictoryWidgetClass);
    }
    else {
        ShowUI(WaveSuccessWidgetClass);
    }
}

void AMyProjectGameMode::MoveToNextWave()
{
    CurrentWaveIndex++;
    StartWave();
}

void AMyProjectGameMode::ShowUI(TSubclassOf<class UUserWidget> WidgetClass)
{
    if (!WidgetClass) return;

    UGameplayStatics::SetGamePaused(GetWorld(), true);
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (PC) {
        PC->bShowMouseCursor = true;
        FInputModeUIOnly InputMode;
        PC->SetInputMode(InputMode);
    }

    if (UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), WidgetClass))
    {
        Widget->AddToViewport();
    }
}

void AMyProjectGameMode::DecreaseHP(int32 Amount)
{
    PlayerHP -= Amount;
    if (PlayerHP <= 0) {
        PlayerHP = 0;
        OnWaveFail();
    }
}

void AMyProjectGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (MainHUD != nullptr && WaveDefinitions.IsValidIndex(CurrentWaveIndex))
    {
        float TimeLeft = GetWorldTimerManager().GetTimerRemaining(WaveTimerHandle);
        if (TimeLeft < 0.f) TimeLeft = 0.f;
        MainHUD->UpdateHUD(WaveDefinitions[CurrentWaveIndex].WaveIndex, TimeLeft, PlayerScore, PlayerHP);
    }
}