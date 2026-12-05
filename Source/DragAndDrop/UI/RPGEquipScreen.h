// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "RPGEquipScreen.generated.h"

/**
 * 
 */
UCLASS()
class DRAGANDDROP_API URPGEquipScreen : public UUserWidget, public IDDContainer
{
	GENERATED_BODY()
public:

	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UDDSlot* HelmetSlot;
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UDDSlot* WeaponSlot;
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UDDSlot* ScrollSlot;

	virtual bool CanDrop(class UDDSlot* slot, class URPGObject* obj, int stacks = 1) override;
	virtual void Drop(class UDDSlot* slot, class URPGObject* obj, int stacks = 1) override;
	virtual bool IsReadOnly() override { return false; }
	virtual bool SupportsStacks() override { return false; }
	virtual int GetStacks(class UDDSlot* slot) override;
	virtual void OnDoubleClicked(int index) override;

	virtual void NativeConstruct() override;
	
	void SetCharacter(class ADragAndDropCharacter* ch);
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDoubleClick, int, index);
	FOnDoubleClick OnDoubleClick;

	class URPGObject* GetObject(int index);
	void SetObject(int index, class URPGObject* object);

protected:
	class ADragAndDropCharacter* Character;
};
