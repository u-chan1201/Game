//-----------------------------------------------------------------------------//
//
// @File：LeftWalking.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/15
//
// 「右へ歩く」状態のアニメーションを行うクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include "Abe/Move/Move.h"
#include"Animation/Animation.h"
#include"Abe/Character/Character.h"
#include"Abe/Player/Player.h"
#include"Abe/Camera/TPSCamera.h"

class LeftWalking : public Move
{
public:
	//コンストラクタ
	LeftWalking(Character* character, const std::wstring& animPath);
	//デストラクタ
	~LeftWalking();
	//初期化関数
	 void Initialize(GameContext& gameContext);
	 //状態開始時の初期化
	 void OnEnter();
	//更新関数
	 void Update(GameContext& gameContext, float elapsedTime);
	//描画関数
	 void Render(GameContext& gameContext,DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection);

	 //移動方向を決める関数
	 DirectX::SimpleMath::Vector3 GetMoveLeftWalking();
private:
	//キャラクターのパラメーター
	//ワールド行列
	DirectX::SimpleMath::Matrix m_world;
	//キャラクターの位置
	DirectX::SimpleMath::Vector3 m_position;
	//キャラクターの移動
	DirectX::SimpleMath::Vector3 m_velocity;
	//キャラクターの大きさ
	DirectX::SimpleMath::Vector3 m_scale;
	//クォータニオン
	DirectX::SimpleMath::Quaternion m_rotation;
	//回転速度
	float m_rotationSpeed;
	//速度
	float m_speed;
	
	// === キャラクターのモデル関連 ===
	//骨の数
	size_t m_boneCount;
	//キャラクター
	Character* m_character;
	//プレイヤー
	Player* m_player;

	//キャラクターのモデル
	DirectX::Model* m_characterModel;
	//モデルのボーン
	DirectX::ModelBone::TransformArray m_drawBone;
	//SDKMESHのアニメーション
	std::unique_ptr<DX::AnimationSDKMESH> m_animation;
	//アニメーションのパス
	const std::wstring m_animPath;
};