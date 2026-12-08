// Fill out your copyright notice in the Description page of Project Settings.


#include "ShopWidget.h"
#include "Components/Button.h"
#include "GameFramework/PlayerController.h"

void UShopWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// X 버튼 클릭 시 CloseShop 실행되도록 등록
	if (CloseButton != nullptr)
	{
		CloseButton->OnClicked.AddDynamic(this, &UShopWidget::CloseShop);
	}
}

FReply UShopWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// ESC 눌러 닫기
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		CloseShop();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UShopWidget::CloseShop()
{
	// 원래 게임 조작으로 돌아가기
	APlayerController* PC = GetOwningPlayer();
	if (PC != nullptr)
	{
		PC -> SetInputMode(FInputModeGameOnly());
		PC -> SetShowMouseCursor(false);
	}

	// 화면에서 제거
	RemoveFromParent();
}