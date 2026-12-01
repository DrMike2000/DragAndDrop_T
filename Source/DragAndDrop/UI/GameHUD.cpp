#include "DragAndDrop/UI/GameHUD.h"
#include "DragAndDrop/UI/RPGEquipScreen.h"
#include "DragAndDrop/UI/InventoryUI.h"
#include "DragAndDrop/DragAndDropCharacter.h"
#include "DragAndDrop/RPGObject.h"

void UGameHUD::NativeConstruct()
{
	Super::NativeConstruct();
	BackPack->OnDoubleClick.AddDynamic(this, &UGameHUD::OnBackPackDoubleClick);
	Belt->OnDoubleClick.AddDynamic(this, &UGameHUD::OnBeltDoubleClick);
	EquipScreen->OnDoubleClick.AddDynamic(this, &UGameHUD::OnEquipmentDoubleClick);
}

void UGameHUD::SetCharacter(ADragAndDropCharacter* ch)
{
	Character = ch;
	BackPack->SetInventory(&ch->BackPack);
	Belt->SetInventory(&ch->Belt);
	EquipScreen->SetCharacter(ch);
}

void UGameHUD::OnBackPackDoubleClick(int index)
{
	if (!Character.IsValid() || !Character->BackPack.Items.IsValidIndex(index)) return;
	FInventoryItem& item = Character->BackPack.Items[index];
	URPGObject* obj = item.Item;
	if (!obj) return;
	switch (obj->ItemType)
	{
	case Potion:
		for (int32 i = 0; i < Character->Belt.Items.Num(); ++i)
		{
			if (!Character->Belt.Items[i].Item)
			{
				Character->Belt.Items[i] = item;
				item = FInventoryItem();
				BackPack->Refresh(); Belt->Refresh(); return;
			}
		}
		break;
	case Helmet:
		item.Item = Character->EquippedHelmet;
		EquipScreen->SetObject(0, obj); BackPack->Refresh(); break;
	case Weapon:
		item.Item = Character->EquippedWeapon;
		EquipScreen->SetObject(1, obj); BackPack->Refresh(); break;
	case Scroll:
		item.Item = Character->EquippedScroll;
		EquipScreen->SetObject(2, obj); BackPack->Refresh(); break;
	}
}

void UGameHUD::OnBeltDoubleClick(int index)
{
	if (!Character.IsValid() || !Character->Belt.Items.IsValidIndex(index)) return;
	for (FInventoryItem& item : Character->BackPack.Items)
	{
		if (!item.Item)
		{
			item = Character->Belt.Items[index];
			Character->Belt.Items[index] = FInventoryItem();
			BackPack->Refresh(); Belt->Refresh(); return;
		}
	}
}

void UGameHUD::OnEquipmentDoubleClick(int index)
{
	if (!Character.IsValid()) return;
	for (FInventoryItem& item : Character->BackPack.Items)
	{
		if (!item.Item)
		{
			item.Item = EquipScreen->GetObject(index);
			item.Stacks = 1;
			EquipScreen->SetObject(index, nullptr);
			BackPack->Refresh(); return;
		}
	}
}
