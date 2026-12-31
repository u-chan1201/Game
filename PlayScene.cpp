#include "pch.h"
#include "PlayScene.h"

//コンストラクタ
PlayScene::PlayScene()
	:m_hitStopTimer{ 0.0f }, //攻撃が当たったときの停止時間
	 m_gameResult  { GameResult::None },
	 m_isStarted    { false },
	 m_isCameraInitialized{ false }
{}
//デストラクタ
PlayScene::~PlayScene()
{
	if (m_messanger){
		if (m_player) { m_messanger->RemoveObserver(m_player.get()); }

		if (m_enemy) { m_messanger->RemoveObserver(m_enemy.get()); }
		
		if (m_audioManager) { m_messanger->RemoveObserver(m_audioManager.get()); }
	}
}
//初期化関数
void PlayScene::Initialize(GameContext& gameContext)
{
	RECT rect = gameContext.deviceResources->GetOutputSize();

	//プレイヤーのUIの位置
	DirectX::SimpleMath::Vector2 playerUiPosition = { 1280.0f / 2.0f,720.0f / 2.0f };
	//敵のUIの位置
	DirectX::SimpleMath::Vector2 enemyUiPosition = { 1280.0f / 2.0f, 720.0f / 2.0f };

	//地面の作成
	m_ground = std::make_unique<Ground>(gameContext);

	//TPSカメラの作成
	m_tpsCamera = std::make_unique<TPSCamera>();
	m_tpsCamera->Initialize(gameContext);

	//プレイヤーの作成
	m_player = std::make_unique<Player>();
	m_player->Initialize(gameContext);
	//プレイヤーのカメラの設定
	m_player->SetCamera(m_tpsCamera.get());
	//TPSのカメラをプレイヤーに設定
	m_tpsCamera->SetPlayer(m_player.get());

	//敵の作成
	m_enemy = std::make_unique<Enemy>();
	m_enemy->Initialize(gameContext);
	//敵の設定
	m_enemy->SetPlayer(m_player.get());
	//敵のカメラ設定
	m_enemy->SetCamera(m_tpsCamera.get());
	//ビヘイビアツリーを立てる
	m_enemy->BuildBehaviorTree();

	//メッセンジャーの作成
	m_messanger = std::make_unique<Messanger>();

	//インプットマネージャーの作成
	m_inputManager = std::make_unique<InputManager>();
	//インプットマネージャーの設定
	m_inputManager->SetMessanger(m_messanger.get());

	//コリジョンマネージャーの作成
	m_collisionManager = std::make_unique<CollisionManager>();
	m_collisionManager->SetMessanger(m_messanger.get());

	//オーディオマネージャーの作成
	m_audioManager = std::make_unique<AudioManager>();
	m_audioManager->Initialize();

	m_collisionRenderer =
		std::make_unique<Imase::CollisionRenderer>(
			gameContext.deviceResources->GetD3DDevice(),
			gameContext.deviceResources->GetD3DDeviceContext()
		);

	//メッセンジャーにプレイヤーをオブザーバーに登録
	m_messanger->AddObserver(m_player.get());
	//メッセンジャーにオーディオマネージャーをオブザーバーに登録
	m_messanger->AddObserver(m_audioManager.get());
	//メッセージャーにプレイヤーアクションカウンターをオブザーバーに登録
	m_messanger->AddObserver(m_enemy->GetEnemyAI()->GetPlayerActionCounter());

	//デバッグ体力の作成
	m_debugHp = std::make_unique<DebugHp>();
	m_debugHp->Initialize(gameContext);
	//デバッグ体力の作成
	m_debugStamina = std::make_unique<DebugStamina>();
	m_debugStamina->Initialize(gameContext);

	//机の作成
	m_wall = std::make_unique<Wall>();
	m_wall->Initialize(gameContext);

	//体力ゲージの作成
	m_hpUi = std::make_unique<HpUI>();
	m_hpUi->Initialize(gameContext);
	//スタミナゲージの作成
	m_staminaUi = std::make_unique<StaminaUI>();
	m_staminaUi->Initialize(gameContext);
	//ガード不能攻撃の作成
	//m_guardBreakUi = std::make_unique<GuardBreakeUI>(playerUiPosition);
	//m_guardBreakUi->Initialize(gameContext);
	//エフェクトマネージャーの作成
	m_effectManager = std::make_unique<EffectManager>();
	m_effectManager->Initialize(gameContext);
	//エフェクトマネージャを設定する
	m_collisionManager->SetEffectManager(m_effectManager.get());

	//ミッションUIの作成
	m_missionUI = std::make_unique<MissionUI>();
	m_missionUI->Initialize(gameContext);
}

