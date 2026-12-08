// Fill out your copyright notice in the Description page of Project Settings.


#include "GroundObject.h"
#include "Change/CollisionType.h"

// 衝突開始時呼び出される
void AGroundObject::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	// プレイヤーじゃない場合は処理しない
	if (!OtherActor->ActorHasTag("Player"))
		return;

	ECollisionChannel ObjectType = OtherComp->GetCollisionObjectType();

	if(ObjectType == static_cast<ECollisionChannel>(ECollisionType::Gimmick))
	{
		// 衝突時の処理
	}
	else
	{

	}
}

// 衝突終了時呼び出される
void AGroundObject::OnOverlapEnd(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{

}