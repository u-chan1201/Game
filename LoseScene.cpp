#include "pch.h"
#include "LoseScene.h"
#include"Abe/Enemy/Enemy.h"
#include"Abe/Camera/TPSCamera.h"
#include"Abe/UI/LoseUI/LoseUI.h"

//コンストラクタ
LoseScene::LoseScene()
	:m_gameResult { GameResult::None },
	 m_isBackToTitle{ false }
{}
//デストラクタ
LoseScene::~LoseScene()
{}

//初期化関数
void LoseScene::Initialize(GameContext& gameContext)
{
	RECT rect = gameContext.deviceResources->GetOutputSize();
	//コンテキストの取得する
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	//デバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//敗北UIの位置
	DirectX::SimpleMath::Vector2 loseUiPosition = { 1280.0f / 2.0f + 150.0f ,720.0f / 2.0f + 300.0f };

	//スプライトバッチの作成
	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);
	//スプライトフォントの作成
	m_spriteFont = std::make_unique<DirectX::SpriteFont>(device, L"Resources\\Font\\Font.spritefont");

	//敵の作成
	m_enemy = std::make_unique<Enemy>();
	m_enemy->Initialize(gameContext);
	//TPSカメラの作成
	m_tpsCamera = std::make_unique<TPSCamera>();
	m_tpsCamera->Initialize(gameContext);
	//敵のカメラの設定
	m_enemy->SetCamera(m_tpsCamera.get());
	//敗北UIの作成
	m_loseUi = std::make_unique<LoseUI>(loseUiPosition);
	m_loseUi->Initialize(gameContext);
}
//更新関数
void LoseScene::Update(GameContext& gameContext)
{
	float elapsedTime = gameContext.stepTimer->GetElapsedSeconds();
	//キーボードトラッカーを取得する
	DirectX::Keyboard::KeyboardStateTracker* keyBoard = gameContext.keyBoardTrack;

	if (keyBoard->pressed.Space) m_isBackToTitle = true;
	m_enemy->Update(gameContext,elapsedTime);
}
//描画関数
void LoseScene::Render(GameContext& gameContext)
{
	//プロジェクション行列
	m_projection = CreatePrpjection(gameContext);
	
	//m_spriteBatch->Begin();
	//	//文字の描画
	//	m_spriteFont->DrawString(
	//		m_spriteBatch.get(),
	//		(L"ENEMY_WIN"),
	//		DirectX::XMFLOAT2(20.0f, 20.0f),
	//		DirectX::Colors::Red);
	//m_spriteBatch->End();

	DirectX::SimpleMath::Vector3 headPosition = m_enemy->GetPosition() + DirectX::SimpleMath::Vector3(0.0f,1.3f,0.0f);
	DirectX::SimpleMath::Matrix rotation = DirectX::SimpleMath::Matrix::CreateRotationY(m_enemy->GetYaw() + DirectX::XM_PI);
	//DirectX::SimpleMath::Matrix rotation = DirectX::SimpleMath::Matrix::CreateRotationY(m_enemy->GetYaw()+ 97.3f);
	DirectX::SimpleMath::Vector3 front = DirectX::SimpleMath::Vector3::Transform(DirectX::SimpleMath::Vector3(0.0f, 0.0f, 3.0f), rotation);
	DirectX::SimpleMath::Vector3 eyePosition = headPosition + front * 1.20f + DirectX::SimpleMath::Vector3(0.0f, 0.05f, 0.0f);
	//ビュー行列
	m_view = DirectX::SimpleMath::Matrix::CreateLookAt(eyePosition, headPosition, DirectX::SimpleMath::Vector3::Up);
	//敵の描画
	m_enemy->Render(gameContext,m_view,m_projection);
	//敗北UIの描画
	m_loseUi->Render(gameContext);
}
//プロジェクション行列の作成
DirectX::SimpleMath::Matrix LoseScene::CreatePrpjection(GameContext& gameContext)
{
	DirectX::SimpleMath::Matrix m;
	RECT rect = gameContext.deviceResources->GetOutputSize();
	m = DirectX::SimpleMath::Matrix::CreatePerspectiveFieldOfView(
		DirectX::XMConvertToRadians(45.0f),
		static_cast<float>(rect.right)/ static_cast<float>(rect.bottom),
		0.1f,
		100.0f);
	return m;
}