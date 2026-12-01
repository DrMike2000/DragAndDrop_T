// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DragAndDrop/Inventory.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "InventoryUI.generated.h"

UCLASS()
class DRAGANDDROP_API UInventoryUI : public UUserWidget, public IDDContainer
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UPanelWidget* Container;
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UDDSlot* Prefab;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 AllowedTypes;

	// Set this to true for an inventory that should not be modified, such as a palette.
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool ReadOnly = false;

	void SetInventory(FInventory* inventory);
	FInventory* GetInventory() { return Inventory; }

	virtual bool CanDrop(class UDDSlot* slot, class URPGObject* obj, int32 stacks) override;
	virtual void Drop(class UDDSlot* slot, class URPGObject* obj, int32 stacks) override;
	virtual int32 GetStacks(int index) override;
	virtual bool SupportsStacks() const override { return true; }
	virtual bool IsReadOnly() override { return ReadOnly; }
	virtual void OnDoubleClicked(int index) override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDoubleClick, int, index);
	FOnDoubleClick OnDoubleClick;

	void Refresh();

protected:
	void CreateSlots();

	FInventory* Inventory = nullptr;
	TArray<class UDDSlot*> Slots;
};
