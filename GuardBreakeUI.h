//-----------------------------------------------------------------------------//
//
// @File：GuardBreakeUI.h
// 
// @Name：阿部佑竜
//
// @Date：2026/10/21
//
// ガード不能攻撃する際に出るUIの描画する処理
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include "Scecne/SceneManager/SceneManager.h"
#include "Abe/GameContext.h"
#include <DebugCamera.h>
#include"Abe/Character/Character.h"

//タイトルシーンクラス
class GuardBreakeUI 
{
public:
	//コンストラクタ
	GuardBreakeUI(DirectX::SimpleMath::Vector2 position);
	//デストラクタ
	~GuardBreakeUI();
	//初期化関数
	void Initialize(GameContext& gameContext);
	//描画関数
	void Render(GameContext& gameContext, Character* character);

	//プロジェクション行列の作成
	DirectX::SimpleMath::Matrix CreateProjection(GameContext& gameContext);
public:
	//位置を取得
	DirectX::SimpleMath::Vector2 GetPosition() { return m_position; }
	//画像を表示するかどうかの設定
	void SetIsVisible(bool isVisible) { m_isVisible = isVisible; }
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
	//表示するかどうか
	bool m_isVisible;
};