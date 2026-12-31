#include "pch.h"
#include "LoseUI.h"

//コンストラクタ
LoseUI::LoseUI(DirectX::SimpleMath::Vector2 position)
	:m_spriteBatch {}          //スプライトバッチ
	,m_texture     {}          //テクスチャ
	,m_position    {position } //位置	
{}

//デストラクタ
LoseUI::~LoseUI()
{}
//初期化関数
void LoseUI::Initialize(GameContext& gameContext)
{
	RECT rect = gameContext.deviceResources->GetOutputSize();
	//デバイスの取得
	auto device = gameContext.deviceResources->GetD3DDevice();
	//コンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();

	//スプライトバッチの作成
	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);
	//テクスチャの読み込み
	DirectX::CreateWICTextureFromFile(device, L"Resources/Textures/Lose.png", nullptr, m_texture.GetAddressOf());
}
//描画関数
void LoseUI::Render(GameContext& gameContext)
{
	//描画する処理
	m_spriteBatch->Begin();
	m_spriteBatch->Draw(
		m_texture.Get(),
		m_position,
		nullptr,
		DirectX::Colors::White,
		0.0f,
		DirectX::XMFLOAT2(0.0f, 0.0f),
		DirectX::XMFLOAT2(0.2f,0.2f)
		);
	m_spriteBatch->End();
}
//プロジェクション行列の作成
DirectX::SimpleMath::Matrix LoseUI::CreateProjection(GameContext& gameContext)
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