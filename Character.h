//-----------------------------------------------------------------------------//
//
// @File：Character.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/15
//
// キャラクターの親クラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include "Abe/GameContext.h"
#include "Abe/Observer/IStateObserver.h"
#include "Abe/Move/Move.h"

class TPSCamera;
class SphereCollision;
class AABBCollision;

//すべてのキャラクターの親クラス
class Character : public IStateObserver
{
public:
	//キャラクターの状態を取得する関数
	Move* GetState() { return m_currentState; }
	//キャラクターの状態を設定する関数
	void SetState(Move* characterState) { m_currentState = characterState; }
	//キャラクターの状態を変更する関数
	virtual void ChangeState(Move* nextMove) {
		//現在の状態が同じなら変更しない
		if (m_currentState == nextMove) return;
		//次の状態に変更する
		m_currentState = nextMove;
		//状態開始処理を呼び出す
		if (m_currentState) m_currentState->OnEnter(); 
	};

	//プレイヤーのワールド行列を取得する関数
	DirectX::SimpleMath::Matrix& GetWorld() { return m_world; }

	//カメラの設定
	void SetCamera(TPSCamera* tpsCamera) { m_tpsCamera = tpsCamera; }
	//カメラを取得
	TPSCamera* GetCamera() const { return m_tpsCamera; }
	//横回転を取得する関数
	float GetYaw() const { return m_yaw; }
	//横回転の設定
	void SetYaw(float yaw) { m_yaw = yaw; }

	//キャラクターの「走る」状態の取得
	Move* GetRunningState() { return m_characterRunning.get(); }
	//キャラクターの「待機」状態の取得
	Move* GetIdlingState()  { return m_characterIdling.get(); }
	//キャラクターの「ガード」状態の取得
	Move* GetBlockingState(){ return m_characterBlocking.get(); }
	//キャラクターの「後ろへ歩く」状態の取得
	Move* GetBackWalking()  { return m_characterBackWalking.get(); }
	//キャラクターの「右へ歩く」状態の取得
	Move* GetRightWalking() { return m_characterRightWalking.get(); }
	//キャラクターの「左へ歩く」状態の取得
	Move* GetLeftWalking()  { return m_characterLeftWalking.get(); }
	//キャラクターの「殴る」状態の取得
	Move* GetLightAttack()        { return m_characterLightAttack.get(); }
	//キャラクターの「殴る２」状態の取得
	Move* GetLightAttack2()       { return m_characterLightAttack2.get(); }
	//キャラクターの「蹴る」状態の取得
	Move* GetSmash()         { return m_characterSmash.get(); }
	//キャラクターの「ガード不能攻撃」状態の取得
	Move* GetHeavyAttack()         { return m_characterHeavyAttack.get(); }
	//キャラクターの「立ち上がる」状態の取得
	Move* GetStundUp() { return m_characterStundUp.get(); }
	//キャラクターの「倒れる」状態の取得
	Move* GetDown()         { return m_characterDown.get(); }
	//キャラクターの「後ろに避ける」状態の取得
	Move* GetBackStep()         { return m_characterBackStep.get(); }
	//キャラクターの「攻撃が当たったとき」状態の取得
	Move* GetHitReaction()     { return m_characterHitReaction.get(); }
	//キャラクターの「横から攻撃が当たったとき」状態の取得
	Move* GetSideHitReaction()     { return m_characterSideHitReaction.get(); }
	//キャラクターの「パリィ」状態を取得
	Move* GetParry()     { return m_characterParry.get(); }
	//キャラクターの「パリィされた」状態を取得
	Move* GetParryReaction()     { return m_characterParryReaction.get(); }

	//当たり判定用の取得する関数
	AABBCollision* GetBodyCollision() { return m_bodyCollision.get(); }
	//球の攻撃判定関数
	SphereCollision* GetAttackCollision(size_t index) { return m_attackCollision[index].get(); }

	//複数の攻撃の判定を取得する関数
	const std::vector<std::unique_ptr<SphereCollision>>& GetAttackCollisions()const { return m_attackCollision; }
public:
	//位置を取得する関数
	 DirectX::SimpleMath::Vector3& GetPosition() { return m_position; }
	//位置を設定する関数
	 void SetPosition(const DirectX::SimpleMath::Vector3 position) { m_position = position; }

	//速度を取得する関数
	 DirectX::SimpleMath::Vector3& GetVelocity() { return m_velocity; }
	//速度を設定する関数
	 void SetVelocity(const DirectX::SimpleMath::Vector3 velocity) { m_velocity = velocity; }
	
	//回転を取得する関数
	 DirectX::SimpleMath::Quaternion& GetRotation() { return m_rotation; }
	//回転を設定する関数
	 void SetRotation(const DirectX::SimpleMath::Quaternion rotation) { m_rotation = rotation; }

	//大きさを取得する関数
	 float GetScale()const { return m_scale; }

	//モデルを取得する関数
	DirectX::Model* GetModel() { return m_characterModel.get(); }

	const std::wstring& GetModelDirectory()const { return m_modelDirectory; }

	const std::wstring& GetAnimPrefix()const { return m_animPrefix; }

	void SetAnimPrefix(const std::wstring& prefix) { m_animPrefix = prefix; }

	//エフェクトファクトリーを取得する関数
	DirectX::EffectFactory* GetEffectFactory() { return m_effectFactory.get(); }

	//コモンステートを取得する関数
	DirectX::CommonStates* GetCommonStates() { return m_states.get(); }

	//最大体力を取得する関数
	int GetMaxHp() { return m_maxHp; }
	//体力を取得する関数
	int GetHp() { return m_hp; }
	//体力の割合を取得する関数
	float GetHpRatio()const{
		if (m_maxHp <= 0)return 0.0f;
		
		return static_cast<float>(m_hp) / static_cast<float>(m_maxHp);
	}

