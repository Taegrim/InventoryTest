#include "InventoryPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Inventory.h"

void AInventoryPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	Inventory = NewObject<UInventory>(this);
	if (!Inventory)
	{
		return;
	}
	
	// 입력이나 화면 뷰를 관리하는 객체를 가져옴 (로컬 플레이어 정보 가져오기)
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (IMC_Inventory)
			{
				Subsystem->AddMappingContext(IMC_Inventory, 0);
			}
		}
	}
	
	SelectedIndex = INDEX_NONE;
	
	UE_LOG(LogTemp, Warning, TEXT("===== Inventory Input Ready ====="));
	UE_LOG(LogTemp, Warning, TEXT("[1][2][3][4][5] : 해당 인덱스 아이템 정보 출력"));
	UE_LOG(LogTemp, Warning, TEXT("[Enter]         : 현재 선택된 아이템 사용"));
}

void AInventoryPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EnhancedInput)
	{
		return;
	}
	
	// 바인딩
	if (IA_SelectNum1)
	{
		EnhancedInput->BindAction(IA_SelectNum1, ETriggerEvent::Started,
			this, &AInventoryPlayerController::OnSelectSlot1);
	}
	if (IA_SelectNum2)
	{
		EnhancedInput->BindAction(IA_SelectNum2, ETriggerEvent::Started,
			this, &AInventoryPlayerController::OnSelectSlot2);
	}
	if (IA_SelectNum3)
	{
		EnhancedInput->BindAction(IA_SelectNum3, ETriggerEvent::Started,
			this, &AInventoryPlayerController::OnSelectSlot3);
	}
	if (IA_SelectNum4)
	{
		EnhancedInput->BindAction(IA_SelectNum4, ETriggerEvent::Started, 
			this, &AInventoryPlayerController::OnSelectSlot4);
	}
	if (IA_SelectNum5)
	{
		EnhancedInput->BindAction(IA_SelectNum5, ETriggerEvent::Started,
			this, &AInventoryPlayerController::OnSelectSlot5);
	}
	if (IA_UseSelectedItem)
	{
		EnhancedInput->BindAction(IA_UseSelectedItem, ETriggerEvent::Started, 
			this, &AInventoryPlayerController::OnUseSelectedItem);
	}
}

void AInventoryPlayerController::OnSelectSlot1(const FInputActionValue& Value)
{
	SelectItem(0);
}

void AInventoryPlayerController::OnSelectSlot2(const FInputActionValue& Value)
{
	SelectItem(1);
}

void AInventoryPlayerController::OnSelectSlot3(const FInputActionValue& Value)
{
	SelectItem(2);
}

void AInventoryPlayerController::OnSelectSlot4(const FInputActionValue& Value)
{
	SelectItem(3);
}

void AInventoryPlayerController::OnSelectSlot5(const FInputActionValue& Value)
{
	SelectItem(4);
}

void AInventoryPlayerController::OnUseSelectedItem(const FInputActionValue& Value)
{
	if (!Inventory)
	{
		return;
	}
	if (SelectedIndex == INDEX_NONE)
	{
		return;
	}
	
	if (Inventory->TryUseItem(SelectedIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("아이템 사용 성공"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("아이템 사용 실패"));
	}
	
	SelectedIndex = INDEX_NONE;
}

void AInventoryPlayerController::SelectItem(int32 Index)
{
	SelectedIndex = Index;
	
	if (!Inventory)
	{
		return;
	}
	
	Inventory->PrintItemInfo(SelectedIndex);
}
