//-----------------------------------------------------------------------------//
//
// @File：LightAttack.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/16
//
// 「防御」状態のアニメーションを行うクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"Abe/Character/Character.h"
#include "Abe/Move/Move.h"
#include"Animation/Animation.h"
#include"Abe/Player/Player.h"
#include"Abe/Enemy/Enemy.h"

class LightAttack : public Move
{
public:
	//コンストラクタ
	LightAttack(Character* character, const std::wstring& animPath);
	//デストラクタ
	~LightAttack();
	//初期化関数
	 void Initialize(GameContext& gameContext);
	 //状態開始時の初期化関数
	 void OnEnter();
	//更新関数
	 void Update(GameContext& gameContext, float elapsedTime);
	//描画関数
	 void Render(GameContext& gameContext,DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection);
	 
	 //当たり判定を更新する関数
	 void UpdateCollision();
public:

	//位置を取得する関数
	const DirectX::SimpleMath::Vector3& GetPosition() { return m_position; }
	//位置を設定する関数
	const void SetPosition(const DirectX::SimpleMath::Vector3 position);

	//速度を取得する関数
	const DirectX::SimpleMath::Vector3& GetVelocity() { return m_velocity; }
	//速度を設定する関数
	const void SetVelocity(const DirectX::SimpleMath::Vector3 velocity);

	//位置を取得する関数
	const DirectX::SimpleMath::Vector3& GetScale() { return m_scale; }
	//位置を設定する関数
	const void SetScale(const DirectX::SimpleMath::Vector3 scale);

	//右手のボーンの取得
	uint32_t GetRightHandBone()const { return m_rightHandBone; }
	
private:
	// === キャラクターのパラメーター ===
	//ワールド行列
	DirectX::SimpleMath::Matrix m_world;
	//キャラクターの位置
	DirectX::SimpleMath::Vector3 m_position;
	//キャラクターの移動
	DirectX::SimpleMath::Vector3 m_velocity;
	//キャラクターの大きさ
	DirectX::SimpleMath::Vector3 m_scale;
	//クォータニオン
	DirectX::SimpleMath::Quaternion m_quaternion;
	//回転速度
	float m_rotationSpeed;

	//コンボにつなげるリクエスト
	bool m_combRequest;
	//コンボ入力を受け付ける時間帯かどうか
	bool m_canAcceptCombo;

	// === キャラクターのモデル関連 ===
	//骨の数
	size_t m_boneCount;
	//キャラクター
	Character* m_character;
	//キャラクターのモデル
	DirectX::Model* m_characterModel;
	//右手のボーン番号
	uint32_t m_rightHandBone;
	//モデルのボーン
	DirectX::ModelBone::TransformArray m_drawBone;
	//SDKMESHのアニメーション
	std::unique_ptr<DX::AnimationSDKMESH> m_animation;
	//アニメーションのパス
	const std::wstring m_animPath;
};