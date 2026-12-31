//-----------------------------------------------------------------------------//
//
// @File：LoseUI.h
// 
// @Name：阿部佑竜
//
// @Date：2026/12/21
//
// プレイヤーが敗北したときに表示するUI
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include "Scecne/SceneManager/SceneManager.h"
#include "Abe/GameContext.h"
#include <DebugCamera.h>

class LoseUI 
{
public:
	//コンストラクタ
	LoseUI(DirectX::SimpleMath::Vector2 position);
	//デストラクタ
	~LoseUI();
	//初期化関数
	void Initialize(GameContext& gameContext);
	//描画関数
	void Render(GameContext& gameContext);

	//プロジェクション行列の作成
	DirectX::SimpleMath::Matrix CreateProjection(GameContext& gameContext);
public:
	//位置を取得
	DirectX::SimpleMath::Vector2 GetPosition() { return m_position; }
private:
	//ビュー行列
	DirectX::SimpleMath::Matrix m_view;
	//プロジェクション行列
	DirectX::SimpleMath::Matrix m_projection;

	//スプライトバッチ
	std::unique_ptr < DirectX::SpriteBatch> m_spriteBatch;
	//テクスチャ
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_texture;
	//テクスチャの位置
	DirectX::SimpleMath::Vector2 m_position;
};