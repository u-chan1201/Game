//-----------------------------------------------------------------------------//
//
// @File：WinUI.h
// 
// @Name：阿部佑竜
//
// @Date：2026/12/23
//
// プレイヤーが勝った時に表示するUI
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include "Scecne/SceneManager/SceneManager.h"
#include "Abe/GameContext.h"
#include <DebugCamera.h>

class WinUI 
{
public:
	//コンストラクタ
	WinUI(DirectX::SimpleMath::Vector2 position);
	//デストラクタ
	~WinUI();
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