//-----------------------------------------------------------------------------//
// @File：PlayScene.h
// @Leaf:プレイシーンの管理
// @Name：阿部佑竜
// @Date：2026/6/01
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include "Scecne/SceneManager/SceneManager.h"
#include "Scecne/SceneBase.h"
#include "Abe/Ground/Ground.h"
#include "Abe/GameContext.h"
#include "Abe/Move/Running.h"
#include "Abe/Move/Idling.h"
#include "Abe/Move/HeavyAttack.h"
#include "Abe/Camera/TPSCamera.h"
#include "Abe/Enemy/Enemy.h"
#include "Abe/Message/Messanger.h"
#include "Abe/InputManager/InputManager.h"
#include "Abe/Collision/CollisionManager.h"
#include "Abe/Sound/AudioManager.h"
#include "CollisionRenderer.h"
#include "DebugHp.h"
#include "Abe/Obstacles/Table.h"
#include "Abe/Obstacles/Wall.h"
#include "Abe/UI/HpUI/HpUI.h"
#include "Abe/UI/StaminaUI/StaminaUI.h"
#include "Abe/UI/GuardBreakeUI/GuardBreakeUI.h"
#include "DebugStamina.h"
#include "Abe/SkyBox/SkyBox.h"
#include "Abe/Effect/EffectManager.h"
#include "Abe/PlayerActionCounter/PlayerActionCounter.h"
#include "Scecne/GameResult.h"
#include"Abe/UI/MissionUI/MissionUI.h"

//プレイシーンクラス
class PlayScene : public SceneBase
{
public:
	//コンストラクタ
	PlayScene();
	//デストラクタ
	~PlayScene();
	//初期化関数
	void Initialize(GameContext& gameContext) override;
	//更新関数
	void Update(GameContext& gameContext) override;
	//描画関数
	void Render(GameContext& gameContext) override;

	//プロジェクション行列の作成
	DirectX::SimpleMath::Matrix CreatePrpjection(GameContext& gameContext);
	//準備中かどうか
	bool IsReady() { return !m_isStarted; }
	//リザルト行くためのトリガー
	bool IsResult()const { return m_gameResult != GameResult::None; }
	//ゲーム結果を取得する関数
	GameResult GetGameResult() { return m_gameResult; }
private:
	//ビュー行列
	DirectX::SimpleMath::Matrix m_view;
	//プロジェクション行列
	DirectX::SimpleMath::Matrix m_projection;

	//メッセンジャー
	std::unique_ptr<Messanger>m_messanger;

	//地面
	std::unique_ptr<Ground> m_ground;
	//プレイヤー
	std::unique_ptr<Player>m_player;
	//敵
	std::unique_ptr<Enemy>m_enemy;
	//TPSカメラ
	std::unique_ptr<TPSCamera>m_tpsCamera;
	//インプットマネージャー
	std::unique_ptr<InputManager>m_inputManager;
	//コリジョンマネージャー
	std::unique_ptr<CollisionManager>m_collisionManager;
	//オーディオマネージャー
	std::unique_ptr<AudioManager>m_audioManager;
	//机
	std::unique_ptr<Wall> m_wall;
	//体力ゲージ
	std::unique_ptr<HpUI> m_hpUi;
	//スタミナゲージ
	std::unique_ptr<StaminaUI> m_staminaUi;
	//ガード不能攻撃
	std::unique_ptr<GuardBreakeUI> m_guardBreakUi;
	//デバッグカメラ
	std::unique_ptr<DebugCamera> m_debugCamera;
	//エフェクト
	std::unique_ptr<EffectManager> m_effectManager;
	std::unique_ptr<Imase::CollisionRenderer>m_collisionRenderer;
	std::unique_ptr<DebugHp> m_debugHp;
	std::unique_ptr<DebugStamina> m_debugStamina;

	//攻撃が当たったときの停止時間
	float m_hitStopTimer;

	//ゲームリザルト
	GameResult m_gameResult;

	//ゲームを開始したかどうか
	bool m_isStarted;
	//カメラの位置を更新したかどうか
	bool m_isCameraInitialized;

	//ミッションUI
	std::unique_ptr<MissionUI>m_missionUI;
};

