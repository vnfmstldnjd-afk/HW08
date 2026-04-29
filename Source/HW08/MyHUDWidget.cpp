#include "MyHUDWidget.h"
#include "Components/TextBlock.h"

void UMyHUDWidget::UpdateHUD(int32 CurrentWave, float TimeLeft, int32 Score, int32 HP)
{
    if (WaveText)
    {
        FString WaveString = FString::Printf(TEXT("Wave: %d"), CurrentWave);
        WaveText->SetText(FText::FromString(WaveString));
    }

    if (TimeText)
    {
        FString TimeString = FString::Printf(TEXT("Time: %.1f"), TimeLeft);
        TimeText->SetText(FText::FromString(TimeString));
    }

    if (ScoreText)
    {
        FString ScoreString = FString::Printf(TEXT("Score: %d"), Score);
        ScoreText->SetText(FText::FromString(ScoreString));
    }

    if (HPText)
    {
        FString HPString = FString::Printf(TEXT("HP: %d"), HP);
        HPText->SetText(FText::FromString(HPString));
    }
}