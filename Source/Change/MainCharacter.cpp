// Fill out your copyright notice in the Description page of Project Settings.

#include "MainCharacter.h"
#include "Kismet/KismetSystemLibrary.h" 
#include "Kismet/GameplayStatics.h" 

// プレイヤーコントローラーのクラスを使うため
#include "Player/MainCharacterController.h"		
#include "Gimmick/Stone.h"

// PaperZDアニメションをコントロールするためインクルード
#include "PaperZDCharacter.h"
#include "PaperZDAnimationComponent.h"
#include "PaperZDAnimInstance.h"

// Boxコンポーネント
#include "Components/BoxComponent.h"

// UCharacterMovementComponent を使うためのヘッダー
#include "GameFramework/CharacterMovementComponent.h" 
#include "PaperSpriteComponent.h"
#include "PaperSprite.h"

#include "Components/SphereComponent.h"
#include "Components/CapsuleComponent.h"

#include "Ability/AbilityBase.h"
#include "Ability/SearchAbility.h"
#include "Ability/JumpAbility.h"
#include "Ability/DigAbility.h"
#include "Ability/PounceAbility.h"
#include "Ability/SuctionAbility.h"
#include "Ability/ShotAbility.h"

// イベントを受けるためにインクルード
#include "Change/Event/GameEventSubsystem.h"

// Sets default values
AMainCharacter::AMainCharacter()
	:m_bUesingAbility(false)
	, bIsPushingStone(false)
	, StopMove(false)
	, ForwardVector(0, 0, 0)
	, DashGauge(0.f)
	, bDashing(false)
	, DashTime(0.f)
	, CurrentSpeed(0.f)
	, bChargeing(false)
	, ChargeThreshold(70.f)
	, bintovergrownPath(false)
	, Movementvector(0.f, 0.f)
	, bDive(false)
	, bDiving(false)
	, bDiveset(false)
	, bHaveWater(false)
	, StartDive(0.f,0.f,0.f)
	, EndDive(0.f, 0.f, 0.f)
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// デストラクター
AMainCharacter::~AMainCharacter()
{}

// ゲーム開始時の処理
void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();

	// プレイヤーコントローラーにキャストできないなら処理しない
	auto* playerController = Cast<AMainCharacterController>(Controller);
	if (!playerController)
		return;

	// 入力を有効にする
	EnableInput(playerController);

	// 移動処理を行うためのコンポーネントを取得する
	MovementComponent = GetCharacterMovement();

	// アニメーションコンポネントを取得する
	AnimationComponent = FindComponentByClass<UPaperZDAnimationComponent>();

	// 能力のスプライトとコライダーを取得する
	SearchCollider = FindComponentByClass<USphereComponent>();
	SearchCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SearchCollider->OnComponentBeginOverlap.AddDynamic(
		this, &AMainCharacter::OnSearchOverlapBegin
	);
	SearchCollider->OnComponentEndOverlap.AddDynamic(
		this, &AMainCharacter::OnSearchOverlapEnd
	);

	WaterCollider = FindComponentByClass<USphereComponent>();
	WaterCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WaterCollider->OnComponentBeginOverlap.AddDynamic(
		this, &AMainCharacter::OnWaterOverlapBegin
	);

	// 能力に使うためのスプライトコンポネントを取得・保存する
	TArray<UPaperSpriteComponent*> AbilitySprites;

	GetComponents<UPaperSpriteComponent>(AbilitySprites);

	for (UPaperSpriteComponent* Sprite : AbilitySprites)
	{
		if (Sprite)
		{
			FAbilitySpritePair Pair;
			Pair.SpriteComponent = Sprite;
			Pair.bIsInUse = false;
			AbilitySpritePairs.Add(Pair);
		}
	}


	auto EventManager = GetGameInstance()->GetSubsystem<UGameEventSubsystem>();
	EventManager->Register<AMainCharacter>(
		EGameEvent::RoomReset,
		this,
		&AMainCharacter::OnRoomReset
	);
	EventManager->Register<AMainCharacter>(
		EGameEvent::Transform,
		this,
		&AMainCharacter::OnTransformAnimal
	);

	
	auto CapsuleCollider = GetCapsuleComponent();
	CapsuleCollider->OnComponentBeginOverlap.AddDynamic(
		this, &AMainCharacter::OnOverlapBegin
	);
	CapsuleCollider->OnComponentEndOverlap.AddDynamic(
		this, &AMainCharacter::OnOverlapEnd
	);

	
	// 各状態の初期化
	InitPlayerStatus();

	ApplyCharacterFormData();
}

