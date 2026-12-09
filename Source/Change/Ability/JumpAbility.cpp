
#include "JumpAbility.h"

#include "Engine/World.h"
#include "Engine/EngineTypes.h"
#include "Engine/HitResult.h"
#include "CollisionQueryParams.h"

// コンストラクタ
FJumpAbility::FJumpAbility(AMainCharacter* InMainCharacter)
	: FAbilityBase(InMainCharacter)
{

}
// デストラクタ
FJumpAbility::~FJumpAbility()
{

}


// 毎フレームの更新処理
void FJumpAbility::Tick(double DeltaTime)
{
	if (!IsActivating())
		return;

	Progress += DeltaTime;
	float T = FMath::Clamp(Progress, 0.0f, 1.0f);
	FVector NewLocation = GetJumpLocation(Start_Jump, Controlpoint, End_Jump, T);
	MainCharacter->SetActorLocation(NewLocation);

	if (T == 1.f)
	{
		bIsActivating = false;
		Progress = 0.f;
	}
}

// 能力発動時の処理
void FJumpAbility::OnActivate()
{
	// キャラクターの向きに対応する方向ベクトルを取得
	FVector ForwardVector = MainCharacter->GetForwardVector();

	// 現在位置を指定
	Start_Jump = MainCharacter->GetActorLocation();
	// 現在位置とスプライトサイズと方向ベクトルを計算し着地点を計算
	End_Jump = MainCharacter->GetActorLocation() + JumpDistance * ForwardVector;

	// ジャンプ先までの経路に障害物があるかどうかの確認
	// 障害物がある場合、は着地点を障害物の手前に設定する
	{
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(MainCharacter);

		const float CheckRadius = 5.0f;
		bool bHit = MainCharacter->GetWorld()->SweepSingleByChannel(
			Hit,
			Start_Jump,
			End_Jump,
			FQuat::Identity,
			ECC_Visibility,
			FCollisionShape::MakeSphere(CheckRadius),
			Params
		);
		if (bHit)
		{
			// 着地点を障害物の手前に設定
			End_Jump = Hit.Location - ForwardVector * CheckRadius;
		}
	}

	// スタートとエンドからコントロールポイントを計算
	Controlpoint = FVector(
		(Start_Jump.X + FMath::Abs(End_Jump.Y - Start_Jump.Y) * 0.67f),
		(Start_Jump.Y - FMath::Abs(End_Jump.X - Start_Jump.X) * 0.67f),
		Start_Jump.Z + 2.0f
	) + 10.0f;

	Progress = 0.f;

	UE_LOG(
		LogTemp, 
		Warning, 
		TEXT("Start Jump, (%f, %f, %f) End Jump, (%f, %f, %f)")
		, Start_Jump.X, Start_Jump.Y, Start_Jump.Z
		, End_Jump.X, End_Jump.Y, End_Jump.Z
	);
}

// 能力解除時の処理
void FJumpAbility::OnDeactivate()
{
	bIsActivating = false;
}

FVector FJumpAbility::GetJumpLocation(FVector p1, FVector p2, FVector p3, float t)
{
	t = FMath::Clamp(t, 0.0f, 1.0f);

	FVector A = FMath::Lerp(p1, p2, t);
	FVector B = FMath::Lerp(p2, p3, t);
	return FMath::Lerp(A, B, t);
}
