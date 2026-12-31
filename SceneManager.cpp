#include"pch.h"
#include "SceneManager.h"
#include "Scecne/PlayScene/PlayScene.h"
#include "Scecne/TitleScene/TitleScene.h"
#include "Scecne/TitleScene/TranslationScene.h"
#include "Scecne/SceneState/SceneState.h"

//コンストラクタ
SceneManager::SceneManager()
	:m_sceneState  {}, //シーンの状態
	 m_currentScene{}  //シーンの種類
{}
//デストラクタ
SceneManager::~SceneManager()
{}

//初期化関数
void SceneManager::Initialize(GameContext& gameContext)
{
	//初期のシーン状態を「プレイシーン」に設定
	ChangeScene(SceneState::TitleScene,gameContext);
}
//更新関数
void SceneManager::Update(GameContext& gameContext)
{
	//キーの取得
	auto key = gameContext.keyBoardTrack;

	//プレイシーン
	PlayScene* playScene = dynamic_cast<PlayScene*>(m_currentScene.get());
	//タイトルシーン
	TitleScene* titleScene = dynamic_cast<TitleScene*>(m_currentScene.get());

	//勝利シーン
	WinScene* winScene = dynamic_cast<WinScene*>(m_currentScene.get());

	//敗北シーン
	LoseScene* loseScene = dynamic_cast<LoseScene*>(m_currentScene.get());
	
	if (titleScene && titleScene->IsStart()){
		//ゲーム開始
		ChangeScene(SceneState::PlayScene, gameContext);
	}
	//リザルトへ移行
	if (playScene && playScene->IsResult()){
		//リザルト
		GameResult result = playScene->GetGameResult();

		if (result == GameResult::WIN){
			//勝利シーンへ移行
			ChangeScene(SceneState::WinScene, gameContext);
		}
		else if (result == GameResult::LOSE){
			//敗北シーンへ移行
			ChangeScene(SceneState::LoseScene, gameContext);
		}
	}
	//勝利または敗北の場合タイトルへ戻る
	if (winScene && winScene->IsBackToTitle() || loseScene && loseScene->IsBackToTitle()){
		//敗北シーンへ移行
		ChangeScene(SceneState::TitleScene, gameContext);
	}
	//シーンベースの更新関数
	m_currentScene->Update(gameContext);
}
//描画関数
void SceneManager::Render(GameContext& gameContext)
{
	//シーンベースの描画関数
	m_currentScene->Render(gameContext);
}

//シーンを変更する関数
void SceneManager::ChangeScene(SceneState sceneState, GameContext& gameContext)
{
	switch (sceneState){
	case SceneState::TitleScene:
		m_currentScene = std::make_unique<TitleScene>();
		break;
	case SceneState::PlayScene:
		m_currentScene = std::make_unique<PlayScene>();
		break;
	case SceneState::WinScene:
		m_currentScene = std::make_unique<WinScene>();
		break;
	case SceneState::LoseScene:
		m_currentScene = std::make_unique<LoseScene>();
		break;
	default:
		break;
	}
	//ベースシーンの初期化
	m_currentScene->Initialize(gameContext);
}
void SceneManager::ChangeSceneWithSlide(SceneState nextState, GameContext& gameContext)
{
	std::unique_ptr<SceneBase>newScene;
	//シーンの変更
	switch (nextState){
	case SceneState::TitleScene:
		newScene = std::make_unique<TitleScene>();
		break;
	case SceneState::PlayScene:
		newScene = std::make_unique<PlayScene>();
		break;
	default:
		break;
	}
	m_currentScene = std::make_unique<TranslationScene>(
		this,
		std::move(m_currentScene),
		std::move(newScene));
	//シーンの初期化
	m_currentScene->Initialize(gameContext);
}