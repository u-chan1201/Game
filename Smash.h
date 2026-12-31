//-----------------------------------------------------------------------------//
//
// @File：Smash.h
// 
// @Name：阿部佑竜
//
// @Date：2026/8/01
//
// 「蹴る」状態のアニメーションを行うクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include "Abe/Move/Move.h"
#include"Animation/Animation.h"
#include"Abe/Character/Character.h"
#include"Abe/Player/Player.h"
#include"Abe/Enemy/Enemy.h"

class Smash : public Move
{
public:
	//コンストラクタ
	Smash(Character* character, const std::wstring& animPath);
	//デストラクタ
	~Smash();
	//初期化関数
	 void Initialize(GameContext& gameContext);
	 //状態開始時の初期化
	 void OnEnter();
	//更新関数
	 void Update(GameContext& gameContext, float elapsedTime);
	//描画関数
	 void Render(GameContext& gameContext,DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection);

	 //当たり判定を更新する処理
	 void UpdateCollision();
public:
	//位置を取得する関数
	const DirectX::SimpleMath::Vector3& GetPosition() { return m_position; }
	//位置を設定する関数
	const void SetPosition(const DirectX::SimpleMath::Vector3 position);

	//大きさを取得する関数
	const DirectX::SimpleMath::Vector3& GetScale() { return m_scale; }
	//大きさを設定する関数
	const void SetScale(const DirectX::SimpleMath::Vector3 scale);
private:
	//ワールド行列
	DirectX::SimpleMath::Matrix m_world;
	//キャラクターの位置
	DirectX::SimpleMath::Vector3 m_position;
	//キャラクターの大きさ
	DirectX::SimpleMath::Vector3 m_scale;
	//クォータニオン
	DirectX::SimpleMath::Quaternion m_quaternion;
	//回転速度
	float m_rotationSpeed;

	// === キャラクターのモデル関連 ===
	//骨の数
	size_t m_boneCount;
	//左手ボーンインデックス
	uint32_t m_rightLegBone;
	//キャラクター
	Character* m_character;
	//キャラクターのモデル
	DirectX::Model* m_characterModel;
	//モデルのボーン
	DirectX::ModelBone::TransformArray m_drawBone;
	//SDKMESHのアニメーション
	std::unique_ptr<DX::AnimationSDKMESH> m_animation;
	//アニメーションのパス
	const std::wstring m_animPath;
};