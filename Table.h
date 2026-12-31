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
#include "Abe/GameContext.h"

class Table
{
public:

	//コンストラクタ
	Table();

	//デストラクタ
	~Table();

	//初期化関数
	void Initialize(GameContext& gameContext);

	//更新関数
	void Update(float elapsedTime);

	//描画関数
	void Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection);

	//バウンディングボックスを取得する関数
	const DirectX::BoundingBox& GetBoundingBox()const { return m_boundingBox; }

private:

	//ワールド行列
	DirectX::SimpleMath::Matrix m_world;

	//位置
	DirectX::SimpleMath::Vector3 m_position;

	//大きさ
	DirectX::SimpleMath::Vector3 m_scale;

	//モデル
	std::unique_ptr<DirectX::Model>m_model;

	//バウンディングボックス
	DirectX::BoundingBox m_boundingBox;
};

