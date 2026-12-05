// Fill out your copyright notice in the Description page of Project Settings.


#include "DragAndDrop/UI/GameHUD.h"
#include "DragAndDrop/UI/RPGEquipScreen.h"
#include "DragAndDrop/UI/InventoryUI.h"
#include "DragAndDrop/DragAndDropCharacter.h"

void UGameHUD::NativeConstruct()
{
   Super::NativeConstruct();

   BackPack->OnDoubleClick.AddDynamic(this, &UGameHUD::OnBackPackDoubleClick);
   BackPack->OnDropInWorld.AddDynamic(this, &UGameHUD::OnBackPackDropInWorld);
   Belt->OnDoubleClick.AddDynamic(this, &UGameHUD::OnBeltDoubleClick);
   EquipScreen->OnDoubleClick.AddDynamic(this, &UGameHUD::OnEquipmentDoubleClick);
}

void UGameHUD::SetCharacter(ADragAndDropCharacter* ch)
{
   if (Character.IsValid())
   {
      BackPack->UnbindInventory();
      Belt->UnbindInventory();
   }

   Character = ch;
   if (ch)
   {
      BackPack->SetInventory(&ch->BackPack);
      Belt->SetInventory(&ch->Belt);
      EquipScreen->SetCharacter(ch);
   }
}

void UGameHUD::OnBackPackDoubleClick(int index)
{
   //depends on the type of item...
   if (Character.IsValid() && Character->BackPack.Items.IsValidIndex(index))
   {
      FInventoryItem& bpItem = Character->BackPack.Items[index];
      URPGObject* obj = bpItem.Item;
      if (obj)
      {
         const int bpStacks = FMath::Max(1, bpItem.Stacks);
         auto TryEquipFromBackPack = [&](int equipIndex, URPGObject* currentlyEquipped)
         {
            if (bpStacks > 1)
            {
               // Non-stacking equipment slot: only allow equipping 1 stack into an empty slot
               if (currentlyEquipped == nullptr)
               {
                  bpItem.Stacks = bpStacks - 1;
                  EquipScreen->SetObject(equipIndex, obj);
                  BackPack->Refresh();
               }
            }
            else
            {
               bpItem.Item = currentlyEquipped;
               bpItem.Stacks = currentlyEquipped ? 1 : 0;
               EquipScreen->SetObject(equipIndex, obj);
               BackPack->Refresh();
            }
         };

         switch (obj->ItemType)
         {
         case Potion:
         {
            if (Character->Belt.AddItem(obj, bpStacks))
            {
               bpItem.Item = nullptr;
               bpItem.Stacks = 0;
               BackPack->Refresh();
               return;
            }
         }
         break;
         case Helmet:
         {
            TryEquipFromBackPack(0, Character->EquippedHelmet);
         }
         break;
         case Weapon:
         {
            TryEquipFromBackPack(1, Character->EquippedWeapon);
         }
         break;
         case Scroll:
         {
            TryEquipFromBackPack(2, Character->EquippedScroll);
         }
         break;
         }
      }
   }
}

void UGameHUD::OnBeltDoubleClick(int index)
{
   // move clicked item from belt into a slot in the backpack
   if (Character.IsValid() && Character->Belt.Items.IsValidIndex(index))
   {
      FInventoryItem& beltItem = Character->Belt.Items[index];
      URPGObject* obj = beltItem.Item;
      if (!obj)
         return;

      const int beltStacks = FMath::Max(1, beltItem.Stacks);
      if (Character->BackPack.AddItem(obj, beltStacks))
      {
         beltItem.Item = nullptr;
         beltItem.Stacks = 0;
         Belt->Refresh();
      }
   }
}

void UGameHUD::OnEquipmentDoubleClick(int index)
{
   // move clicked item from equipment into a slot in the backpack
   if (Character.IsValid())
   {
      URPGObject* eqObj = EquipScreen->GetObject(index);
      if (!eqObj)
         return;

      if (Character->BackPack.AddItem(eqObj, 1))
      {
         EquipScreen->SetObject(index, nullptr);
      }
   }
}

void UGameHUD::OnBackPackDropInWorld(int index)
{
   if (Character.IsValid() && Character->BackPack.Items.IsValidIndex(index))
   {
      FInventoryItem& bpItem = Character->BackPack.Items[index];
      URPGObject* obj = bpItem.Item;
      if (obj)
      {
         Character->DropItemInFront(obj);

         const int currentStacks = FMath::Max(1, bpItem.Stacks);
         if (currentStacks > 1)
         {
            bpItem.Stacks = currentStacks - 1;
         }
         else
         {
            bpItem.Item = nullptr;
            bpItem.Stacks = 0;
         }

         BackPack->Refresh();
      }
   }
}
