//-----------------------------------------------------------------------------//
//
// @File：TitleScene.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/01
//
// タイトルシーンの管理
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Scecne/SceneManager/SceneManager.h"
#include"Scecne/SceneBase.h"
#include"StartTexture.h"
#include"TitleTexture.h"
#include "Abe/GameContext.h"
#include <DebugCamera.h>

//タイトルシーンクラス
class TitleScene : public SceneBase
{
public:
	//コンストラクタ
	TitleScene();
	//デストラクタ
	~TitleScene();
	//初期化関数
	void Initialize(GameContext& gameContext) override;
	//更新関数
	void Update(GameContext& gameContext) override;
	//描画関数
	void Render(GameContext& gameContext) override;

	//プロジェクション行列の作成
	DirectX::SimpleMath::Matrix CreatePrpjection(GameContext& gameContext);
public:
	//スタートしているかどうかの判定関数
	bool IsStart()const { return m_isStart; }
private:
	//ビュー行列
	DirectX::SimpleMath::Matrix m_view;
	//プロジェクション行列
	DirectX::SimpleMath::Matrix m_projection;

	//タイトルテクスチャ
	std::unique_ptr<StartTexture> m_startTexture;
	std::unique_ptr<TitleTexture> m_titleTexture;

	//スタートしているかどうかの判定
	bool m_isStart;
};