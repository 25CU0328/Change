#pragma once

#include "AbilityBase.h"
#include "Change/Gimmick/GroundObject.h"
#include "PaperSpriteComponent.h"
#include "SearchAbility.generated.h"

UCLASS()
class CHANGE_API USearchAbility : public UAbilityBase
{
	GENERATED_BODY()

public:
	USearchAbility();

	// 初期化処理
	void Initialize(AMainCharacter* Owner, EAbilityInputType InputType);
	// 終了時処理
	void Terminate();

	// 毎フレームの更新処理
	void Tick(double DeltaTime) override;

	// 発見したオブジェクトを追加
	void AddFoundObject(AGroundObject* NewObject);

	// 発見したオブジェクトを削除
	void RemoveFoundObject(AGroundObject* NewObject);
protected:
	// 能力発動時の処理
	void OnActivate() override;
	// 能力解除時の処理
	void OnDeactivate() override;

private:
	// スプライトの初期 Scale
	FVector SpriteInitScale = FVector(0.3f, 0.3f, 0.3f);
	// スプライトの目標 Scale
	FVector SpriteTargetScale = FVector(8.0f, 8.0f, 8.0f);

	// コライダーの初期 Scale
	FVector CollliderInitScale = FVector(1.0f, 1.0f, 1.0f);
	// コライダーの目標 Scale
	FVector ColliderTargetScale = FVector(20.0f, 20.0f, 20.0f);

	// スケール補間を行う時の速度
	float ScaleInterpSpeed = 0.35f;

	// 発見したオブジェクトを管理する配列
	TArray<AGroundObject*> FoundObjects;
	// 中、動く円のスプライトコンポネント
	TObjectPtr<UPaperSpriteComponent> InnerSpriteComponent;
	// 外、動かない円のスプライトコンポネント
	TObjectPtr<UPaperSpriteComponent> OuterSpriteComponent;

	TObjectPtr<UPaperSprite> CircleSprite;
};