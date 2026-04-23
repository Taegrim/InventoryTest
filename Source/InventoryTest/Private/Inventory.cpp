#include "Inventory.h"

UInventory::UInventory()
{
	InitializeItemDataBase();
	InitializeItems();
	
	PrintInventory();
	PrintTitles();
}

void UInventory::InitializeItemDataBase()
{
	ItemDatabase.Empty();
	
	{
		FItemData Data{};
		Data.Name = FText::FromString(TEXT("Potion"));
		Data.Description = FText::FromString(TEXT("체력을 회복하는 포션입니다."));
		Data.RequiredTitleID = NAME_None;
		Data.ItemType = EItemType::Consume;
		Data.GrantedTitleID = NAME_None;
		ItemDatabase.Add(TEXT("Potion"), Data);
	}
	
	{
		FItemData Data{};
		Data.Name = FText::FromString(TEXT("TreasureBox"));
		Data.Description = FText::FromString(TEXT("보물이 담긴 상자입니다. 상자를 열기 위해선 탐험가 칭호가 필요합니다."));
		Data.RequiredTitleID = TEXT("Explorer");
		Data.ItemType = EItemType::Consume;
		Data.GrantedTitleID = NAME_None;
		ItemDatabase.Add(TEXT("TreasureBox"), Data);
	}

	{
		FItemData Data{};
		Data.Name = FText::FromString(TEXT("ExplorerScroll"));
		Data.Description = FText::FromString(TEXT("탐험가 칭호를 얻는 스크롤입니다."));
		Data.RequiredTitleID = NAME_None;
		Data.ItemType = EItemType::GrantTitle;
		Data.GrantedTitleID = TEXT("Explorer");
		ItemDatabase.Add(TEXT("ExplorerScroll"), Data);
	}
}

void UInventory::InitializeItems()
{
	Items.Empty();

	AddItem(TEXT("Potion"), 3);
	AddItem(TEXT("ExplorerScroll"), 1);
	AddItem(TEXT("TreasureBox"), 1);
	AddItem(TEXT("TreasureBox"), 1);	// 기존 아이템 스택 개수 증가
}

bool UInventory::AddItem(const FName& ItemID, int32 Count)
{
	// 유효하지 않은 인자라면 false
	if (ItemID.IsNone())
	{
		UE_LOG(LogTemp, Error, TEXT("유효하지 않은 ID 입니다"));
		return false;
	}

	if (Count <= 0)
	{
		UE_LOG(LogTemp, Error, TEXT("유효하지 않은 개수 입니다 : %d"), Count);
		return false;
	}
	
	// 데이터베이스에 없는 아이템이면 false
	const FItemData* ItemData = ItemDatabase.Find(ItemID);
	if (!ItemData)
	{
		UE_LOG(LogTemp, Error, TEXT("데이터베이스에 없는 아이템입니다 : %s"), *ItemID.ToString());
		return false;
	}
	
	FItem* FoundItem = Items.FindByPredicate([&ItemID](const FItem& Item)
	{
		return Item.ItemID == ItemID;
	});
	
	if (!FoundItem)
	{
		Items.Add({ItemID, Count});
		UE_LOG(LogTemp, Warning, TEXT("새 아이템 추가 - %s, %d"),
			*ItemID.ToString(), Count);
	}
	else
	{
		FoundItem->Count += Count;
		UE_LOG(LogTemp, Warning, TEXT("아이템 개수 증가 - %s, %d"),
			*ItemID.ToString(), FoundItem->Count);
	}
	
	return true;
}

