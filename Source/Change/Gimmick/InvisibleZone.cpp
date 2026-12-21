// Fill out your copyright notice in the Description page of Project Settings.


#include "InvisibleZone.h"

#include "Kismet/GameplayStatics.h" 
#include "Change/Event/GameEventSubsystem.h"

#include "Change/CollisionType.h"

// Sets default values
AInvisibleZone::AInvisibleZone()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(
		TEXT("RootSceneComponent")
	);
	SetRootComponent(RootSceneComponent);

	// ボックスコライダーの作成
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(
		TEXT("BoxComponent")
	);
	BoxComponent->SetupAttachment(RootSceneComponent);

	// スプライトコンポーネントの作成
	SpriteComponent = CreateDefaultSubobject<UPaperSpriteComponent>(
		TEXT("SpriteComponent")
	);
	SpriteComponent->SetupAttachment(RootSceneComponent);

	
}

// Called when the game starts or when spawned
void AInvisibleZone::BeginPlay()
{
	Super::BeginPlay();
	// スプライトコンポーネントの衝突設定
	SpriteComponent->SetCollisionEnabled(
		ECollisionEnabled::NoCollision
	);

	// ボックスコライダーの衝突設定
	BoxComponent->SetCollisionEnabled(
		ECollisionEnabled::QueryOnly
	);
	BoxComponent->OnComponentBeginOverlap.AddDynamic(
		this,
		&AInvisibleZone::OnOverlapBegin
	);
	BoxComponent->OnComponentEndOverlap.AddDynamic(
		this,
		&AInvisibleZone::OnOverlapEnd
	);

	// マスクマテリアルのインスタンスを作成する
	MaskMaterialInstance = UMaterialInstanceDynamic::Create(
		MaskMaterial,
		this
	);

	MaskMaterialInstance->SetScalarParameterValue(
		TEXT("IsApplyEffect"),
		0.0f
	);

	SpriteComponent->SetMaterial(
		0,
		MaskMaterialInstance
	);

	bIsDetectedBySearchAbility = false;

	bIsApplyEffect = false;

	bIsPlayerInside = false;
}

// 毎フレーム呼ばれる処理
void AInvisibleZone::Tick(float DeltaTime)
{
	if (MainCharacter)
	{
		if (!bIsApplyEffect)
			return;

		if (!bIsDetectedBySearchAbility || bIsPlayerInside)
		{
			MaskMaterialInstance->SetVectorParameterValue(
				TEXT("PlayerLocation"),
				FVector4(
					MainCharacter->GetActorLocation().X,
					MainCharacter->GetActorLocation().Y,
					MainCharacter->GetActorLocation().Z,
					1.0f
				)
			);
		}
		// 効果適用中かつカウントダウン中
		if (revealCounter > 0.0f)
		{
			revealCounter = FMath::Max(
				0.0f,
				revealCounter - DeltaTime
			);

			// カウンターが0になったら解除
			if (revealCounter <= 0.0f)
			{
				MaskMaterialInstance->SetScalarParameterValue(
					TEXT("IsApplyEffect"),
					0.0f
				);

				bIsApplyEffect = false;
			}
		}
	}
	else
	{
		MainCharacter = Cast<AMainCharacter>(
			UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)
		);
	}
}

// 接触し始めた時に呼ばれるイベント関数
UFUNCTION()
void AInvisibleZone::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor->ActorHasTag(TEXT("Player")))
	{
		return;
	}

	ECollisionChannel ObjectType = OtherComp->GetCollisionObjectType();
	if (ObjectType == static_cast<ECollisionChannel>(ECollisionType::Gimmick))
	{
		// 探知能力を使用してない場合処理しない
		if (!MainCharacter->IsUsingAbilityWithType(EAbilityType::SearchObject))
			return;

		MaskMaterialInstance->SetScalarParameterValue(
			TEXT("DisplayRange"),
			SearchDisplayRange * TileSize
		);

		bIsDetectedBySearchAbility = true;
	}
	else if (MainCharacter->GetTransformState() == ETransformState::Fox)
	{
		MaskMaterialInstance->SetScalarParameterValue(
			TEXT("DisplayRange"),
			FoxDisplayRange * TileSize
		);

		bIsDetectedBySearchAbility = false;
	}
	else
	{
		MaskMaterialInstance->SetScalarParameterValue(
			TEXT("DisplayRange"),
			NormalDisplayRange * TileSize
		);

		bIsDetectedBySearchAbility = false;
	}

	// グラデーションの範囲を設定する
	MaskMaterialInstance->SetScalarParameterValue(
		TEXT("GradationRange"),
		GradationRange * TileSize
	);

	revealCounter = 0.0f;

	bIsApplyEffect = true;

	bIsPlayerInside = true;
	// 効果を適応する
	MaskMaterialInstance->SetScalarParameterValue(
		TEXT("IsApplyEffect"),
		1.0f
	);
}

// 離れ始めた時に呼ばれるイベント関数
UFUNCTION()
void AInvisibleZone::OnOverlapEnd(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	if (!OtherActor->ActorHasTag(TEXT("Player")))
	{
		return;
	}

	ECollisionChannel ObjectType = OtherComp->GetCollisionObjectType();
	if (ObjectType == static_cast<ECollisionChannel>(ECollisionType::Gimmick))
	{
		// 探知能力で察知されていなっかた場合は処理しない
		if (!bIsDetectedBySearchAbility)
			return;
	}
	
	// 表示時間のカウントダウン
	revealCounter = revealTime;

	bIsPlayerInside = false;
}
