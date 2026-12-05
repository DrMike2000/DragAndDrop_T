// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RPGItemActor.generated.h"

UCLASS()
class DRAGANDDROP_API ARPGItemActor : public AActor
{
	GENERATED_BODY()

public:
	ARPGItemActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = RPG)
	class UStaticMeshComponent* MeshComponent;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = RPG, meta = (ExposeOnSpawn = "true"))
	class URPGObject* Item = nullptr;

	UFUNCTION(BlueprintCallable, Category = RPG)
	void SetItem(class URPGObject* InItem);

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void NotifyActorOnClicked(FKey ButtonPressed = EKeys::LeftMouseButton) override;

	void UpdateMesh();
};
