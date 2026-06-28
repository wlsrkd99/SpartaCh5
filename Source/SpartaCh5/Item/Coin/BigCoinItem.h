// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoinItem.h"
#include "BigCoinItem.generated.h"

UCLASS()
class SPARTACH5_API ABigCoinItem : public ACoinItem
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABigCoinItem();

	virtual void ActivateItem(AActor* Activator) override;
};
