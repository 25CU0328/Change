
#include "PounceAbility.h"
#include "PaperSpriteComponent.h"
#include "Components/SphereComponent.h"

// コンストラクタ
FPounceAbility::FPounceAbility(
	AMainCharacter* InMainCharacter,
	EAbilityInputType InputType
)
	: FAbilityBase(InMainCharacter, InputType)
{
	AbilityType = EAbilityType::Pounce;
}

// デストラクタ
FPounceAbility::~FPounceAbility()
{

}

// 毎フレームの更新処理
void FPounceAbility::Tick(double DeltaTime)
{
	if (!IsActivating())
		return;

	Progress += DeltaTime;
	float T = FMath::Clamp(Progress, 0.0f, 1.0f);
	FVector NewLocation = GetPounceLocation(StartPos, ControlPoint, EndPos, T);
	MainCharacter->SetActorLocation(NewLocation);

	if (T == 1.f)
	{
		bIsActivating = false;
		Progress = 0.f;

		if (GetClosestObject()) {
			GetClosestObject()->Gimmick();

			FoundObjects.Empty();
		}
	}

}

// 見つかったオブジェクトを追加
void FPounceAbility::AddFoundObject(AGroundObject* NewObject)
{
	if (!IsValid(NewObject))
		return;

	if (FoundObjects.Contains(NewObject))
		return;

	FoundObjects.Add(NewObject);
}

// 見つかったオブジェクトを削除
void FPounceAbility::RemoveFoundObject(AGroundObject* NewObject)
{
	if (!IsValid(NewObject))
		return;

	if (!FoundObjects.Contains(NewObject))
		return;

	FoundObjects.Remove(NewObject);
}

// 能力発動時の処理
void FPounceAbility::OnActivate()
{
	if (FoundObjects.Num() == 0)
	{
		bIsActivating = false;
		return;
	}

	// キャラクターの向きに対応する方向ベクトルを取得
	FVector ForwardVector = MainCharacter->GetForwardVector();

	// 現在位置を指定
	StartPos = MainCharacter->GetActorLocation();
	
	FVector ClosestPos = GetClosestObject()->GetActorLocation();
	EndPos = FVector(ClosestPos.X, ClosestPos.Y, StartPos.Z);

	// スタートとエンドからコントロールポイントを計算
	ControlPoint = FVector(
		(StartPos.X + FMath::Abs(EndPos.Y - StartPos.Y) * 0.67f),
		(StartPos.Y - FMath::Abs(EndPos.X - StartPos.X) * 0.67f),
		StartPos.Z + 2.0f
	) + 10.0f;

	Progress = 0.f;
}

// 能力解除時の処理
void FPounceAbility::OnDeactivate()
{
	FoundObjects.Empty();
}

// 飛びかかる時の位置を計算する
FVector FPounceAbility::GetPounceLocation(FVector p1, FVector p2, FVector p3, float t)
{
	t = FMath::Clamp(t, 0.0f, 1.0f);

	FVector A = FMath::Lerp(p1, p2, t);
	FVector B = FMath::Lerp(p2, p3, t);
	return FMath::Lerp(A, B, t);
}

// 一番近いオブジェクトを取得する
AGroundObject* FPounceAbility::GetClosestObject()
{
	if (!IsValid(MainCharacter))
		return nullptr;

	const FVector PlayerPos = MainCharacter->GetActorLocation();

	float ClosestDistance = TNumericLimits<float>::Max();
	AGroundObject* ClosestObject = nullptr;

	for (AGroundObject* Object : FoundObjects)
	{
		if (!IsValid(Object))
			continue;

		const float Distance = FVector::DistSquared(
			PlayerPos,
			Object->GetActorLocation()
		);

		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			ClosestObject = Object;
		}
	}

	return ClosestObject;
}