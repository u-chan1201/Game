#pragma once
#include"pch.h"
#include "Abe/GameContext.h"

//シーンベース
class SceneBase
{
public:
	//デストラクタ
	virtual ~SceneBase() = default;
	//初期化関数
	virtual void Initialize(GameContext& gameContext) = 0;
	//更新関数
	virtual void Update(GameContext& gameContext) = 0;
	//描画関数
	virtual void Render(GameContext& gameContext) = 0;
};