	//スタミナの取得
	int GetStamina() { return m_stamina; }
	//最大スタミナの取得
	int GetMaxStamina() { return m_maxStamina; }
	//スタミナを消費する関数
	bool UseStamina(int stamina);
	//スタミナを回復する関数
	void RecoverStamina(int stamina);
	//スタミナ切れかどうか
	bool IsExhausted()const { return m_isExhausted; }
	//スタミナが削られる関数
	void DrainStamina(int stamina);
	//スタミナを毎フレーム回復する関数
	void UpdateStamina(float elapsedTime);
	//攻撃できるスタミナがあるかどうかの関数
	bool CanAttack(int stamina)const{
		return m_stamina >= stamina;
	}
	//スタミナの割合を取得する関数
	float GetStaminaRatio()const{
		if (m_maxStamina <= 0)return 0.0f;

		return static_cast<float>(m_stamina) / static_cast<float>(m_maxStamina);
	}
public:
	//コンストラクタ
	Character(DirectX::SimpleMath::Vector3 position,
		 const float& speed,
		 const float& scale,
		 const int& maxHp,
		 const int& hp,
		 const int& maxStamina,
		 const int& stamina,
		 const std::wstring& modelDirectory);
	//デストラクタ
	~Character();
	//初期化関数
	virtual void Initialize(GameContext& gameContext) = 0;
	//更新関数
	virtual void Update(GameContext& gameContext, float elapsedTime) = 0;
	//描画関数
	virtual void Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection) = 0;
public:
	//状態を初期化する関数
	void InitializeState(GameContext& gameContext);
	//状態を更新する関数
	void UpdateState(GameContext& gameContext, float elapsedTime);
	//状態を描画する関数
	void RenderState(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection);

	//ダメージを受ける関数
	void TakeDamage(int damage);
	//死亡判定
	bool IsDead()const { return m_hp <= 0; }
private:
	//キャラクターの状態
	Move* m_currentState;

	//TPSカメラ
	TPSCamera* m_tpsCamera;

	// ワールド行列
	DirectX::SimpleMath::Matrix m_world;
	//キャラクターの位置
	DirectX::SimpleMath::Vector3 m_position;
	//キャラクターの移動
	DirectX::SimpleMath::Vector3 m_velocity;

	//クォータニオン
	DirectX::SimpleMath::Quaternion m_rotation;

	//ボーン配列
	DirectX::ModelBone::TransformArray m_drawBone;

	//回転速度
	float m_rotationSpeed;

	//キャラクターの大きさ
	float m_scale;

	//横回転
	float m_yaw;

	//最大体力
	int m_maxHp;
	//体力
	int m_hp;

	//最大スタミナ
	int m_maxStamina;
	//スタミナ
	int m_stamina;
	//スタミナが切れかどうか
	bool m_isExhausted;
	//スタミナを減らしてから回復が始まる時間
	float m_staminaDelayTimer;
	//回復の小数点以下
	float m_staminaRemainder;
private:
	//スタミナを減らす関数
	void LoseStamina(int stamina);
private:
	//キャラクターのモデル
	std::unique_ptr<DirectX::Model> m_characterModel;

	std::wstring m_modelDirectory;
	std::wstring m_animPrefix;

	//エフェクトファクトリー
	std::unique_ptr<DirectX::EffectFactory> m_effectFactory;

	//コモンステート
	std::unique_ptr<DirectX::CommonStates> m_states;

	//キャラクターの「走る」状態
	std::unique_ptr<Move> m_characterRunning;
	//キャラクターの「待機」状態
	std::unique_ptr<Move> m_characterIdling;
	//キャラクターの「防御」状態
	std::unique_ptr<Move> m_characterBlocking;
	//キャラクターの「後ろ歩き」状態
	std::unique_ptr<Move> m_characterBackWalking;
	//キャラクターの「右歩き」状態
	std::unique_ptr<Move> m_characterRightWalking;
	//キャラクターの「左歩き」状態
	std::unique_ptr<Move> m_characterLeftWalking;
	//キャラクターの「パンチ」状態
	std::unique_ptr<Move> m_characterLightAttack;
	//キャラクターの「パンチ2」状態
	std::unique_ptr<Move> m_characterLightAttack2;
	//キャラクターの「蹴る」状態
	std::unique_ptr<Move> m_characterSmash;
	//キャラクターの「ガード不能攻撃」状態
	std::unique_ptr<Move> m_characterHeavyAttack;
	//キャラクターの「立ち上がる」状態
	std::unique_ptr<Move> m_characterStundUp;
	//キャラクターの「倒れる」状態
	std::unique_ptr<Move> m_characterDown;
	//キャラクターの「後ろに避ける」状態
	std::unique_ptr<Move> m_characterBackStep;
	//キャラクターの「攻撃を受けた」状態
	std::unique_ptr<Move> m_characterHitReaction;
	//キャラクターの「横から攻撃を受けた」状態
	std::unique_ptr<Move> m_characterSideHitReaction;
	//キャラクターの「パリィ」状態
	std::unique_ptr<Move> m_characterParry;
	//キャラクターの「パリィされた」状態
	std::unique_ptr<Move> m_characterParryReaction;

	//胴体の当たり判定
	std::unique_ptr<AABBCollision> m_bodyCollision;
	//攻撃する手足
	std::vector<std::unique_ptr<SphereCollision>>m_attackCollision;

	//ボーン計算用の行列バッファ
	DirectX::ModelBone::TransformArray m_boneTransforms;
	DirectX::ModelBone::TransformArray m_worldTransforms;
};