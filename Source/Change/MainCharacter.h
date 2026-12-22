// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "EPlayerState.h"			// プレイヤーの状態
#include "EPlayerDirection.h"		// プレイヤーの向き
#include "ETransformState.h"		// 変身時の状態
#include "Gimmick/GimmickBase.h"

#include "Change/Data/AnimalFormData.h"
#include "MainCharacter.generated.h"

// アニメション関連クラス
class UPaperZDAnimInstance;
class UPaperZDAnimationComponent;
class UPaperSpriteComponent;
class UPaperSprite;

class USphereComponent;
class UCapsuleComponent;
class UAbilityBase;

USTRUCT(BlueprintType)
struct FAbilitySpritePair
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UPaperSpriteComponent> SpriteComponent;

	UPROPERTY()
	bool bIsInUse = false;
};

UCLASS()
class CHANGE_API AMainCharacter : public ACharacter
{
	GENERATED_BODY()

	friend class UAbilityBase;

public:
	// コンストラクタ
	AMainCharacter();
	// デストラクター
	~AMainCharacter();

protected:
	// ゲーム開始時の処理
	virtual void BeginPlay() override;

public:
	// 毎フレーム呼ばれる処理
	virtual void Tick(float DeltaTime) override;

	// 入力コンポネントとメソッドのバインド
	virtual void SetupPlayerInputComponent(class UInputComponent* _playerInputComponent) override;
	// プレイヤーの移動処理
	void UpdateMovement(const FVector2f& MovementVector);

	// プレイヤーの向きを更新する
	void UpdateDirection(const FVector2f& MovementVector);

	// 能力を使用時の処理
	void UpdateUseAbility();

	// 第二能力を使用時の処理
	void UseSubAbility();

	// 能力が使用できるかチェック
	bool UseAbilityCheck();

	// 象のアビリティ使用の処理
	void UpdateElephantUbility(float Deltatime);

	// 変身状態を設定する
	void SetTransformState(ETransformState NewState);

	// 潜水時の処理
	void Diving();

	// ダッシュ使用時の処理
	void UpdateUseDash();

	// ダッシュ中の処理
	void UpdateDash(float Deltatime);

	// ダッシュ中の処理
	void UpdatePath(const FVector2f& MovementVector);

	// 突撃中の処理
	void UpdateCharge();

	// 利用できる能力スプライトコンポネントを取得する
	UPaperSpriteComponent* GetAbilitySpriteComponent();

	// 利用しているスプライトコンポネントを解放する
	void ResetAbilitySpriteComponent(UPaperSpriteComponent* ResetTarget);

	// 名前に対応するスプライトを取得する
	UPaperSprite* GetSprite(const FString& SpriteName);
public:
	// アニメションをコントロールするコンポネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UPaperZDAnimationComponent> AnimationComponent;

	// 変身データを管理するデータテーブル
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Data")
	TObjectPtr<UDataTable> AnimalFormDataTable;

	// プレイヤーの状態
	UPROPERTY(BlueprintReadOnly)
	EPlayerState CurrentPlayerState;

	// プレイヤーの向き
	UPROPERTY(BlueprintReadOnly)
	EPlayerDirection PlayerDirection;

	// 変身時の状態
	UPROPERTY(BlueprintReadOnly)
	ETransformState TransformState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	TObjectPtr<USphereComponent> SearchCollider;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	TObjectPtr<USphereComponent> WaterCollider;

	// スプライトを保存・取得するためのマップ
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<FString,TObjectPtr<UPaperSprite>> SpriteMap;

	// 能力を表現するためのスプライトを保存するペア
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	TArray<FAbilitySpritePair> AbilitySpritePairs;
private:
	// 
	UPROPERTY()
	TArray<UAbilityBase*> CurrentAbilities;

