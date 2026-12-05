// Fill out your copyright notice in the Description page of Project Settings.

#include "RPGItemActor.h"

#include "Components/StaticMeshComponent.h"
#include "DragAndDropCharacter.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/PlayerController.h"
#include "RPGObject.h"

ARPGItemActor::ARPGItemActor()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
	MeshComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void ARPGItemActor::SetItem(URPGObject* InItem)
{
	Item = InItem;
	UpdateMesh();
}

void ARPGItemActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	UpdateMesh();
}

void ARPGItemActor::BeginPlay()
{
	Super::BeginPlay();
	UpdateMesh();
}

void ARPGItemActor::UpdateMesh()
{
	if (MeshComponent && Item && Item->StaticMesh)
	{
		MeshComponent->SetStaticMesh(Item->StaticMesh);
	}
}

void ARPGItemActor::NotifyActorOnClicked(FKey ButtonPressed)
{
	Super::NotifyActorOnClicked(ButtonPressed);

	if (ButtonPressed != EKeys::LeftMouseButton)
		return;

	if (!Item)
		return;

	APlayerController* PlayerController = GEngine ? GEngine->GetFirstLocalPlayerController(GetWorld()) : nullptr;
	if (ADragAndDropCharacter* Character = PlayerController ? Cast<ADragAndDropCharacter>(PlayerController->GetPawn()) : nullptr)
	{
		if (Character->AddItemToBackPack(Item, 1))
		{
			Destroy();
		}
	}
}
