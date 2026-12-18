
#include "ShotAbility.h"
#include "PaperSpriteComponent.h"
#include "Components/SphereComponent.h"

// コンストラクタ
FShotAbility::FShotAbility(
	AMainCharacter* InMainCharacter,
	EAbilityInputType InputType
)
	:FAbilityBase(InMainCharacter, InputType)
	,mTimer(0.f)
{
	AbilityType = EAbilityType::Shot;
}

// デストラクタ
FShotAbility::~FShotAbility()
{

}

// 毎フレームの更新処理
void FShotAbility::Tick(double DeltaTime)
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	if (bIsActivating)
	{
		mTimer += DeltaTime;
		if (mTimer >= 1.f)
		{
			OnDeactivate();
		}
	}
	
}

// 能力発動時の処理
void FShotAbility::OnActivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	// falseだと、処理しない
	if (!MainCharacter->GetHaveWater())
	{
		UE_LOG(LogTemp, Warning, TEXT("Not Water1!!"));
		return;
	}
		

	// スプライトコライダーがヌルの場合、処理しない
	if (!MainCharacter->WaterSprite ||
		!MainCharacter->WaterCollider)
	{
		UE_LOG(LogTemp, Warning, TEXT("Not Water2!!"));
		return;
	}

	FVector ForwardVector = MainCharacter->GetForwardVector();

	MainCharacter->WaterSprite->SetVisibility(true);
	MainCharacter->WaterSprite->SetRelativeScale3D(
		FVector(0.1f, 0.1f, 0.1f)
	);
	MainCharacter->WaterCollider->SetRelativeScale3D(
		FVector(0.1f, 0.1f, 0.1f)
	);
	MainCharacter->WaterCollider->SetCollisionEnabled(
		ECollisionEnabled::QueryOnly
	);
	MainCharacter->WaterSprite->SetRelativeLocation(
		FVector(50.0f * ForwardVector.X, 1.0f, 1.0f)
	);
	MainCharacter->WaterCollider->SetRelativeLocation(
		FVector(50.0f * ForwardVector.X, 1.0f, 1.0f)
	);


	bIsActivating = true;
	UE_LOG(LogTemp, Warning, TEXT("Shot Water!!"));
}

// 能力解除時の処理
void FShotAbility::OnDeactivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	MainCharacter->WaterSprite->SetVisibility(false);
	MainCharacter->WaterCollider->SetCollisionEnabled(
		ECollisionEnabled::NoCollision
	);

	MainCharacter->SetHaveWater(false);
	bIsActivating = false;
	mTimer = 0.f;
}