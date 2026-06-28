#include "BaseItem.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "SpartaCh5/Player/SpartaCharacter.h"

ABaseItem::ABaseItem()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);
	
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(100.0f);
	Collision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Collision->SetCollisionObjectType(ECC_WorldDynamic);
	Collision->SetCollisionResponseToAllChannels(ECR_Ignore);
	Collision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	Collision->SetGenerateOverlapEvents(true);
	Collision->SetupAttachment(Scene);
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StaticMesh->SetupAttachment(Collision);
	
	Collision->OnComponentBeginOverlap.AddDynamic(this, &ABaseItem::OnItemOverlap);
	Collision->OnComponentEndOverlap.AddDynamic(this, &ABaseItem::OnItemEndOverlap);
}

void ABaseItem::BeginPlay()
{
	Super::BeginPlay();

	ConfigureItemCollision();

	if (Collision)
	{
		Collision->UpdateOverlaps();

		TArray<AActor*> OverlappingActors;
		Collision->GetOverlappingActors(OverlappingActors, ASpartaCharacter::StaticClass());

		UE_LOG(LogTemp, Warning, TEXT("[ItemCollision] %s BeginPlay. CollisionEnabled=%d, GenerateOverlap=%s, Radius=%.1f, PlayerOverlaps=%d"),
			*GetName(),
			static_cast<int32>(Collision->GetCollisionEnabled()),
			Collision->GetGenerateOverlapEvents() ? TEXT("true") : TEXT("false"),
			Collision->GetScaledSphereRadius(),
			OverlappingActors.Num());

		for (AActor* Actor : OverlappingActors)
		{
			if (IsValidActivator(Actor))
			{
				UE_LOG(LogTemp, Warning, TEXT("[ItemCollision] %s already overlaps %s at BeginPlay. Activating item."),
					*GetName(),
					*Actor->GetName());
				ActivateItem(Actor);
				break;
			}
		}
	}
}

void ABaseItem::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	ConfigureItemCollision();
}

void ABaseItem::ConfigureItemCollision()
{
	if (!Collision) return;

	Collision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Collision->SetCollisionObjectType(ECC_WorldDynamic);
	Collision->SetCollisionResponseToAllChannels(ECR_Ignore);
	Collision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	Collision->SetGenerateOverlapEvents(true);

	if (StaticMesh && StaticMesh->GetStaticMesh())
	{
		const FVector MeshExtent = StaticMesh->GetStaticMesh()->GetBounds().BoxExtent;
		const float MeshRadius = FMath::Max3(MeshExtent.X, MeshExtent.Y, MeshExtent.Z);
		Collision->SetSphereRadius(FMath::Max(100.0f, MeshRadius), true);
	}
}

bool ABaseItem::IsValidActivator(AActor* OtherActor) const
{
	return OtherActor && (Cast<ASpartaCharacter>(OtherActor) || OtherActor->ActorHasTag(TEXT("Player")));
}

void ABaseItem::OnItemOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("[ItemCollision] %s overlapped Actor=%s, Component=%s, FromSweep=%s"),
		*GetName(),
		OtherActor ? *OtherActor->GetName() : TEXT("None"),
		OtherComp ? *OtherComp->GetName() : TEXT("None"),
		bFromSweep ? TEXT("true") : TEXT("false"));

	if (IsValidActivator(OtherActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("[ItemCollision] %s activated by %s."),
			*GetName(),
			*OtherActor->GetName());
		ActivateItem(OtherActor);
	}
}

void ABaseItem::OnItemEndOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	UE_LOG(LogTemp, Warning, TEXT("[ItemCollision] %s ended overlap with Actor=%s, Component=%s"),
		*GetName(),
		OtherActor ? *OtherActor->GetName() : TEXT("None"),
		OtherComp ? *OtherComp->GetName() : TEXT("None"));
}

void ABaseItem::ActivateItem(AActor* Activator)
{
	UNiagaraComponent* Particle = nullptr;
	
	if (PickupParticle)
	{
		Particle = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			PickupParticle,
			GetActorLocation(),
			GetActorRotation(),
			FVector(1.0f),
			true
		);
	}
	
	if (PickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			GetWorld(),
			PickupSound,
			GetActorLocation()
		);
	}
	
	if (Particle)
	{
		FTimerHandle DestroyParticleTimerHandle;
		TWeakObjectPtr<UNiagaraComponent> WeakParticle = Particle;
						
		GetWorld()->GetTimerManager().SetTimer(
			DestroyParticleTimerHandle,
			[WeakParticle]()
			{
				if (WeakParticle.IsValid())
				{
					WeakParticle->DestroyComponent();
				}
			},
			2.0f,
			false
		);
	}
}

FName ABaseItem::GetItemType() const
{
	return ItemType;
}

void ABaseItem::DestroyItem()
{
	Destroy();
}
