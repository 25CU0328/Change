
#include "SearchAbility.h"
#include "PaperSpriteComponent.h"
#include "Components/SphereComponent.h"

// コンストラクタ
USearchAbility::USearchAbility()
{
	AbilityType = EAbilityType::SearchObject;
	ActivateTime = 2.0f; // 能力発動時間を設定
	CoolDownTime = 0.0f; // クールダウン時間を設定
}

void USearchAbility::Initialize(AMainCharacter* Owner, EAbilityInputType InputType)
{
	Super::Initialize(Owner, InputType);

	InnerSpriteComponent = Owner->GetAbilitySpriteComponent();

	OuterSpriteComponent = Owner->GetAbilitySpriteComponent();

	CircleSprite = Owner->GetSprite("CircleSprite");

	// スプライトを設定する
	InnerSpriteComponent->SetSprite(CircleSprite);
	OuterSpriteComponent->SetSprite(CircleSprite);
}

void USearchAbility::Terminate()
{
	Super::Terminate();

	MainCharacter->ResetAbilitySpriteComponent(InnerSpriteComponent);
	MainCharacter->ResetAbilitySpriteComponent(OuterSpriteComponent);
}

// 毎フレームの更新処理
void USearchAbility::Tick(double DeltaTime)
{
	UAbilityBase::Tick(DeltaTime);

	// 能力が発動中でない場合、処理しない
	if (!IsActivating())
		return;

	if (!IsValid(MainCharacter))
		return;

	if (!IsValid(InnerSpriteComponent))
		return;

	// 現在のスケールを取得
	const FVector CurrentScale = InnerSpriteComponent->GetRelativeScale3D();
	
	// 新しいスケールを補間して計算
	const FVector NewScale = FMath::VInterpTo(
		CurrentScale,
		SpriteTargetScale,
		DeltaTime,
		ScaleInterpSpeed
	);

	// コライダーとスプライトのスケールを更新
	InnerSpriteComponent->SetRelativeScale3D(NewScale);
}

// 見つかったオブジェクトを追加
void USearchAbility::AddFoundObject(AGroundObject* NewObject)
{
	if (!IsValid(NewObject))
		return;

	if (FoundObjects.Contains(NewObject))
		return;

	FoundObjects.Add(NewObject);
}

// 見つかったオブジェクトを削除
void USearchAbility::RemoveFoundObject(AGroundObject* NewObject)
{
	if (!IsValid(NewObject))
		return;

	if (!FoundObjects.Contains(NewObject))
		return;

	FoundObjects.Remove(NewObject);
}

// 能力発動時の処理
void USearchAbility::OnActivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	// AbilitySpriteとAbilityColliderがヌルの場合、処理しない
	if (!InnerSpriteComponent ||
		!OuterSpriteComponent ||
		!MainCharacter->SearchCollider)
	{
		return;
	}

	// 画像の表示とコリジョンの有効化
	InnerSpriteComponent->SetVisibility(true);
	OuterSpriteComponent->SetVisibility(true);

	MainCharacter->SearchCollider->SetCollisionEnabled(
		ECollisionEnabled::QueryOnly
	);
	

	// コライダーとスプライトのスケール設定
	MainCharacter->SearchCollider->SetRelativeScale3D(ColliderTargetScale);
	
	// 大きめの円のスケール設定
	OuterSpriteComponent->SetRelativeScale3D(SpriteTargetScale);
	
	// スケール補間速度を設定する
	ScaleInterpSpeed = (SpriteTargetScale.X - SpriteInitScale.X) / ActivateTime;
}

// 能力解除時の処理
void USearchAbility::OnDeactivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	// AbilitySpriteとAbilityColliderがヌルの場合、処理しない
	if (!InnerSpriteComponent ||
		!OuterSpriteComponent ||
		!MainCharacter->SearchCollider)
	{
		return;
	}

	MainCharacter->SearchCollider->SetRelativeScale3D(CollliderInitScale);
	InnerSpriteComponent->SetRelativeScale3D(SpriteInitScale);
	OuterSpriteComponent->SetRelativeScale3D(SpriteInitScale);

	// 画像の非表示とコリジョンの無効化
	InnerSpriteComponent->SetVisibility(false);
	OuterSpriteComponent->SetVisibility(false);
	MainCharacter->SearchCollider->SetCollisionEnabled(
		ECollisionEnabled::NoCollision
	);
}
