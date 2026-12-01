#include "DragAndDrop/UI/RPGObjectUI.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "DDSlot.h"
#include "DragAndDrop/RPGObject.h"

void URPGObjectUI::SetObject(URPGObject* obj, int32 stackCount)
{
	Obj = obj;
	StackCount = obj ? FMath::Max(1, stackCount) : 1;
	if (obj)
	{
		if (Name) Name->SetText(FText::FromString(obj->GetName()));
		if (Icon) Icon->SetBrushFromTexture(obj->Icon);
	}
	if (Stacks)
	{
		if (obj && StackCount > 1)
		{
			Stacks->SetText(FText::Format(NSLOCTEXT("Inventory", "StackCount", "x{0}"), FText::AsNumber(StackCount)));
			Stacks->SetVisibility(ESlateVisibility::Visible);
		}
		else
		{
			Stacks->SetText(FText::GetEmpty());
			Stacks->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
	SetVisibility(obj == nullptr ? ESlateVisibility::Hidden : ESlateVisibility::Visible);
}

FReply URPGObjectUI::NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (ParentSlot && ParentSlot->ParentContainer)
		ParentSlot->ParentContainer->OnDoubleClicked(ParentSlot->Index);
	return Super::NativeOnMouseButtonDoubleClick(InGeometry, InMouseEvent);
}
