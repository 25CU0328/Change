
#include "SuctionAbility.h"
#include "PaperSpriteComponent.h"
#include "Components/SphereComponent.h"

// コンストラクタ
FSuctionAbility::FSuctionAbility(
	AMainCharacter* InMainCharacter,
	EAbilityInputType InputType
)
	:FAbilityBase(InMainCharacter, InputType)
	,mTimer(0.f)
{

}

// デストラクタ
FSuctionAbility::~FSuctionAbility()
{

}

// 毎フレームの更新処理
void FSuctionAbility::Tick(double DeltaTime)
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
void FSuctionAbility::OnActivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	MainCharacter->SetHaveWater(true);
	bIsActivating = true;
	UE_LOG(LogTemp, Warning, TEXT("Get Water!!"));
}

// 能力解除時の処理
void FSuctionAbility::OnDeactivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	MainCharacter->SetHaveWater(false);
	bIsActivating = false;
	mTimer = 0.f;
	
}