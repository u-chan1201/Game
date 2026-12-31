//-----------------------------------------------------------------------------//
//
// @File：Blocking.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/16
//
// 「防御」状態のアニメーションを行うクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include "Abe/Move/Move.h"
#include"Animation/Animation.h"
#include"Abe/Character/Character.h"
#include"Abe/Player/Player.h"
#include"Abe/Camera/TPSCamera.h"

class Blocking : public Move
{
public:
	//コンストラクタ
	Blocking(Character* character, const std::wstring& animPath);
	//デストラクタ
	~Blocking();
	//初期化関数
	 void Initialize(GameContext& gameContext);
	 //状態開始時の初期化関数
	 void OnEnter();
	//更新関数
	 void Update(GameContext& gameContext, float elapsedTime);
	//描画関数
	 void Render(GameContext& gameContext,DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection);
public:
	//位置を取得する関数
	const DirectX::SimpleMath::Vector3& GetPosition() { return m_position; }
	//位置を設定する関数
	const void SetPosition(const DirectX::SimpleMath::Vector3 position);

	//位置を取得する関数
	const DirectX::SimpleMath::Vector3& GetScale() { return m_scale; }
	//位置を設定する関数
	const void SetScale(const DirectX::SimpleMath::Vector3 scale);

	//パリィ受付可能時間の設定
	bool IsParryWindowTime();
private:
	// === プレイヤーのパラメーター ===
	//ワールド行列
	DirectX::SimpleMath::Matrix m_world;
	//プレイヤーの位置
	DirectX::SimpleMath::Vector3 m_position;
	//プレイヤーの大きさ
	DirectX::SimpleMath::Vector3 m_scale;
	//クォータニオン
	DirectX::SimpleMath::Quaternion m_quaternion;
	//回転速度
	float m_rotationSpeed;

	// === プレイヤーのモデル関連 ===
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

	//パリィの時間
	float m_parryTimer;
};