// Called every frame
void AMainCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 状態の更新
	UpdatePlayerState();

	// ダッシュの更新
	UpdateDash(DeltaTime);

	// 突撃中の更新
	UpdateCharge();

	UpdateElephantUbility(DeltaTime);

	if(CurrentAbilities.Num() > 0)
	{
		for (auto* Ability : CurrentAbilities)
		{
			Ability->Tick(DeltaTime);
		}
	}
}

// Called to bind functionality to input
void AMainCharacter::SetupPlayerInputComponent(UInputComponent* _playerInputComponent)
{
	Super::SetupPlayerInputComponent(_playerInputComponent);
}

// プレイヤーの移動処理
void AMainCharacter::UpdateMovement(const FVector2f& MovementVector)
{
	// MovementComponentが取得できない場合は処理しない
	if (!MovementComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("Cant Find MovementComponent!"));
		return;
	}
	if (bintovergrownPath)
	{
		SetOvergrownPathvector(MovementVector);
		return;
	}


	if (StopMove)
	{
		return;
	}

	if (MovementVector.X != 0.0f)
	{
		if (MovementComponent->Velocity.Y != 0.0f)
		{
			// 移動を停止）
			MovementComponent->StopMovementImmediately();
		}
		// キャラクターの右方向に移動する
		if (m_bUesingAbility)
		{
			if ((MovementVector.X != MovementConstraint.X ||
				MovementVector.Y != MovementConstraint.Y) &&
				MovementConstraint != FVector::ZeroVector
				)
			{

				UE_LOG(
					LogTemp,
					Warning,
					TEXT("MovementVector:(%.1f, %.1f), MovementConstraint:(%.1f, %.1f)"),
					MovementVector.X,
					MovementVector.Y,
					MovementConstraint.X,
					MovementConstraint.Y
				);
				return;
			}

		}


		AddMovementInput(FVector(1, 0, 0), MovementVector.X);
	}
	else if (MovementVector.Y != 0.0f)
	{
		if (MovementComponent->Velocity.X != 0.0f)
		{
			// 移動を停止）
			MovementComponent->StopMovementImmediately();
		}

		// キャラクターの右方向に移動する
		if (m_bUesingAbility)
		{
			if (m_bUesingAbility)
			{
				if ((MovementVector.X != MovementConstraint.X ||
					MovementVector.Y != MovementConstraint.Y) &&
					MovementConstraint != FVector::ZeroVector
					)
				{

					UE_LOG(
						LogTemp,
						Warning,
						TEXT("MovementVector:(%.1f, %.1f), MovementConstraint:(%.1f, %.1f)"),
						MovementVector.X,
						MovementVector.Y,
						MovementConstraint.X,
						MovementConstraint.Y
					);
					return;
				}
			}
		}

		// キャラクターの前方向に移動する
		AddMovementInput(FVector(0, -1, 0), MovementVector.Y);
	}
}


// プレイヤーの向きを更新する
void AMainCharacter::UpdateDirection(const FVector2f& MovementVector)
{
	if (StopMove)
	{
		return;
	}

	// 水平方向の入力を優先する
	if (FMath::Abs(MovementVector.X) != 0.0f)
	{
		if (MovementVector.X >= 0.0f)
		{
			PlayerDirection = EPlayerDirection::Right;
		}
		else if (MovementVector.X < 0.0f)
		{
			PlayerDirection = EPlayerDirection::Left;
		}
	}
	else
	{
		if (MovementVector.Y > 0.0f)
		{
			PlayerDirection = EPlayerDirection::Up;
		}
		else if (MovementVector.Y < 0.0f)
		{
			PlayerDirection = EPlayerDirection::Down;
		}
	}
}

// 各プレイヤーステータスの初期化
void AMainCharacter::InitPlayerStatus()
{
	// プレイヤーの状態をアイドル状態に初期化
	CurrentPlayerState = EPlayerState::Idle;

	// プレイヤーの向きを右に初期化
	PlayerDirection = EPlayerDirection::Right;

	//　変身の状態を人間に初期化
	TransformState = ETransformState::Human;

	// 移動制限を初期化する
	MovementConstraint = FVector::ZeroVector;

	bIsPushingStone = false;

	m_bUesingAbility = false;

	// 移動コンポネントの処理を止める
	MovementComponent->StopMovementImmediately();

	// 使用中の能力がある場合、能力を解除
	for (auto* Ability : CurrentAbilities)
	{
		if (Ability->IsActivating())
		{
			Ability->Deactivate();
			Ability->Terminate();
		}
	}

	CurrentAbilities.Empty();
}

