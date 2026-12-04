#pragma once

#include "UObject/ObjectPtr.h"
#include "AbilityType.h"
#include "Change/MainCharacter.h"

// 能力を定義するクラスの基底クラス
class UAbilityBase
{
public:
	// コンストラクタ
	UAbilityBase(AMainCharacter* Owner) { MainCharacter = Owner; }
	// デストラクタ
	~UAbilityBase(){}

	// 毎フレーム更新する処理
	virtual void Tick(double DeltaTime) 
	{
		if (bIsActivating)
		{
			ActivateCounter = ActivateCounter > 0 ? ActivateCounter - (float)DeltaTime : ActivateCounter;
		}
		else
		{
			CoolDownCounter = CoolDownCounter > 0 ? CoolDownCounter - (float)DeltaTime : CoolDownCounter;
		}
	}
public:
	// 能力を発動する
	virtual void Activate() = 0;
	// 能力を解除する
	virtual void Deactivate() = 0;

	// 発動中かどうか
	bool IsActivating() const { return bIsActivating; }

protected:
	// 能力の種類
	EAbilityType AbilityType = EAbilityType::None;

	// 能力の発動時間
	float ActivateTime = 0;
	// 次の発動まで必須のクールダウン
	float CoolDownTime = 0;
	// 能力が発動中かを表すフラグ
	bool bIsActivating = false;

	// 所有者
	TObjectPtr<AMainCharacter> MainCharacter;
private:
	// 能力発動のカウンター
	float ActivateCounter = 0;
	// クールダウンのカウンター
	float CoolDownCounter = 0;
	
	
};