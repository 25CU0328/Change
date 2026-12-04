// Fill out your copyright notice in the Description page of Project Settings.


#include "Waterway.h"
#include "Change/ETransformState.h"
#include "Change/MainCharacter.h"

// 毎フレームの更新処理
void AWaterway::Tick(float DeltaTime)
{
	if (IsUesAbility)
	{
		Gimmick();
	}
}

// 衝突開始時呼び出される
void AWaterway::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor)return;

	if (OtherActor->ActorHasTag("Player"))
	{
		pChara = Cast<AMainCharacter>(OtherActor);
		if (pChara->GetTransformState() == ETransformState::Elephant)
		{
			pChara->SetDive(true);
		}
	}
}

// 衝突終了時呼び出される
void AWaterway::OnOverlapEnd(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	if (!OtherActor)return;
}

// ギミックの能力
void AWaterway::Gimmick()
{
}