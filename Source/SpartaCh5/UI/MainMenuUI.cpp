#include "MainMenuUI.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "SpartaCh5/GameInstance/SpartaGameInstance.h"

void UMainMenuUI::SetupMenu(bool bInRestartMenu)
{
	bIsRestartMenu = bInRestartMenu;
	UpdateButtonVisibility();
	UpdateTotalScoreText();
}

void UMainMenuUI::NativeConstruct()
{
	Super::NativeConstruct();

	BindButtons();
	UpdateButtonVisibility();
	UpdateTotalScoreText();
}

void UMainMenuUI::NativeDestruct()
{
	UnbindButtons();

	Super::NativeDestruct();
}

void UMainMenuUI::OnStartClicked()
{
	if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		SpartaGameInstance->CurrentLevelIndex = 0;
		SpartaGameInstance->TotalScore = 0;
	}

	if (APlayerController* PlayerController = GetOwningPlayer())
	{
		PlayerController->SetPause(false);
	}

	UGameplayStatics::OpenLevel(this, FName(TEXT("Level1")));
}

void UMainMenuUI::OnRestartClicked()
{
	OnStartClicked();
}

void UMainMenuUI::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(
		this,
		GetOwningPlayer(),
		EQuitPreference::Quit,
		true
	);
}

void UMainMenuUI::OnMenuClicked()
{
	if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		SpartaGameInstance->CurrentLevelIndex = 0;
	}

	if (APlayerController* PlayerController = GetOwningPlayer())
	{
		PlayerController->SetPause(false);
	}

	UGameplayStatics::OpenLevel(this, FName(TEXT("MenuLevel")));
}

void UMainMenuUI::BindButtons()
{
	if (Button_Start)
	{
		Button_Start->OnClicked.AddUniqueDynamic(this, &UMainMenuUI::OnStartClicked);
	}

	if (Button_Restart)
	{
		Button_Restart->OnClicked.AddUniqueDynamic(this, &UMainMenuUI::OnRestartClicked);
	}

	if (Button_Quit)
	{
		Button_Quit->OnClicked.AddUniqueDynamic(this, &UMainMenuUI::OnQuitClicked);
	}

	if (Button_Menu)
	{
		Button_Menu->OnClicked.AddUniqueDynamic(this, &UMainMenuUI::OnMenuClicked);
	}
}

void UMainMenuUI::UnbindButtons()
{
	if (Button_Start)
	{
		Button_Start->OnClicked.RemoveDynamic(this, &UMainMenuUI::OnStartClicked);
	}

	if (Button_Restart)
	{
		Button_Restart->OnClicked.RemoveDynamic(this, &UMainMenuUI::OnRestartClicked);
	}

	if (Button_Quit)
	{
		Button_Quit->OnClicked.RemoveDynamic(this, &UMainMenuUI::OnQuitClicked);
	}

	if (Button_Menu)
	{
		Button_Menu->OnClicked.RemoveDynamic(this, &UMainMenuUI::OnMenuClicked);
	}
}

void UMainMenuUI::UpdateButtonVisibility()
{
	if (Button_Start)
	{
		Button_Start->SetVisibility(bIsRestartMenu ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	}

	if (Button_Quit)
	{
		Button_Quit->SetVisibility(bIsRestartMenu ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	}

	if (Button_Restart)
	{
		Button_Restart->SetVisibility(bIsRestartMenu ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	if (Button_Menu)
	{
		Button_Menu->SetVisibility(bIsRestartMenu ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UMainMenuUI::UpdateTotalScoreText()
{
	if (!Text_TotalScore) return;

	Text_TotalScore->SetVisibility(bIsRestartMenu ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

	if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		Text_TotalScore->SetText(FText::FromString(FString::Printf(
			TEXT("Total Score: %d"),
			SpartaGameInstance->TotalScore
		)));
	}
}
