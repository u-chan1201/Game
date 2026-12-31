//-----------------------------------------------------------------------------//
//
// @File：LoseScene.h
// 
// @Name：阿部佑竜
//
// @Date：2026/12/15
//
// 敗北シーンの管理
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include "Scecne/SceneManager/SceneManager.h"
#include<Scecne/SceneBase.h>
#include "Scecne/GameResult.h"
class Enemy;
class TPSCamera;
class LoseUI;

//タイトルシーンクラス
class LoseScene : public SceneBase
{
public:
	//コンストラクタ
	LoseScene();
	//デストラクタ
	~LoseScene();
	//初期化関数
	void Initialize(GameContext& gameContext) override;
	//更新関数
	void Update(GameContext& gameContext) override;
	//描画関数
	void Render(GameContext& gameContext) override;

	//プロジェクション行列の作成
	DirectX::SimpleMath::Matrix CreatePrpjection(GameContext& gameContext);
public:
	//タイトルへ戻るかを判定する関数
	bool IsBackToTitle()const { return m_isBackToTitle; }
private:
	//ビュー行列
	DirectX::SimpleMath::Matrix m_view;
	//プロジェクション行列
	DirectX::SimpleMath::Matrix m_projection;

	//ゲーム結果
	GameResult m_gameResult;

	//スプライトバッチ
	std::unique_ptr<DirectX::SpriteBatch>m_spriteBatch;
	//スプライトフォント
	std::unique_ptr<DirectX::SpriteFont>m_spriteFont;
	//開始するかの判定
	bool m_isBackToTitle;

	//敵
	std::unique_ptr<Enemy>m_enemy;
	//TPSカメラ
	std::unique_ptr<TPSCamera>m_tpsCamera;
	//敗北UI
	std::unique_ptr<LoseUI>m_loseUi;
};