// プレイヤー状態を更新する
void AMainCharacter::UpdatePlayerState()
{
	if (bDiving) {
		CurrentPlayerState = EPlayerState::UseAbility;
	}
	else
	{
		// 移動中かどうかで状態を更新する
		if (!FMath::IsNearlyZero(MovementComponent->Velocity.X) ||
			!FMath::IsNearlyZero(MovementComponent->Velocity.Y)
			)
		{
			CurrentPlayerState = EPlayerState::Move;
		}
		else
		{
			CurrentPlayerState = EPlayerState::Idle;
		}
	}
}

// 変身データを更新する
void AMainCharacter::ApplyCharacterFormData()
{
	// データ名を取得する
	const UEnum* EnumPtr = StaticEnum<ETransformState>();

	FName TargetRowName = FName(
		EnumPtr->GetNameStringByValue(
			static_cast<int64>(TransformState)
		)
	);
	if (TargetRowName.IsNone())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid TransformState!"));
		return;
	}

	FAnimalFormData* Data = AnimalFormDataTable->FindRow<FAnimalFormData>(
		TargetRowName,
		TEXT("GetAnimalFormData"),
		false
	);
	if (!Data)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to find animal form data for state: %s"), *TargetRowName.ToString());
		return;
	}

	CurrentFormData = *Data;

	// アニメーションインスタンスを設定する
	AnimationComponent->SetAnimInstanceClass(CurrentFormData.AnimationInstance);

	MovementComponent->MaxWalkSpeed = CurrentFormData.WalkMaxSpeed;
	MovementComponent->BrakingDecelerationWalking = CurrentFormData.Deceleration;
	MovementComponent->MaxAcceleration = CurrentFormData.Acceleration;
}

// 能力を生成する
void AMainCharacter::ApplyAbilities()
{
	// 能力の終了時処理
	for (UAbilityBase* Ability : CurrentAbilities)
	{
		Ability->Terminate();
	}
	CurrentAbilities.Empty();

	switch (TransformState)
	{
	case ETransformState::Human:
		break;

	case ETransformState::Boar:
		break;

	case ETransformState::Rabbit:
	{
		UJumpAbility* JumpAbility = NewObject<UJumpAbility>(this);
		JumpAbility->Initialize(this, EAbilityInputType::MainAbility);
		CurrentAbilities.Add(JumpAbility);

		UDigAbility* DigAbility = NewObject<UDigAbility>(this);
		DigAbility->Initialize(this, EAbilityInputType::SubAbility);
		CurrentAbilities.Add(DigAbility);
		break;
	}

	case ETransformState::Elephant:
	{
		USuctionAbility* SuctionAbility = NewObject<USuctionAbility>(this);
		SuctionAbility->Initialize(this, EAbilityInputType::MainAbility);
		CurrentAbilities.Add(SuctionAbility);

		UShotAbility* ShotAbility = NewObject<UShotAbility>(this);
		ShotAbility->Initialize(this, EAbilityInputType::SubAbility);
		CurrentAbilities.Add(ShotAbility);
		break;
	}

	case ETransformState::Owl:
		break;

	case ETransformState::Fox:
	{
		USearchAbility* Ability = NewObject<USearchAbility>(this);
		Ability->Initialize(this, EAbilityInputType::MainAbility);
		CurrentAbilities.Add(Ability);

		UDigAbility* SubAbility = NewObject<UDigAbility>(this);
		SubAbility->Initialize(this, EAbilityInputType::SubAbility);
		CurrentAbilities.Add(SubAbility);

		UPounceAbility* PounceAbility = NewObject<UPounceAbility>(this);
		PounceAbility->Initialize(this, EAbilityInputType::SubAbility);
		CurrentAbilities.Add(PounceAbility);
		break;
	}

	}
}

// 変身状態を設定する
void AMainCharacter::SetTransformState(ETransformState NewState)
{
	if (bIsPushingStone || bDiving || bHaveWater)
		return;

	if (NewState == ETransformState::None)
		return;

	// すでに能力を使用中の場合は変身できない
	if (IsUsingAbility())
		return;

	TransformState = NewState;
	
	UE_LOG(LogTemp, Warning, TEXT("TransformState: %s"), *UEnum::GetValueAsString(TransformState));
	
	ApplyAbilities();

	// 変身後のデータを適用する
	ApplyCharacterFormData();
}