void UInventory::PrintItemInfo(int32 Index) const
{
	if (!Items.IsValidIndex(Index))
	{
		UE_LOG(LogTemp, Warning, TEXT("유효하지 않은 인덱스입니다."));
		return;
	}
	
	const FItem& Item = Items[Index];
	
	const FItemData* ItemData = ItemDatabase.Find(Item.ItemID);
	if (!ItemData)
	{
		UE_LOG(LogTemp, Warning, TEXT("아이템 데이터베이스에 없는 아이템 정보입니다. %s"),
			*Item.ItemID.ToString());
		return;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("===== Slot %d Info ====="), Index + 1);
	UE_LOG(LogTemp, Warning, TEXT("Item ID       : %s"), *Item.ItemID.ToString());
	UE_LOG(LogTemp, Warning, TEXT("Name          : %s"), *ItemData->Name.ToString());
	UE_LOG(LogTemp, Warning, TEXT("Description   : %s"), *ItemData->Description.ToString());
	UE_LOG(LogTemp, Warning, TEXT("Stack Count   : %d"), Item.Count);
	UE_LOG(LogTemp, Warning, TEXT("Require Title : %s"), *ItemData->RequiredTitleID.ToString());
	UE_LOG(LogTemp, Warning, TEXT("Item Type     : %s"), *GetItemTypeString(ItemData->ItemType));
	UE_LOG(LogTemp, Warning, TEXT("Granted Title : %s"), *ItemData->GrantedTitleID.ToString());
}

bool UInventory::TryUseItem(int32 Index)
{
    if (!CanUseItem(Index))
    {
        UE_LOG(LogTemp, Warning, TEXT("사용할 수 없는 아이템입니다."));
        return false;
    }

    if (!Items.IsValidIndex(Index))
    {
        UE_LOG(LogTemp, Warning, TEXT("유효하지 않은 인덱스입니다."));
        return false;
    }

    const FName ItemID = Items[Index].ItemID;
    const FItemData* ItemData = ItemDatabase.Find(ItemID);
    if (!ItemData)
    {
        UE_LOG(LogTemp, Error, TEXT("아이템 데이터를 찾을 수 없습니다."));
        return false;
    }

	UE_LOG(LogTemp, Warning, TEXT("아이템을 사용합니다"));
	
	// 칭호 부여 타입이면
    if (ItemData->ItemType == EItemType::GrantTitle)
    {
    	// 부여할 칭호 ID가 존재한다면
        if (!ItemData->GrantedTitleID.IsNone())
        {
            Titles.Add(ItemData->GrantedTitleID);

            UE_LOG(LogTemp, Warning, TEXT("%s 칭호를 받았습니다."),
                *ItemData->GrantedTitleID.ToString());
        }
    }

    Items[Index].Count -= 1;

    if (Items[Index].Count <= 0)
    {
        Items.RemoveAt(Index);
    }

	// 사용후 현재 상태 출력
    PrintInventory();
    PrintTitles();

    return true;
}

bool UInventory::CanUseItem(int32 Index) const
{
	if (!Items.IsValidIndex(Index))
	{
		return false;
	}

	const FItem& Item = Items[Index];

	if (Item.Count <= 0)
	{
		return false;
	}

	const FItemData* ItemData = ItemDatabase.Find(Item.ItemID);
	if (!ItemData)
	{
		return false;
	}

	// 칭호가 필요한 타입이면서 해당 칭호가 없는지 체크
	if (!ItemData->RequiredTitleID.IsNone() &&
		!Titles.Contains(ItemData->RequiredTitleID))
	{
		UE_LOG(LogTemp, Warning, TEXT("칭호가 없어 사용할 수 없습니다!"));
		return false;
	}

	return true;
}

FString UInventory::GetItemTypeString(EItemType ItemType) const
{
	switch (ItemType)
	{
	case EItemType::None:
		return TEXT("None");
	case EItemType::Consume:
		return TEXT("Consume");
	case EItemType::GrantTitle:
		return TEXT("GrantTitle");
	default:
		return TEXT("Unknown");
	}
}

void UInventory::PrintInventory()
{
	UE_LOG(LogTemp, Warning, TEXT("======= 인벤토리 ======="));
	
	for (int32 i = 0; i < Items.Num(); ++i)
	{
		if (Items.IsValidIndex(i))
		{
			UE_LOG(LogTemp, Warning, TEXT("%d : %s %d"),
				i + 1, *Items[i].ItemID.ToString(), Items[i].Count);
		}
	}
}

void UInventory::PrintTitles()
{
	UE_LOG(LogTemp, Warning, TEXT("===== 보유한 칭호 ====="));

	if (Titles.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("None"));
		return;
	}

	for (const FName& Title : Titles)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s"), *Title.ToString());
	}
	
	UE_LOG(LogTemp, Warning, TEXT("======================"));
}
