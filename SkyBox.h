//-----------------------------------------------------------------------------//
//
// @File：SkyBox.h
// 
// @Name：阿部佑竜
//
// @Date：2026/10/25
//
// 空のクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include "Abe/GameContext.h"

class SkyBox
{
public:

	//コンストラクタ
	SkyBox();

	//デストラクタ
	~SkyBox();

	//初期化関数
	void Initialize(GameContext& gameContext);

	//更新関数
	void Update();

	//描画関数
	void Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection);

private:

	//ワールド行列
	DirectX::SimpleMath::Matrix m_world;

	//位置
	DirectX::SimpleMath::Vector3 m_position;

	//大きさ
	DirectX::SimpleMath::Vector3 m_scale;

	//モデル
	std::unique_ptr<DirectX::Model>m_model;

};

