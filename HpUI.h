//-----------------------------------------------------------------------------//
//
// @File：HpUI.h
// 
// @Name：阿部佑竜
//
// @Date：2026/9/16
//
// 体力のゲージの描画する処理
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include "Scecne/SceneManager/SceneManager.h"
#include "Abe/GameContext.h"
#include <DebugCamera.h>
#include"Abe/Character/Character.h"

//タイトルシーンクラス
class HpUI 
{
public:
	//コンストラクタ
	HpUI();
	//デストラクタ
	~HpUI();
	//初期化関数
	void Initialize(GameContext& gameContext);
	//描画関数
	void Render(GameContext& gameContext, Character* character, DirectX::SimpleMath::Vector2 position);

	//プロジェクション行列の作成
	DirectX::SimpleMath::Matrix CreatePrpjection(GameContext& gameContext);
private:
	//ビュー行列
	DirectX::SimpleMath::Matrix m_view;
	//プロジェクション行列
	DirectX::SimpleMath::Matrix m_projection;

	//スプライトバッチ
	std::unique_ptr < DirectX::SpriteBatch> m_spriteBatch;
	//テクスチャ
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_texture;
	
	//体力ゲージの横幅
	float m_hpBarWitdh;
	//体力ゲージの立幅
	float m_hpBarHeight;
};