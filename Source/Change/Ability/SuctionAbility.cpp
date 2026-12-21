
#include "SuctionAbility.h"
#include "Components/SphereComponent.h"

// コンストラクタ
USuctionAbility::USuctionAbility()
	: mTimer(0.f)
{
	AbilityType = EAbilityType::Suction;
}

// 毎フレームの更新処理
void USuctionAbility::Tick(double DeltaTime)
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;
	if (!bIsActivating)return;

	if (MainCharacter->GetHaveWater())
	{
		mTimer += DeltaTime;
		if (mTimer >= 5.f)
		{
			OnDeactivate();
			UE_LOG(LogTemp, Warning, TEXT("Dont Water!!"));
		}
	}
	else
	{
		OnDeactivate();
	}
}

// 能力発動時の処理
void USuctionAbility::OnActivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	MainCharacter->SetHaveWater(true);
	bIsActivating = true;
	UE_LOG(LogTemp, Warning, TEXT("Get Water!!"));
}

// 能力解除時の処理
void USuctionAbility::OnDeactivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	MainCharacter->SetHaveWater(false);
	bIsActivating = false;
	mTimer = 0.f;
	
}