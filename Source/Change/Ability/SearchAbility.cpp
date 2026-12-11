
#include "SearchAbility.h"
#include "PaperSpriteComponent.h"
#include "Components/SphereComponent.h"

// コンストラクタ
FSearchAbility::FSearchAbility(
	AMainCharacter* InMainCharacter,
	EAbilityInputType InputType
)
	: FAbilityBase(InMainCharacter, InputType)
{
	AbilityType = EAbilityType::SearchObject;
	ActivateTime = 2.0f; // 能力発動時間を設定
	CoolDownTime = 0.0f; // クールダウン時間を設定
}

// デストラクタ
FSearchAbility::~FSearchAbility()
{

}

// 毎フレームの更新処理
void FSearchAbility::Tick(double DeltaTime)
{
	FAbilityBase::Tick(DeltaTime);

	// 能力が発動中でない場合、処理しない
	if (!IsActivating())
		return;

	if (!IsValid(MainCharacter))
		return;

	if (!IsValid(MainCharacter->InnerSearchSprite))
		return;

	// 現在のスケールを取得
	const FVector CurrentScale = MainCharacter->InnerSearchSprite->GetRelativeScale3D();
	
	// 新しいスケールを補間して計算
	const FVector NewScale = FMath::VInterpTo(
		CurrentScale,
		TargetScale,
		DeltaTime,
		ScaleInterpSpeed
	);

	// コライダーとスプライトのスケールを更新
	MainCharacter->InnerSearchSprite->SetRelativeScale3D(NewScale);
}

// 見つかったオブジェクトを追加
void FSearchAbility::AddFoundObject(AGroundObject* NewObject)
{
	if (!IsValid(NewObject))
		return;

	if (FoundObjects.Contains(NewObject))
		return;

	FoundObjects.Add(NewObject);
}

// 見つかったオブジェクトを削除
void FSearchAbility::RemoveFoundObject(AGroundObject* NewObject)
{
	if (!IsValid(NewObject))
		return;

	if (!FoundObjects.Contains(NewObject))
		return;

	FoundObjects.Remove(NewObject);
}

// 能力発動時の処理
void FSearchAbility::OnActivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	// AbilitySpriteとAbilityColliderがヌルの場合、処理しない
	if (!MainCharacter->InnerSearchSprite ||
		!MainCharacter->OuterSearchSprite ||
		!MainCharacter->SearchCollider)
	{
		return;
	}

	// 画像の表示とコリジョンの有効化
	MainCharacter->OuterSearchSprite->SetVisibility(true);
	MainCharacter->InnerSearchSprite->SetVisibility(true);

	MainCharacter->SearchCollider->SetCollisionEnabled(
		ECollisionEnabled::QueryOnly
	);
	

	// コライダーとスプライトのスケール設定
	MainCharacter->SearchCollider->SetRelativeScale3D(TargetScale);
	MainCharacter->InnerSearchSprite->SetRelativeScale3D(InitialScale);
	MainCharacter->OuterSearchSprite->SetRelativeScale3D(TargetScale);

	// スケール補間速度を設定する
	ScaleInterpSpeed = (TargetScale.X - InitialScale.X) / ActivateTime;
}

// 能力解除時の処理
void FSearchAbility::OnDeactivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	// AbilitySpriteとAbilityColliderがヌルの場合、処理しない
	if (!MainCharacter->InnerSearchSprite ||
		!MainCharacter->OuterSearchSprite ||
		!MainCharacter->SearchCollider)
	{
		return;
	}

	MainCharacter->SearchCollider->SetRelativeScale3D(
		FVector(1.0f, 1.0f, 1.0f)
	);
	MainCharacter->InnerSearchSprite->SetRelativeScale3D(
		FVector(1.0f, 1.0f, 1.0f)
	);
	MainCharacter->OuterSearchSprite->SetRelativeScale3D(
		FVector(1.0f, 1.0f, 1.0f)
	);

	// 画像の非表示とコリジョンの無効化
	MainCharacter->OuterSearchSprite->SetVisibility(false);
	MainCharacter->InnerSearchSprite->SetVisibility(false);
	MainCharacter->SearchCollider->SetCollisionEnabled(
		ECollisionEnabled::NoCollision
	);
}
