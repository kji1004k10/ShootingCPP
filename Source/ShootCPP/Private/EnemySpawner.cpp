#include "EnemySpawner.h"
#include "UE5Coro.h"
using namespace UE5Coro;
using namespace UE5Coro::Latent;

AEnemySpawner::AEnemySpawner()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AEnemySpawner::BeginPlay()
{
	Super::BeginPlay();
	player = Cast<ACPlayer>(UGameplayStatics::GetActorOfClass(GetWorld(), ACPlayer::StaticClass()));
	SpawnLoop();
}

void AEnemySpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

TCoroutine<> AEnemySpawner::SpawnLoop()
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	while (true)
	{
		co_await Seconds(enemyGenInterval);

		if (!IsValid(this) || !IsValid(player) || !enemyFactory) co_return;

		FVector SpawnPos = FVector(0.f, FMath::FRandRange(-540.f, 540.f), 960.f);
		GetWorld()->SpawnActor<AEnemy>(enemyFactory, SpawnPos, FRotator::ZeroRotator, SpawnParams);
	}
}
