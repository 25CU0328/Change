
#include "DigAbility.h"
#include "Change/Gimmick/GroundObject.h"

// コンストラクタ
UDigAbility::UDigAbility()
{
}

// 毎フレームの更新処理
void UDigAbility::Tick(double DeltaTime)
{

}

// 能力発動時の処理
void UDigAbility::OnActivate()
{
	auto Gimmicks = MainCharacter->GetGimmicks();

	for (auto* Gimmick : Gimmicks)
	{
		if (Cast<AGroundObject>(Gimmick) != nullptr)
		{
			Gimmick->Gimmick();
		}
	}

	bIsActivating = false;
}

// 能力解除時の処理
void UDigAbility::OnDeactivate()
{

}