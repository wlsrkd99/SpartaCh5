#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenuUI.generated.h"

class UButton;
class UTextBlock;

UCLASS()
class SPARTACH5_API UMainMenuUI : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void SetupMenu(bool bInRestartMenu);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void OnStartClicked();

	UFUNCTION()
	void OnRestartClicked();

	UFUNCTION()
	void OnQuitClicked();

	UFUNCTION()
	void OnMenuClicked();

	void BindButtons();
	void UnbindButtons();
	void UpdateButtonVisibility();
	void UpdateTotalScoreText();

private:
	UPROPERTY(meta = (BindWidgetOptional, AllowPrivateAccess = true))
	TObjectPtr<UButton> Button_Start;

	UPROPERTY(meta = (BindWidgetOptional, AllowPrivateAccess = true))
	TObjectPtr<UButton> Button_Restart;

	UPROPERTY(meta = (BindWidgetOptional, AllowPrivateAccess = true))
	TObjectPtr<UButton> Button_Quit;

	UPROPERTY(meta = (BindWidgetOptional, AllowPrivateAccess = true))
	TObjectPtr<UButton> Button_Menu;

	UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidgetOptional, AllowPrivateAccess = true))
	TObjectPtr<UTextBlock> Text_TotalScore;

	bool bIsRestartMenu = false;
};
