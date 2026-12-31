//-----------------------------------------------------------------------------//
//
// @File：StartTexture.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/01
//
// タイトルシーンのテクスチャ
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Scecne/SceneManager/SceneManager.h"
#include "Abe/GameContext.h"
#include <DebugCamera.h>

//タイトルシーンクラス
class StartTexture 
{
public:
	//コンストラクタ
	StartTexture();
	//デストラクタ
	~StartTexture();
	//初期化関数
	void Initialize(GameContext& gameContext);
	//更新関数
	void Update(GameContext& gameContext);
	//描画関数
	void Render(GameContext& gameContext);

	//プロジェクション行列の作成
	DirectX::SimpleMath::Matrix CreatePrpjection(GameContext& gameContext);
public:
	//位置を取得する関数
	DirectX::SimpleMath::Vector2 GetPosition() { return m_position; }
	//速度を取得する関数
	float GetSpeed() { return m_speed; }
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
	
	//速度
	float m_speed ;
	//上に行っているかどうか
	bool m_moveUp;
};