// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpartaCh5/Item/BaseItem.h"
#include "CoinItem.generated.h"

UCLASS()
class SPARTACH5_API ACoinItem : public ABaseItem
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACoinItem();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 PointValue;
	
	virtual void ActivateItem(AActor* Activator) override;

};
