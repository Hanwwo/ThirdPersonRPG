// Fill out your copyright notice in the Description page of Project Settings.


#include "ShopWidget.h"
#include "ShopActor.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"


void UShopWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// X 버튼 클릭 시 CloseShop 실행되도록 등록
	if (CloseButton != nullptr)
	{
		CloseButton->OnClicked.AddDynamic(this, &UShopWidget::CloseShop);
	}

	// 구매 버튼 클릭 시 OnBuyClicked 실행되도록 등록
	if (BuyButton != nullptr)
	{
		BuyButton->OnClicked.AddDynamic(this, &UShopWidget::OnBuyClicked);
	}
}

void UShopWidget::NativeConstruct()
{
	Super::NativeConstruct();        

	if (NotEnoughGoldText != nullptr)
	{
		NotEnoughGoldText->SetVisibility(ESlateVisibility::Hidden);   // 창을 재사용하는데, 이전에 떠 있었던 골드부족문구 같은게 다시 열 때는 안보이게 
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

void UShopWidget::InitShop(AShopActor* InShop)
{
	OwningShop = InShop;             

	if (OwningShop == nullptr)       
	{
		return;
	}

	// 물건 표시
	if (ItemNameText != nullptr)
	{
		ItemNameText->SetText(OwningShop->GetItemName());   
	}

	// 가격 표시 (예: 300 G)
	if (PriceText != nullptr)
	{
		PriceText->SetText(FText::Format(FText::FromString(TEXT("{0} G")), FText::AsNumber(OwningShop->GetPrice())));
	}
}

void UShopWidget::OnBuyClicked()
{
	if (OwningShop == nullptr)
	{
		return;
	}

	// 구매 시도 (산 사람 = 이 창을 가진 플레이어의 캐릭터)
	bool bSuccess = OwningShop->TryPurchase(GetOwningPlayerPawn());

	if (NotEnoughGoldText == nullptr)
	{
		return;
	}

	// 실패하면 골드 부족 표시, 성공하면 숨김
	if (bSuccess)
	{
		NotEnoughGoldText->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		NotEnoughGoldText->SetVisibility(ESlateVisibility::Visible);
	}
}