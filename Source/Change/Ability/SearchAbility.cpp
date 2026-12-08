
#include "SearchAbility.h"
#include "PaperSpriteComponent.h"
#include "Components/SphereComponent.h"

// コンストラクタ
FSearchAbility::FSearchAbility(AMainCharacter* MainCharacter)
	: FAbilityBase(MainCharacter)
{

}

// デストラクタ
FSearchAbility::~FSearchAbility()
{

}

// 毎フレームの更新処理
void FSearchAbility::Tick(double DeltaTime)
{
	FAbilityBase::Tick(DeltaTime);

	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	// AbilitySpriteとAbilityColliderがヌルの場合、処理しない
	if (!MainCharacter->AbilitySprite ||
		!MainCharacter->AbilityCollider)
	{
		return;
	}

	// 現在のスケールを取得
	const FVector CurrentScale = MainCharacter->AbilitySprite->GetRelativeScale3D();
	
	// 新しいスケールを補間して計算
	const FVector NewScale = FMath::VInterpTo(
		CurrentScale,
		TargetScale,
		DeltaTime,
		ScaleInterpSpeed
	);

	// コライダーとスプライトのスケールを更新
	MainCharacter->AbilitySprite->SetRelativeScale3D(NewScale);
	MainCharacter->AbilityCollider->SetRelativeScale3D(NewScale);
}

// 能力発動時の処理
void FSearchAbility::OnActivate()
{
	// MainCharacterがヌルの場合、処理しない
	if(!MainCharacter)
		return;
	
	// AbilitySpriteとAbilityColliderがヌルの場合、処理しない
	if (!MainCharacter->AbilitySprite ||
		!MainCharacter->AbilityCollider)
	{
		return;
	}

	// 画像の表示とコリジョンの有効化
	MainCharacter->AbilitySprite->SetVisibility(true);
	MainCharacter->AbilityCollider->SetCollisionEnabled(
		ECollisionEnabled::QueryOnly
	);
}

// 能力解除時の処理
void FSearchAbility::OnDeactivate()
{
	// MainCharacterがヌルの場合、処理しない
	if (!MainCharacter)
		return;

	// AbilitySpriteとAbilityColliderがヌルの場合、処理しない
	if (!MainCharacter->AbilitySprite ||
		!MainCharacter->AbilityCollider)
	{
		return;
	}

	MainCharacter->AbilitySprite->SetRelativeScale3D(
		FVector(1.0f, 1.0f, 1.0f)
	);

	MainCharacter->AbilityCollider->SetRelativeScale3D(
		FVector(1.0f, 1.0f, 1.0f)
	);

	// 画像の非表示とコリジョンの無効化
	MainCharacter->AbilitySprite->SetVisibility(false);

	MainCharacter->AbilityCollider->SetCollisionEnabled(
		ECollisionEnabled::NoCollision
	);


}