// 能力を使う時の処理
void AMainCharacter::UpdateUseAbility()
{
	if (TransformState == ETransformState::Rabbit)
	{
		if (CurrentAbilities.Num() > 0)
		{
			for (auto* Ability : CurrentAbilities)
			{
				if (Ability->GetActivateInputType() == EAbilityInputType::MainAbility)
				{
					
					Ability->Activate();
				}
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Rabbit has no abilities!"));
		}
	}
	else if (TransformState == ETransformState::Boar)
	{
		UseAbilityCheck();
	}
	else if (TransformState == ETransformState::Elephant)
	{
		if (UseAbilityCheck())
		{
			if (CurrentAbilities.Num() > 0)
			{
				for (auto* Ability : CurrentAbilities)
				{
					if (Ability->GetActivateInputType() == EAbilityInputType::MainAbility)
					{
						Ability->Activate();
					}
				}
			}
		}
	}
	else if(TransformState == ETransformState::Fox)
	{
		if(CurrentAbilities.Num() > 0)
		{
			for (auto* Ability : CurrentAbilities)
			{
				if (Ability->GetActivateInputType() == EAbilityInputType::MainAbility)
				{
					Ability->Activate();
				}
			}
		}
	}

	if (!bIsPushingStone) {
		//デバッグ確認用
		UE_LOG(LogTemp, Warning, TEXT("PLAYER not Ablity"));
		return;
	}

	m_bUesingAbility = !m_bUesingAbility;
}

// 第二能力を使用時の処理
void AMainCharacter::UseSubAbility()
{
	if (CurrentAbilities.Num() == 0)
		return;

	for (auto* Ability : CurrentAbilities)
	{
		if (Ability->GetActivateInputType() == EAbilityInputType::SubAbility)
		{
			Ability->Activate();
		}
	}
}

// 能力が使用できるかチェック
bool AMainCharacter::UseAbilityCheck()
{

	bool Check = false;
	USkeletalMeshComponent* pMeshComp = GetMesh();
	if (pMeshComp != NULL)
	{
		ForwardVector = GetForwardVector();

		//レイを飛ばす
		//レイの始点はActorの位置
		FVector Start = GetActorLocation();
		//レイの終点はActorから前方向の一定距離
		FVector End = GetActorLocation() + ForwardVector * 70.f;

		//デバッグ確認用のラインを描画
		// DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 5.0f);

		//コリジョン判定で無視する項目を指定（今回はこのActor自分自身。thisポインタで指定）
		FCollisionQueryParams CollisionParams;
		CollisionParams.AddIgnoredActor(this);

		//ヒットした（＝コリジョン判定を受けた）オブジェクトを格納する変数
		FHitResult OutHit;

		//レイを飛ばし、全てのオブジェクトに対してコリジョン判定を行う
		//isHitは、ヒットした場合にtrueになる
		bool isHit = GetWorld()->LineTraceSingleByChannel(OutHit, Start, End,
			ECC_WorldStatic, CollisionParams);
		//ヒットするオブジェクトがある場合
		if (isHit)
		{
			//今ヒットしたActorが、持ち上げられるオブジェクトActorの場合
			if (OutHit.GetActor()->ActorHasTag("Gimmick"))
			{
				UBoxComponent* HitBoxComp = Cast<UBoxComponent>(OutHit.GetComponent());

				if (HitBoxComp)
				{
					AGimmickBase* pLiftObject = Cast<AGimmickBase>(OutHit.GetActor());
					Check = pLiftObject->IsAnimalcheck(TransformState);
					if (Check)
					{
						OutHit.GetActor()->ActorHasTag("Gimmick");
						pLiftObject->Gimmick();
					}
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("Not find"));
				}
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("not gimmick"));
			}

		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Rabbut not Ablity"));
		}


	}
	return Check;
}

// 象のアビリティ使用時の処理
void AMainCharacter::UpdateElephantUbility(float Deltatime)
{
	if (!bDive)return;

	if(!bDiveset)Diving();
	
	Alpha += Deltatime;

	float T = FMath::Clamp(Alpha, 0.0f, 1.0f);

	FVector NewLoaction = FMath::Lerp(StartDive, EndDive, T);

	if (T == 1.f)
	{
		Alpha = 0.f;
		bDive = false;
		bDiveset = false;
		if (!bDiving)bDiving = true;
		else bDiving = false;
	}
	SetActorLocation(NewLoaction);
}

