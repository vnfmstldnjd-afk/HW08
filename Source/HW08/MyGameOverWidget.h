#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MyGameOverWidget.generated.h"

UCLASS()
class HW08_API UMyGameOverWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;

public:
    UPROPERTY(meta = (BindWidget))
    class UButton* RestartButton;

    UPROPERTY(meta = (BindWidget))
    class UButton* MainMenuButton;

    UFUNCTION()
    void OnRestartClick();

    UFUNCTION()
    void OnMainMenuClick();
};