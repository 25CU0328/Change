#pragma once

#include "AbilityBase.h"

class USearchAbility : UAbilityBase
{
public:
	// コンストラクタ
	USearchAbility();
	// デストラクタ
	~USearchAbility();

	// 毎フレーム更新する処理
	void Tick();

public:
	// 能力発動
	void Activate();
	// 能力解除
	void Deactivate();


};