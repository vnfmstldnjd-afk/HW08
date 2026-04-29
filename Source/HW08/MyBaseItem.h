#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyBaseItem.generated.h"

UENUM(BlueprintType)
enum class EItemType : uint8
{
    ScoreItem  UMETA(DisplayName = "Score Item"),
    Obstacle   UMETA(DisplayName = "Obstacle")
};

UCLASS()
class HW08_API AMyBaseItem : public AActor
{
    GENERATED_BODY()

public:
    AMyBaseItem();

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
    class USphereComponent* CollisionComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
    class UStaticMeshComponent* MeshComp;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
    EItemType ItemType;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info")
    int32 ItemValue;

    void SetItemActive(bool bActive);

    UFUNCTION()
    void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};