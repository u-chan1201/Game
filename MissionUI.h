//-----------------------------------------------------------------------------//
//
// @File：MissionUI.h
// 
// @Name：阿部佑竜
//
// @Date：2026/12/30
//
// プレイヤーが勝った時に表示するUI
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include "Scecne/SceneManager/SceneManager.h"
#include "Abe/GameContext.h"
#include <DebugCamera.h>

class MissionUI 
{
public:
	//コンストラクタ
	MissionUI();
	//デストラクタ
	~MissionUI();
	//初期化関数
	void Initialize(GameContext& gameContext);
	//描画関数
	void Render(GameContext& gameContext);

	//プロジェクション行列の作成
	DirectX::SimpleMath::Matrix CreateProjection(GameContext& gameContext);
private:
	//スプライトバッチ
	std::unique_ptr < DirectX::SpriteBatch> m_spriteBatch;
	//テクスチャ
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_texture;

	//画像の中心
	DirectX::XMFLOAT2 m_origin;
};