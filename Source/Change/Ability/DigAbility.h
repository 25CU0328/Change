#pragma once

#include "AbilityBase.h"

class FDigAbility : public FAbilityBase
{
public:
	// コンストラクタ
	FDigAbility(
		AMainCharacter* InMainCharacter,
		EAbilityInputType InputType
	);
	// デストラクタ
	~FDigAbility();

	// 毎フレームの更新処理
	void Tick(double DeltaTime) override;
protected:
	// 能力発動時の処理
	void OnActivate() override;
	// 能力解除時の処理
	void OnDeactivate() override;

private:

};