// 潜水時の処理
void AMainCharacter::Diving()
{
	ForwardVector = GetForwardVector();
	// 現在位置を指定
	StartDive = GetActorLocation();
	// 現在位置とスプライトサイズと方向ベクトルを計算し着地点を計算
	EndDive = StartDive + 16.f * ForwardVector;
	bDiveset = true;
}

// プレイヤーの向きに対応する方向ベクトルを取得する
FVector AMainCharacter::GetForwardVector()
{
	FVector vector(0, 0, 0);
	switch (PlayerDirection)
	{
	case EPlayerDirection::Up:
		vector = FVector(0, -1, 0);
		break;
	case EPlayerDirection::Down:
		vector = FVector(0, 1, 0);
		break;
	case EPlayerDirection::Right:
		vector = FVector(1, 0, 0);
		break;
	case EPlayerDirection::Left:
		vector = FVector(-1, 0, 0);
		break;
	}

	return vector;
}

// ルームリセット時呼び出されるメソッド
void AMainCharacter::OnRoomReset(const FString& Message)
{
	// 各ステータスの初期化
	InitPlayerStatus();

	// 変身データを更新する
	ApplyCharacterFormData();
}

// 動物に変身するイベントを受けった時の処理
void AMainCharacter::OnTransformAnimal(const FString& Message)
{
	const UEnum* EnumPtr = StaticEnum<ETransformState>();

	if (!EnumPtr)
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("OnTransformAnimal !EnumPtr")
		);
		return;
	}

	const int64 EnumInt = EnumPtr->GetValueByNameString(Message);

	if (EnumInt == INDEX_NONE)
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("OnTransformAnimal INDEX_NONE")
		);

		return;
	}

	SetTransformState(static_cast<ETransformState>(EnumInt));
}

// ダッシュ使用時の処理
void AMainCharacter::UpdateUseDash()
{
	if (!bDashing)
	{
		// データを取得する
		UE_LOG(LogTemp, Warning, TEXT("DashMaxSpeed"));
		MovementComponent->MaxWalkSpeed = CurrentFormData.DashMaxSpeed;
		MaxSpeed = CurrentFormData.DashMaxSpeed;
	}

	// イノシシなのか判定
	if (TransformState == ETransformState::Boar) 
	{ 
		bDashing = true; 
	}
}

// ダッシュ中の処理
void AMainCharacter::UpdateDash(float Deltatime)
{
	if (bDashing)
	{
		// 動いていなかったらダッシュを解除する
		if (CurrentPlayerState != EPlayerState::Move) { bDashing = false; }
		CurrentSpeed = GetVelocity().Size2D();

		if (bintovergrownPath)
		{
			UpdatePath(Movementvector);
		}

		// ダッシュゲージが100%になるまで計算
		if (DashGauge <= 100.f)
		{
			DashGauge = (CurrentSpeed / MaxSpeed) * 100.f;
			UE_LOG(LogTemp, Warning, TEXT("Floatの値: %f"), DashGauge);

		}
		// 50%を超えたら突撃中にする
		if (DashGauge > ChargeThreshold)
		{
			bChargeing = true;
			UpdateCharge();
			UE_LOG(LogTemp, Warning, TEXT("ChargeThreshold"));
		}
	}
	else
	{
		// ダッシュ状態ではないとき初期化
		CurrentSpeed = 0.f;
		MaxSpeed = 0.f;
		DashGauge = 0.f;
		bChargeing = false;
		
		MovementComponent->MaxWalkSpeed = CurrentFormData.WalkMaxSpeed;
	}
}

// 突撃中の処理
void AMainCharacter::UpdateCharge()
{
	if (bChargeing)
	{
		UseAbilityCheck();
	}
}

// ダッシュ中の処理
void AMainCharacter::UpdatePath(const FVector2f& MovementVector)
{
	FVector2f Speed = MovementVector;

	if (MovementVector.X != 0.0f)
	{
		if (MovementComponent->Velocity.Y != 0.0f)
		{
			AddMovementInput(FVector(1, 0, 0), Speed.X);
		}
		AddMovementInput(FVector(1, 0, 0), MovementVector.X);
	}
	else if (MovementVector.Y != 0.0f)
	{
		if (MovementComponent->Velocity.X != 0.0f)
		{
			AddMovementInput(FVector(1, 0, 0), Speed.Y);
		}

		// キャラクターの前方向に移動する
		AddMovementInput(FVector(0, -1, 0), MovementVector.Y);
	}

}

// 移動制限を設定する
void AMainCharacter::SetMovementConstraint(const FVector2f& NewConstraint)
{
	MovementConstraint = FVector(NewConstraint.X, NewConstraint.Y, 0.0f);
}

