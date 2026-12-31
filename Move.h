//-----------------------------------------------------------------------------//
//
// @File：Move.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/15
//
// プレイヤー・敵の動きの親クラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Abe/GameContext.h"

//動きクラス
class Move
{
public:
	//デストラクタ
	virtual ~Move() = default;
	//初期化関数
	virtual void Initialize(GameContext& gameContext) = 0;
	//状態開始時の初期化関数
	virtual void OnEnter() = 0;
	//更新関数
	virtual void Update(GameContext& gameContext, float elapsedTime) = 0;
	//描画関数
	virtual void Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view,DirectX::SimpleMath::Matrix projection) = 0;
};