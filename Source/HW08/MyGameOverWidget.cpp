#include "MyGameOverWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UMyGameOverWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (RestartButton)
    {
        RestartButton->OnClicked.AddDynamic(this, &UMyGameOverWidget::OnRestartClick);
    }
    if (MainMenuButton)
    {
        MainMenuButton->OnClicked.AddDynamic(this, &UMyGameOverWidget::OnMainMenuClick);
    }
}

void UMyGameOverWidget::OnRestartClick()
{
    UGameplayStatics::OpenLevel(this, FName("ThirdPersonMap"));
}

void UMyGameOverWidget::OnMainMenuClick()
{
    UGameplayStatics::OpenLevel(this, FName("MainMenuLevel"));
}