	// 
	TArray<AGimmickBase*> Gimmicks;
private:
	

private:
	// 衝突開始時呼び出される
	UFUNCTION()
	virtual void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// 衝突終了時呼び出される
	UFUNCTION()
	virtual void OnOverlapEnd(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

	// 衝突開始時呼び出される
	UFUNCTION()
	virtual void OnSearchOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// 衝突終了時呼び出される
	UFUNCTION()
	virtual void OnSearchOverlapEnd(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

	// 衝突開始時呼び出される
	UFUNCTION()
	virtual void OnWaterOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

private:
	// 移動処理を行うためのコンポーネント
	TObjectPtr<UCharacterMovementComponent> MovementComponent;
	UPROPERTY()
	AGimmickBase* m_pLiftObject;					//持ち上げているオブジェクト情報
	UPROPERTY()
	float Alpha;
	UPROPERTY(EditAnywhere, Category = "Jump")
	float JumpDistance = 100.f;
public:
	// 現在の変身状態を返す
	ETransformState GetTransformState() { return TransformState; }

	// 現在の変身状態を返す
	EPlayerState GetPlayertate() { return CurrentPlayerState; }

	// 移動制限を設定する
	void SetMovementConstraint(const FVector2f& NewConstraint);

	void SetPushingStone(bool b_flg) { bIsPushingStone = b_flg; }

	bool GetIsUesAbility() { return m_bUesingAbility; }

	void SetMove(bool _floa) {
		_floa = StopMove;
		UE_LOG(LogTemp, Warning, TEXT("Stop"));
	}
	bool GetMove() { return StopMove; }

	// 突撃中の処理
	bool GetbChargeing() { return bDashing; }

	// 潜水中か
	bool GetbDaving() { return bDiving; }

	// 能力を使用しているかどうか
	bool IsUsingAbility();

	// 指定した能力タイプを使用しているかどうか
	bool IsUsingAbilityWithType(EAbilityType TargetAbilityType);

	// 荒地に入ってるか？
	void SetintoOvergrownPath(bool intoOvergrownPath)
	{
		bintovergrownPath = intoOvergrownPath;
	}

	// ダイブ中を設定
	void SetDive(bool bdive) { 
		bDive = bdive;
	}

	void SetDiving(bool bdiving) {
		bDiving = bdiving;
	}

	void SetHaveWater(bool bhavewater)
	{
		bHaveWater = bhavewater;
	}

	bool GetHaveWater() { return bHaveWater; }

	void SetOvergrownPathvector(FVector2f movementvector);

	void SetPlayerState(EPlayerState playerstate) { 
		CurrentPlayerState = playerstate;
	}

	// プレイヤーの向きに対応する方向ベクトルを取得する
	FVector GetForwardVector();

	// 今操作できるギミックを取得する
	TArray<AGimmickBase*> GetGimmicks() { return Gimmicks; }
private:

	// プレイヤー状態を更新する
	void UpdatePlayerState();

	// 各プレイヤーステータスの初期化
	void InitPlayerStatus();

	// 変身データを適用する
	void ApplyCharacterFormData();
	// 能力を生成する
	void ApplyAbilities();

	// ルームリセット時呼び出されるメソッド
	void OnRoomReset(const FString& Message);

	// 動物に変身するイベントを受けった時の処理
	void OnTransformAnimal(const FString& Message);
private:
	//アビリティ使用状態フラグ

	bool m_bUesingAbility;
	bool bIsPushingStone;
	bool StopMove;

	// 移動制限
	FVector MovementConstraint;

	// 現在の変身状態のデータ
	FAnimalFormData CurrentFormData;

	FVector ForwardVector;

private:
	// 能力使用に関係する諸々
	// 猪関連
	float DashGauge;		// ダッシュゲージ
	bool bDashing;			// ダッシュ中か？
	float DashTime;			// ダッシュ時間
	float CurrentSpeed;		// 現在の速度
	float MaxSpeed;			// 最高速度
	bool bChargeing;		// 突撃中か？
	UPROPERTY()
	float ChargeThreshold;	// 突撃に入る閾値
	bool bintovergrownPath;	// 荒地に入ってるか？
	FVector2f Movementvector;

	// 象関連
	bool bDive;			// 潜り中か？
	bool bDiving;
	bool bDiveset;
	bool bHaveWater;
	FVector StartDive;
	FVector EndDive;
};
