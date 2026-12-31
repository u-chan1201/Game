//-----------------------------------------------------------------------------//
//
// @File：Enemy.h
// 
// @Name：阿部佑竜
//
// @Date：2026/8/29
//
// 机オブジェクトのクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include<array>
#include "Abe/GameContext.h"

class Wall
{
public:

	//コンストラクタ
	Wall();

	//デストラクタ
	~Wall();

	//初期化関数
	void Initialize(GameContext& gameContext);

	//更新関数
	void Update(float elapsedTime);

	//描画関数
	void Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection);

	//壁の当たり判定を取得する関数
	const std::array<DirectX::BoundingBox, 4>& GetBoundingBox() const { return m_wallBoxes; }

private:

	//ワールド行列
	DirectX::SimpleMath::Matrix m_world;

	//位置
	DirectX::SimpleMath::Vector3 m_position;

	//大きさ
	DirectX::SimpleMath::Vector3 m_scale;

	//モデル
	std::unique_ptr<DirectX::Model>m_model;

	//箱の当たり判定
	std::array<DirectX::BoundingBox,4> m_wallBoxes;
};

