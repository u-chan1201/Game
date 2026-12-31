#include "pch.h"
#include "WinScene.h"
#include "Abe/Player/Player.h"
#include "Abe/Camera/TPSCamera.h"
#include"Abe/UI/WinUI/WinUI.h"

//コンストラクタ
WinScene::WinScene()
	:m_isBackToTitle{ false } //開始するかの判定
{}
//デストラクタ
WinScene::~WinScene()
{}
//初期化関数
void WinScene::Initialize(GameContext& gameContext)
{
	RECT rect = gameContext.deviceResources->GetOutputSize();
	//コンテキストの取得する
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	//デバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//敗北UIの位置
	DirectX::SimpleMath::Vector2 winUiPosition = { 1280.0f / 2.0f + 150.0f ,720.0f / 2.0f + 300.0f };

	//スプライトバッチの作成
	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);
	//スプライトフォントの作成
	m_spriteFont = std::make_unique<DirectX::SpriteFont>(device, L"Resources\\Font\\Font.spritefont");
	//プレイヤーの作成
	m_player = std::make_unique<Player>();
	m_player->Initialize(gameContext);
	//TPSカメラの作成
	m_tpsCamera = std::make_unique<TPSCamera>();
	m_tpsCamera->Initialize(gameContext);
	//プレイヤーのカメラの設定
	m_player->SetCamera(m_tpsCamera.get());
	//TPSのカメラをプレイヤーに設定
	m_tpsCamera->SetPlayer(m_player.get());

	//勝利UIの作成
	m_winUI = std::make_unique<WinUI>(winUiPosition);
	m_winUI->Initialize(gameContext);
}
//更新関数
void WinScene::Update(GameContext& gameContext)
{
	float elapsedTime = gameContext.stepTimer->GetElapsedSeconds();
	//キーボードトラッカーを取得する
	DirectX::Keyboard::KeyboardStateTracker* keyBoard = gameContext.keyBoardTrack;
	//タイトルへ戻るトリガー
	if (keyBoard->pressed.Space){
		m_isBackToTitle = true;
	}
	//プレイヤーの更新
	m_player->Update(gameContext, elapsedTime);
	m_tpsCamera->Update(gameContext);
}
//描画関数
void WinScene::Render(GameContext& gameContext)
{
	//プロジェクション行列
	m_projection = CreatePrpjection(gameContext);
	//文字の描画
	/*m_spriteBatch->Begin();
		m_spriteFont->DrawString(
			m_spriteBatch.get(),
			L"PLAYER_WIN",
			DirectX::XMFLOAT2(20.0f, 20.0f),
			DirectX::Colors::Green);
	m_spriteBatch->End();*/
	
	DirectX::SimpleMath::Vector3 headPosition = { 0.0f,1.0f,0.0f };
	DirectX::SimpleMath::Matrix rotation = DirectX::SimpleMath::Matrix::CreateRotationY(m_player->GetYaw());
	DirectX::SimpleMath::Vector3 front = DirectX::SimpleMath::Vector3::Transform(DirectX::SimpleMath::Vector3(0.0f, 0.0f, -1.0f), rotation);
	DirectX::SimpleMath::Vector3 eyePosition = headPosition + front * 1.20f + DirectX::SimpleMath::Vector3(0.0f, 0.05f, 0.0f);
	//ビュー行列
	m_view = DirectX::SimpleMath::Matrix::CreateLookAt(eyePosition, headPosition, DirectX::SimpleMath::Vector3::Up);
	//描画する
	m_player->Render(gameContext, m_view, m_projection);
	//勝利UIの描画
	m_winUI->Render(gameContext);
}

//プロジェクション行列の作成
DirectX::SimpleMath::Matrix WinScene::CreatePrpjection(GameContext& gameContext)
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