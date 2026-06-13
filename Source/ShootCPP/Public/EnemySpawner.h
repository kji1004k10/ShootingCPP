#pragma once

#include "CoreMinimal.h"
#include "Enemy.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "CPlayer.h"
#include "UE5Coro.h"
#include "EnemySpawner.generated.h"

UCLASS()
class SHOOTCPP_API AEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	AEnemySpawner();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// 적 스폰 간격 (초)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy")
	float enemyGenInterval = 2.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy")
	TSubclassOf<AEnemy> enemyFactory;

private:
	UPROPERTY()
	ACPlayer* player;

	UE5Coro::TCoroutine<> SpawnLoop();
};
