// Fill out your copyright notice in the Description page of Project Settings.


#include "SpartaGameMode.h"

#include "SpartaCh5/GameState/SpartaGameStateBase.h"
#include "SpartaCh5/Player/SpartaCharacter.h"
#include "SpartaCh5/Player/SpartaPlayerController.h"

ASpartaGameMode::ASpartaGameMode()
{
	PlayerControllerClass = ASpartaPlayerController::StaticClass();
	DefaultPawnClass = ASpartaCharacter::StaticClass();
	// 우리가 만든 GameState로 설정
	GameStateClass = ASpartaGameStateBase::StaticClass();

}
