#include "MyMainMenuWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h" 

void UMyMainMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (StartButton)
    {
        StartButton->OnClicked.AddDynamic(this, &UMyMainMenuWidget::OnStartClick);
    }

    if (QuitButton)
    {
        QuitButton->OnClicked.AddDynamic(this, &UMyMainMenuWidget::OnQuitClick);
    }
}

void UMyMainMenuWidget::OnStartClick()
{

    UGameplayStatics::OpenLevel(this, FName("ThirdPersonMap"));
}

void UMyMainMenuWidget::OnQuitClick()
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (PC)
    {
        UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, true);
    }
}