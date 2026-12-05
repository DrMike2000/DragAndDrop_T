// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RPGObjectUI.generated.h"

/**
 * 
 */
UCLASS()
class DRAGANDDROP_API URPGObjectUI : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UImage* Icon;
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UTextBlock* Name;
	UPROPERTY(BlueprintReadOnly, meta=(BindWidgetOptional))
	class UTextBlock* Stacks;

	void SetObject(class URPGObject* obj, int stacks = 1);
	void SetStacks(int stacks);
	class URPGObject* GetObj() const { return Obj; }

	class UDDSlot* ParentSlot;
	
	virtual FReply NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);

protected:
	class URPGObject* Obj;
};