//更新関数
void PlayScene::Update(GameContext& gameContext)
{
	//プレイヤーがnullptrなら終了
	if (m_player == nullptr) { return; }
	//準備中かどうか
	const bool isReady = !m_isStarted;
	// 経過時間を取得する
	float elapsedTime = static_cast<float>(gameContext.stepTimer->GetElapsedSeconds());
	//キャラクターの経過時間
	float characterElapsedTime = elapsedTime;

	
	//ヒットストップの経過処理
	if (m_hitStopTimer > 0.0f){
		m_hitStopTimer -= elapsedTime;
		characterElapsedTime = 0.0f;
	}

	//プレイヤーの移動前の位置を設定する
	DirectX::SimpleMath::Vector3 prevPlayerPosition = m_player->GetPosition();
	//敵の移動前の位置を設定する
	DirectX::SimpleMath::Vector3 prevEnemyPosition = m_enemy->GetPosition();

	
	//プレイヤーとカメラが動かないようにする
	if (isReady) {
		characterElapsedTime = 0.0f;

		if (gameContext.keyBoardTrack->pressed.Space) {
			m_isStarted = true;
		}
	}
	if (!isReady || !m_isCameraInitialized){
		//入力処理の更新
		m_inputManager->Update(gameContext, elapsedTime);

		//TPSカメラの更新
		m_tpsCamera->Update(gameContext);
		m_isCameraInitialized = true;
	}
	
	//プレイヤーの横回転の設定
	m_player->SetYaw(m_tpsCamera->GetYaw());
	//プレイヤーの更新
	m_player->Update(gameContext, characterElapsedTime);

	//敵の更新
	m_enemy->Update(gameContext, characterElapsedTime);

	//勝利条件
	if (m_gameResult == GameResult::None){
		if (m_player->GetHp() <= 0){
			m_gameResult = GameResult::LOSE;
		}
		else if (m_enemy->GetHp() <= 0){
			m_gameResult = GameResult::WIN;
		}
	}

	//衝突判定
	if (m_player->GetBodyCollision() && m_enemy->GetBodyCollision()){
		//プレイヤーの球の衝突判定
		for (const auto& sphere : m_player->GetAttackCollisions()){
			bool isHit = m_collisionManager->CollisionHandling(
				m_player.get(),
				m_enemy.get(),
				*sphere,
				*m_enemy->GetBodyCollision()
			);

			//攻撃が当たったら0.08秒止める
			if (isHit) m_hitStopTimer = 0.1f; 

			//アクティブの時だけ描画する
			if (sphere->GetIsActive()){
				m_collisionRenderer->AddBoundingVolume(
					sphere->GetBoundingSphere()
				);
			}
			
			m_collisionRenderer->AddBoundingVolume(
				m_enemy->GetBodyCollision()->GetBoundingBox()
			);
		}

		//球の衝突判定
		for (const auto& sphere : m_enemy->GetAttackCollisions()){
			bool isHit = m_collisionManager->CollisionHandling(
				m_enemy.get(),
				m_player.get(),
				*sphere,
				*m_player->GetBodyCollision()
			);

			//攻撃が当たったら0.08秒止める
			if (isHit)  m_hitStopTimer = 0.1f;

			//アクティブの時だけ描画する
			if (sphere->GetIsActive()){
				m_collisionRenderer->AddBoundingVolume(
					sphere->GetBoundingSphere()
				);
			}
			//プレイヤーの体の当たり判定
			m_collisionRenderer->AddBoundingVolume(
				m_player->GetBodyCollision()->GetBoundingBox()
			);
		}
	}

	//オーディオマネージャーを毎フレーム更新
	if (m_audioManager){
		//音声の更新
		m_audioManager->Update();
	}

	//机の更新
	m_wall->Update(elapsedTime);

	//ドアとキャラクターの衝突判定
	m_collisionManager->CollisionWall(m_player.get(), *m_wall, prevPlayerPosition);
	m_collisionManager->CollisionWall(m_enemy.get(), *m_wall, prevEnemyPosition);

	//キャラクター同士の当たり判定
	m_collisionManager->CollisionCharacter(m_player.get(), m_enemy.get(), prevPlayerPosition, prevEnemyPosition);
	//カメラと壁の当たり判定
	m_collisionManager->CollisionCamera(m_tpsCamera.get(), m_player.get(), *m_wall);

	//エフェクトの更新
	m_effectManager->Update();
}

