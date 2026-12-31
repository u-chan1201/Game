#include "pch.h"
#include "TitleTexture.h"

//コンストラクタ
TitleTexture::TitleTexture()
	:m_spriteBatch {}            //スプライトバッチ
	,m_texture     {}            //テクスチャ
	,m_position    { 0.0f,0.0f } //位置	
{}

//デストラクタ
TitleTexture::~TitleTexture()
{}
//初期化関数
void TitleTexture::Initialize(GameContext& gameContext)
{
	RECT rect = gameContext.deviceResources->GetOutputSize();
	//デバイスの取得
	auto device = gameContext.deviceResources->GetD3DDevice();
	//コンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();

	//スプライトバッチの作成
	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);
	//テクスチャの読み込み
	DirectX::CreateWICTextureFromFile(device, L"Resources/Textures/Title.png", nullptr, m_texture.GetAddressOf());
}

//描画関数
void TitleTexture::Render(GameContext& gameContext)
{
	//描画の大きさ
	DirectX::SimpleMath::Vector2 scale(2.4f, 2.3f);

	//描画する
	m_spriteBatch->Begin();
	m_spriteBatch->Draw(m_texture.Get(), DirectX::XMFLOAT2(m_position),nullptr,DirectX::Colors::White,0.0f,DirectX::XMFLOAT2(0,0),scale);
	m_spriteBatch->End();
}

//プロジェクション行列の作成
DirectX::SimpleMath::Matrix TitleTexture::CreatePrpjection(GameContext& gameContext)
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