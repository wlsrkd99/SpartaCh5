// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemInterface.h"
#include "GameFramework/Actor.h"
#include "BaseItem.generated.h"

class USphereComponent;
class UNiagaraSystem;
class USoundBase;

UCLASS()
class SPARTACH5_API ABaseItem : public AActor, public IItemInterface
{
	GENERATED_BODY()
	
public:
	ABaseItem();

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FName ItemType;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	USceneComponent* Scene;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	USphereComponent* Collision;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	UStaticMeshComponent* StaticMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
	UNiagaraSystem* PickupParticle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
	USoundBase* PickupSound;

	void ConfigureItemCollision();
	bool IsValidActivator(AActor* OtherActor) const;

	UFUNCTION()
	virtual void OnItemOverlap(
	 UPrimitiveComponent* OverlappedComp,
	 AActor* OtherActor,
	 UPrimitiveComponent* OtherComp,
	 int32 OtherBodyIndex,
	 bool bFromSweep,
	 const FHitResult& SweepResult) override;
	UFUNCTION()
	virtual void OnItemEndOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex) override;
	virtual void ActivateItem(AActor* Activator) override;
	virtual FName GetItemType() const override;


	virtual void DestroyItem();


};
