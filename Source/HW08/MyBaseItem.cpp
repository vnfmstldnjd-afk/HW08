#include "MyBaseItem.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "MyProjectGameMode.h"
#include "Kismet/GameplayStatics.h"

AMyBaseItem::AMyBaseItem()
{
    PrimaryActorTick.bCanEverTick = false;

    CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
    RootComponent = CollisionComp;
    CollisionComp->InitSphereRadius(50.0f);
    CollisionComp->SetCollisionProfileName(TEXT("Trigger"));

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AMyBaseItem::OnOverlapBegin);

    ItemType = EItemType::ScoreItem;
    ItemValue = 10;
}

void AMyBaseItem::SetItemActive(bool bActive)
{
    SetActorHiddenInGame(!bActive);
    SetActorEnableCollision(bActive);
}

void AMyBaseItem::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        if (AMyProjectGameMode* GM = Cast<AMyProjectGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
        {
            if (ItemType == EItemType::ScoreItem)
            {
                GM->AddScore(ItemValue);
                GM->OnItemCollected();
                SetItemActive(false);
            }
            else if (ItemType == EItemType::Obstacle)
            {
                GM->DecreaseHP(ItemValue);
                SetItemActive(false);
            }
        }
    }
}