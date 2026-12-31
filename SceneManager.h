
//-----------------------------------------------------------------------------//
//
// @File：SceneManager.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/01
//
// シーンの変更など
// 
//-----------------------------------------------------------------------------//
#pragma once
#include "Scecne/SceneState/SceneState.h"
#include "Scecne/SceneBase.h"
#include"Scecne/WinScene/WinScene.h"
#include"Scecne/LoseScene/LoseScene.h"

//シーンマネージャー
class SceneManager
{
public:
	//コンストラクタ
	SceneManager();
	//デストラクタ
	~SceneManager();
	//初期化関数
	 void Initialize(GameContext& gameContext);
	//更新関数
	 void Update(GameContext& gameContext);
	 //描画関数
	 void Render(GameContext& gameContext);
	
	 // シーンの変更をする関数
	 void ChangeScene(
		 SceneState sceneState, 
		 GameContext& gameContext);
	 void ChangeSceneWithSlide(SceneState nextState, GameContext& gameContext);
private:

	//シーンステート
	SceneState m_sceneState;
	//シーンの状態
	std::unique_ptr<SceneBase> m_currentScene;
};