// Fill out your copyright notice in the Description page of Project Settings.


#include "ShopActor.h"
#include "Components/StaticMeshComponent.h"
#include "RPGPlayerState.h"
#include "ThirdPersonRPG.h"
#include "ShopWidget.h"
#include "GameFramework/PlayerController.h"

AShopActor::AShopActor()
{

}

void AShopActor::Interact(AActor* Interactor)
{
	Super::Interact(Interactor);

	// 상호작용한 캐릭터의 PlayerController 가져오기. (창 생성, 마우스커서, 입력 모드들을 playercontroller가 담당하기때문)
	APawn* InteractorPawn = Cast<APawn>(Interactor);
	if (InteractorPawn == nullptr)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(InteractorPawn->GetController());
	if (PC == nullptr || ShopWidgetClass == nullptr)
	{
		return;
	}

	// 첫 생성만 창 생성
	if (ShopWidget == nullptr)
	{
		ShopWidget = CreateWidget<UShopWidget>(PC, ShopWidgetClass);
	}

	if (ShopWidget == nullptr)
	{
		return;
	}

	// 상점 정보(이름, 가격)를 창에 넘겨서 채우기
	ShopWidget->InitShop(this);

	ShopWidget->AddToViewport();

	// 마우스커서 표시 + 입력은 상점 창으로만 감
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(ShopWidget->TakeWidget());
	PC->SetInputMode(InputMode);
	PC->SetShowMouseCursor(true);
}

bool AShopActor::TryPurchase(AActor* Buyer)
{
	// 상호작용한 대상에게서 RPGPlayerState 찾아서 가져가기
	APawn* BuyerPawn = Cast<APawn>(Buyer);
	if (BuyerPawn == nullptr)
	{
		return false; 
	}

	ARPGPlayerState* PS = Cast<ARPGPlayerState>(BuyerPawn->GetPlayerState());
	if (PS == nullptr)
	{
		return false;
	}

	// 재화 소비 시도 : 실패 시 거래 취소
	if (PS->TrySpendGold(Price) == false)
	{
		return false;
	}

	UE_LOG(LogThirdPersonRPG, Log, TEXT("Purchase Success"));
	return true;
}

FText AShopActor::GetInteractPrompt()
{
	return FText::FromString(TEXT("상점"));
}

FText AShopActor::GetItemName() const
{
	return ItemName;	// 물건 이름 리턴
}

int32 AShopActor::GetPrice() const
{
	return Price;	// 가격 리턴
}