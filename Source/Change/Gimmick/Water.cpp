// Fill out your copyright notice in the Description page of Project Settings.


#include "Water.h"
#include "Change/MainCharacter.h"
#include "Change/Event/GameEventSubsystem.h"

// 毎フレームの更新処理
void AWater::Tick(float DeltaTime)
{
	if (IsUesAbility)
	{
		Gimmick();
	}
}

// 衝突開始時呼び出される
void AWater::OnOverlapBegin(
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
		IsUesAbility = true;
	}
}

// 衝突終了時呼び出される
void AWater::OnOverlapEnd(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	if (!OtherActor)return;

	pChara = NULL;
	IsUesAbility = false;
}

// 対象の動物かどうかチェック
bool AWater::IsAnimalcheck(ETransformState etrasnformstate)
{
	bool chack = false;

	if (etrasnformstate == ETransformState::Elephant)
	{
		chack = true;
	}
	return chack;
}

// ギミックの能力
void AWater::Gimmick()
{
	if (!pChara)return;

	if (!pChara->IsUsingAbility() && !pChara->GetbDaving())
	{
		// イベント発送
		auto EventManager = GetGameInstance()->GetSubsystem<UGameEventSubsystem>();
		EventManager->SendEvent(PressedEvent, PressedEventMessage);
		IsUesAbility = false;
	}
}