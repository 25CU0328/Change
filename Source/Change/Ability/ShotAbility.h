#pragma once

#include "AbilityBase.h"
#include "ShotAbility.generated.h"

UCLASS()
class CHANGE_API UShotAbility : public UAbilityBase
{
	GENERATED_BODY()

public:
	UShotAbility();

	// 初期化処理
	void Initialize(AMainCharacter* Owner, EAbilityInputType InputType);
	// 終了時処理
	void Terminate();

	// 毎フレームの更新処理
	void Tick(double DeltaTime) override;

protected:
	// 能力発動時の処理
	void OnActivate() override;
	// 能力解除時の処理
	void OnDeactivate() override;

private:
	// タイマー
	float mTimer;


	// 水を出すため使うスプライトコンポネント
	TObjectPtr<UPaperSpriteComponent> WaterSpriteComponent;

	TObjectPtr<UPaperSprite> WaterSprite;
};