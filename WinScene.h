//-----------------------------------------------------------------------------//
//
// @File：WinScene.h
// 
// @Name：阿部佑竜
//
// @Date：2026/12/15
//
// 勝利シーンの管理
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Scecne/SceneManager/SceneManager.h"
#include<Scecne/SceneBase.h>
#include "Scecne/GameResult.h"

class Player;
class TPSCamera;
class WinUI;

//タイトルシーンクラス
class WinScene : public SceneBase
{
public:
	//コンストラクタ
	WinScene();
	//デストラクタ
	~WinScene();
	//初期化関数
	void Initialize(GameContext& gameContext) override;
	//更新関数
	void Update(GameContext& gameContext) override;
	//描画関数
	void Render(GameContext& gameContext) override;

	//プロジェクション行列の作成
	DirectX::SimpleMath::Matrix CreatePrpjection(GameContext& gameContext);

public:
	//開始するかを判定する関数
	bool IsBackToTitle()const { return m_isBackToTitle; }
private:
	//ビュー行列
	DirectX::SimpleMath::Matrix m_view;
	//プロジェクション行列
	DirectX::SimpleMath::Matrix m_projection;

	//スプライトバッチ
	std::unique_ptr<DirectX::SpriteBatch>m_spriteBatch;
	//スプライトフォント
	std::unique_ptr<DirectX::SpriteFont>m_spriteFont;

	//開始するかの判定
	bool m_isBackToTitle;

	//プレイヤー
	std::unique_ptr<Player>m_player;
	//カメラ
	std::unique_ptr<TPSCamera>m_tpsCamera;
	//勝利UI
	std::unique_ptr<WinUI>m_winUI;
};