// 能力を使用しているかどうか
bool AMainCharacter::IsUsingAbility()
{
	if (CurrentAbilities.Num() > 0)
	{
		for (auto* Ability : CurrentAbilities)
		{
			if (Ability->IsActivating())
			{
				return true;
			}
		}
	}

	return false;
}

// 指定した能力タイプを使用しているかどうか
bool AMainCharacter::IsUsingAbilityWithType(EAbilityType TargetAbilityType)
{
	for (auto* Ability : CurrentAbilities)
	{
		if (Ability->GetAbilityType() == TargetAbilityType && Ability->IsActivating())
		{
			return true;
		}
	}

	return false;
}

void AMainCharacter::SetOvergrownPathvector(FVector2f movementvector)
{
	if (Movementvector.X < movementvector.X)
	{
		Movementvector.X = movementvector.X;
	}
	if (Movementvector.Y < movementvector.Y)
	{
		Movementvector.Y = movementvector.Y;
	}
}

// 利用できるスプライトコンポネントを取得する
UPaperSpriteComponent* AMainCharacter::GetAbilitySpriteComponent()
{
	for (FAbilitySpritePair& Pair : AbilitySpritePairs)
	{
		if (Pair.bIsInUse)
		{
			continue;
		}

		Pair.bIsInUse = true;
		return Pair.SpriteComponent;
	}

	return nullptr;
}

// 利用しているスプライトコンポネントを解放する
void AMainCharacter::ResetAbilitySpriteComponent(UPaperSpriteComponent* ResetTarget)
{
	for (FAbilitySpritePair& Pair : AbilitySpritePairs)
	{
		if (Pair.SpriteComponent == ResetTarget)
		{
			ResetTarget->SetVisibility(false);
			Pair.bIsInUse = false;
			return;
		}
	}
}

// 名前に対応するスプライトを取得する
UPaperSprite* AMainCharacter::GetSprite(const FString& SpriteName)
{
	return SpriteMap.FindRef(SpriteName);
}

// 衝突開始時呼び出される
void AMainCharacter::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor->ActorHasTag("Gimmick"))
		return;

	if (AGimmickBase* Gimmick = Cast<AGimmickBase>(OtherActor))
	{
		Gimmicks.Add(Gimmick);
	}
}

// 衝突終了時呼び出される
void AMainCharacter::OnOverlapEnd(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	if (!OtherActor->ActorHasTag("Gimmick"))
		return;

	if (AGimmickBase* Gimmick = Cast<AGimmickBase>(OtherActor))
	{
		Gimmicks.Remove(Gimmick);
	}
}

// 衝突開始時呼び出される
void AMainCharacter::OnSearchOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor->ActorHasTag("Gimmick"))
		return;

	if (CurrentAbilities.Num() == 0)
		return;

	for (auto* Ability : CurrentAbilities)
	{
		if (!Ability)
			continue;

		if (Ability->GetAbilityType() == EAbilityType::Pounce)
		{
			auto* PounceAbility = static_cast<UPounceAbility*>(Ability);
			if (auto* GroundObject = Cast<AGroundObject>(OtherActor))
			{
				PounceAbility->AddFoundObject(GroundObject);
			}
		}
	}
}

// 衝突終了時呼び出される
void AMainCharacter::OnSearchOverlapEnd(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	if (!OtherActor->ActorHasTag("Gimmick"))
		return;

	if (CurrentAbilities.Num() == 0)
		return;

	for (auto* Ability : CurrentAbilities)
	{
		if (!Ability)
			continue;

		if (Ability->GetAbilityType() == EAbilityType::Pounce)
		{
			auto* PounceAbility = static_cast<UPounceAbility*>(Ability);
			if (auto* GroundObject = Cast<AGroundObject>(OtherActor))
			{
				PounceAbility->RemoveFoundObject(GroundObject);
			}
		}
	}
}

// 衝突開始時呼び出される
void AMainCharacter::OnWaterOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor->ActorHasTag("Gimmick"))
		return;

	if (CurrentAbilities.Num() == 0)
		return;

	for (auto* Ability : CurrentAbilities)
	{
		if (!Ability)
			continue;

		if (AGimmickBase* pLiftObject = Cast<AGimmickBase>(OtherActor))
		{
			float Check = pLiftObject->IsAbliltycheck(Ability->GetAbilityType());
			if (Check)
			{
				pLiftObject->Gimmick();
			}
		}
	}
}