
#include "ShotAbility.h"
#include "Components/SphereComponent.h"

// コンストラクタ
UShotAbility::UShotAbility()
{
	mTimer = 0.0f;
	AbilityType = EAbilityType::Shot;
}

// 初期化処理
void UShotAbility::Initialize(AMainCharacter* Owner, EAbilityInputType InputType)
{
	Super::Initialize(Owner, InputType);

	WaterSpriteComponent = Owner->GetAbilitySpriteComponent();
	WaterSprite = Owner->GetSprite("WaterSprite");

	WaterSpriteComponent->SetSprite(WaterSprite);
}

// 終了時処理
void UShotAbility::Terminate()
{
	Super::Terminate();

	MainCharacter->ResetAbilitySpriteComponent(WaterSpriteComponent);
}

// 毎フレームの更新処理
void UShotAbility::Tick(double DeltaTime)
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
void UShotAbility::OnActivate()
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
	if (!WaterSpriteComponent ||
		!MainCharacter->WaterCollider)
	{
		UE_LOG(LogTemp, Warning, TEXT("Not Water2!!"));
		return;
	}

	FVector ForwardVector = MainCharacter->GetForwardVector();

	WaterSpriteComponent->SetVisibility(true);
	WaterSpriteComponent->SetRelativeScale3D(
		FVector(0.1f, 0.1f, 0.1f)
	);
	MainCharacter->WaterCollider->SetRelativeScale3D(
		FVector(0.1f, 0.1f, 0.1f)
	);
	MainCharacter->WaterCollider->SetCollisionEnabled(
		ECollisionEnabled::QueryOnly
	);
	WaterSpriteComponent->SetRelativeLocation(
		FVector(50.0f * ForwardVector.X, 1.0f, 1.0f)
	);
	MainCharacter->WaterCollider->SetRelativeLocation(
		FVector(50.0f * ForwardVector.X, 1.0f, 1.0f)
	);


	bIsActivating = true;
	UE_LOG(LogTemp, Warning, TEXT("Shot Water!!"));
}

// 能力解除時の処理
void UShotAbility::OnDeactivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	if (!WaterSpriteComponent)
		return;

	WaterSpriteComponent->SetVisibility(false);
	MainCharacter->WaterCollider->SetCollisionEnabled(
		ECollisionEnabled::NoCollision
	);

	MainCharacter->SetHaveWater(false);
	bIsActivating = false;
	mTimer = 0.f;
}