//描画関数
void PlayScene::Render(GameContext& gameContext)
{
	//プロジェクション行列
	m_projection = CreatePrpjection(gameContext);
	//デバッグカメラ
	m_view = m_tpsCamera->GetViewMatrix();

	//強攻撃をしているかどうか
	bool isHeavyAttack = dynamic_cast<HeavyAttack*>(m_player->GetState()) != nullptr;

	//地面の描画
	m_ground->Render(gameContext, m_view, m_projection);

	//プレイヤーの描画
	m_player->Render(gameContext, m_view, m_projection);

	//敵の描画
	m_enemy->Render(gameContext, m_view, m_projection);

	//当たり判定の描画
	///*m_collisionRenderer->DrawCollision(
	//	gameContext.deviceResources->GetD3DDeviceContext(),
	//	*gameContext.commonStates,
	//	m_view,
	//	m_projection
	//);*/
	/*if (m_debugHp){
		m_debugHp->Render(gameContext, m_player.get(), m_enemy.get());
	}
	if (m_debugStamina){
		m_debugStamina->Render(gameContext, m_player.get(), m_enemy.get());
	}*/

	//机の描画
	m_wall->Render(gameContext, m_view, m_projection);

	//プレイヤーのUIの表示位置
	DirectX::SimpleMath::Vector2 playerHpUIPosition = { 30.0f, 30.0f };
	DirectX::SimpleMath::Vector2 playerStaminaUIPosition = { 30.0f, 50.0f };
	//敵の体力の表示位置
	DirectX::SimpleMath::Vector2 enemyHpUIPosition =  { 1230.0f, 30.0f };
	DirectX::SimpleMath::Vector2 enemyStaminaUIPosition =  { 1230.0f, 50.0f };

	//体力ゲージの描画
	m_hpUi->Render(gameContext, m_player.get(),playerHpUIPosition);
	m_hpUi->Render(gameContext, m_enemy.get(),enemyHpUIPosition);
	//スタミナゲージの描画
	m_staminaUi->Render(gameContext, m_player.get(), playerStaminaUIPosition);
	m_staminaUi->Render(gameContext, m_enemy.get(), enemyStaminaUIPosition);
	//強攻撃をしていたら
	//if (isHeavyAttack){
		//m_guardBreakUi->SetIsVisible(isHeavyAttack);
		//ガード不能攻撃の描画
		//m_guardBreakUi->Render(gameContext, m_player.get());
		//m_guardBreakUi->Render(gameContext, m_enemy.get());
	//}

	//エフェクトの描画
	m_effectManager->Render(m_view, m_projection);
	//準備中なら描画する
	if (IsReady()){
		m_missionUI->Render(gameContext);
	}
}

//プロジェクション行列の作成
DirectX::SimpleMath::Matrix PlayScene::CreatePrpjection(GameContext& gameContext)
{
	DirectX::SimpleMath::Matrix m;
	RECT rect = gameContext.deviceResources->GetOutputSize();
	m = DirectX::SimpleMath::Matrix::CreatePerspectiveFieldOfView(
		DirectX::XMConvertToRadians(45.0f),
		static_cast<float>(rect.right) / static_cast<float>(rect.bottom),
		0.1f,
		1000.0f
	);
	return m;
}