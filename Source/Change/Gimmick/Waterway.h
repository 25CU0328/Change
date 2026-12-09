#pragma once

#include "CoreMinimal.h"
#include "GimmickBase.h"
#include "Waterway.generated.h"

/**
 *
 */
UCLASS()
class CHANGE_API AWaterway : public AGimmickBase
{
	GENERATED_BODY()

public:
	// 毎フレームの更新処理
	virtual void Tick(float DeltaTime) override;

protected:
	// 衝突開始時呼び出される
	virtual void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	)override;

	// 衝突終了時呼び出される
	virtual void OnOverlapEnd(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	)override;

private:
	// ギミックの能力
	void Gimmick()override;

	AMainCharacter* pChara;
};