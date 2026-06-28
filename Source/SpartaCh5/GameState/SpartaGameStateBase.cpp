#include "SpartaGameStateBase.h"

#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "SpartaCh5/GameInstance/SpartaGameInstance.h"
#include "SpartaCh5/Item/Coin/CoinItem.h"
#include "SpartaCh5/Player/SpartaCharacter.h"
#include "SpartaCh5/Player/SpartaPlayerController.h"
#include "SpartaCh5/Spawn/SpawnVolume.h"

ASpartaGameStateBase::ASpartaGameStateBase()
{
	Score = 0;
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	LevelDuration = 30.0f;
	CurrentLevelIndex = 0;
	MaxLevels = 3;
	CurrentWaveIndex = 0;

	LevelMapNames.Add(TEXT("Level1"));
	LevelMapNames.Add(TEXT("Level2"));
	LevelMapNames.Add(TEXT("Level3"));

	WaveConfigs.Add(FWaveConfig(30.0f, 20, 100));
	WaveConfigs.Add(FWaveConfig(25.0f, 30, 200));
	WaveConfigs.Add(FWaveConfig(20.0f, 40, 300));
}

void ASpartaGameStateBase::BeginPlay()
{
	Super::BeginPlay();

	UpdateHUD();
	StartLevel();

	GetWorldTimerManager().SetTimer(
		HUDUpdateTimerHandle,
		this,
		&ASpartaGameStateBase::UpdateHUD,
		0.1f,
		true
	);
}

int32 ASpartaGameStateBase::GetScore() const
{
	return Score;
}

void ASpartaGameStateBase::AddScore(int32 Amount)
{
	Score += Amount;

	if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GetGameInstance()))
	{
		SpartaGameInstance->AddToScore(Amount);
		UE_LOG(LogTemp, Warning, TEXT("Score: %d, TotalScore: %d"), Score, SpartaGameInstance->TotalScore);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Score: %d, GameInstance is invalid"), Score);
	}

	UpdateHUD();

	if (WaveConfigs.IsValidIndex(CurrentWaveIndex))
	{
		const FWaveConfig& WaveConfig = WaveConfigs[CurrentWaveIndex];
		if (Score >= WaveConfig.TargetScore)
		{
			UE_LOG(LogTemp, Warning, TEXT("Wave %d target score reached. Score: %d / Target: %d"),
				CurrentWaveIndex + 1,
				Score,
				WaveConfig.TargetScore);

			EndWave();
		}
	}
}

void ASpartaGameStateBase::StartLevel()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
		{
			SpartaPlayerController->ShowGameHUD();
		}
	}

	if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GetGameInstance()))
	{
		CurrentLevelIndex = SpartaGameInstance->CurrentLevelIndex;
	}

	CurrentWaveIndex = 0;
	StartWave();
}

void ASpartaGameStateBase::StartWave()
{
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);

	if (!WaveConfigs.IsValidIndex(CurrentWaveIndex))
	{
		EndLevel();
		return;
	}

	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;

	const FWaveConfig& WaveConfig = WaveConfigs[CurrentWaveIndex];
	LevelDuration = WaveConfig.WaveDuration;

	const FString WaveMessage = FString::Printf(
		TEXT("Level %d - Wave %d 시작!"),
		CurrentLevelIndex + 1,
		CurrentWaveIndex + 1
	);

	UE_LOG(LogTemp, Warning, TEXT("%s Time: %.1f, ItemToSpawn: %d, TargetScore: %d"),
		*WaveMessage,
		WaveConfig.WaveDuration,
		WaveConfig.ItemToSpawn,
		WaveConfig.TargetScore);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, WaveMessage);
	}

	TArray<AActor*> FoundVolumes;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);

	if (FoundVolumes.Num() > 0)
	{
		if (ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]))
		{
			for (int32 i = 0; i < WaveConfig.ItemToSpawn; i++)
			{
				AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
				if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
				{
					SpawnedCoinCount++;
				}
			}
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("No SpawnVolume found for Level %d - Wave %d"),
			CurrentLevelIndex + 1,
			CurrentWaveIndex + 1);
	}

	GetWorldTimerManager().SetTimer(
		LevelTimerHandle,
		this,
		&ASpartaGameStateBase::OnLevelTimeUp,
		WaveConfig.WaveDuration,
		false
	);

	UpdateHUD();
}

void ASpartaGameStateBase::OnLevelTimeUp()
{
	UE_LOG(LogTemp, Warning, TEXT("Wave %d time over. Score: %d / Target: %d"),
		CurrentWaveIndex + 1,
		Score,
		WaveConfigs.IsValidIndex(CurrentWaveIndex) ? WaveConfigs[CurrentWaveIndex].TargetScore : 0);

	OnGameOver();
}

void ASpartaGameStateBase::OnCoinCollected()
{
	CollectedCoinCount++;

	UE_LOG(LogTemp, Warning, TEXT("Coin Collected: %d / %d"),
		CollectedCoinCount,
		SpawnedCoinCount);

	UpdateHUD();
}

void ASpartaGameStateBase::EndWave()
{
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);

	UE_LOG(LogTemp, Warning, TEXT("Level %d - Wave %d End"),
		CurrentLevelIndex + 1,
		CurrentWaveIndex + 1);

	CurrentWaveIndex++;

	if (WaveConfigs.IsValidIndex(CurrentWaveIndex))
	{
		StartWave();
		return;
	}

	EndLevel();
}

void ASpartaGameStateBase::EndLevel()
{
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);

	CurrentLevelIndex++;

	if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GetGameInstance()))
	{
		SpartaGameInstance->CurrentLevelIndex = CurrentLevelIndex;
	}

	if (CurrentLevelIndex >= MaxLevels)
	{
		OnGameOver();
		return;
	}

	if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
	{
		UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
	}
	else
	{
		OnGameOver();
	}
}

void ASpartaGameStateBase::OnGameOver()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
		{
			SpartaPlayerController->SetPause(true);
			SpartaPlayerController->ShowMainMenu(true);
		}
	}
}

void ASpartaGameStateBase::UpdateHUD()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController);
		if (!SpartaPlayerController) return;

		if (UUserWidget* HUDWidget = SpartaPlayerController->GetHUDWidget())
		{
			if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Text_Time"))))
			{
				const float RemainingTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
				TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time: %.1f"), RemainingTime)));
			}

			if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Text_Score"))))
			{
				if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GetGameInstance()))
				{
					ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), SpartaGameInstance->TotalScore)));
				}
			}
			if (UTextBlock* HPText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Text_HP"))))
			{
				if (ASpartaCharacter* SpartaCharacter = Cast<ASpartaCharacter>(PlayerController->GetPawn()))
				{
					HPText->SetText(FText::FromString(FString::Printf(
						TEXT("HP: %d/%d"),
						SpartaCharacter->GetHealth(),
						SpartaCharacter->GetMaxHealth()
					)));
				}
			}

			if (UTextBlock* LevelIndexText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Text_Level"))))
			{
				LevelIndexText->SetText(FText::FromString(FString::Printf(TEXT("Level %d"), CurrentLevelIndex + 1)));
			}
			if (UTextBlock* WaveIndexText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Text_Wave"))))
			{
				WaveIndexText->SetText(FText::FromString(FString::Printf(TEXT("Wave %d"), CurrentWaveIndex + 1)));
			}
		}
	}
}
