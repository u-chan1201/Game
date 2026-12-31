#include "pch.h"
#include "MissionUI.h"
#include"Abe/Parameter/Parameter.h"

//コンストラクタ
MissionUI::MissionUI()
	:m_spriteBatch {},          //スプライトバッチ
	 m_texture     {},          //テクスチャ
	 m_origin      { 0.0f,0.0f }//画像の中心
{}

//デストラクタ
MissionUI::~MissionUI()
{}
//初期化関数
void MissionUI::Initialize(GameContext& gameContext)
{
	RECT rect = gameContext.deviceResources->GetOutputSize();
	//デバイスの取得
	auto device = gameContext.deviceResources->GetD3DDevice();
	//コンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();

	//スプライトバッチの作成
	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);
	//テクスチャの読み込み
	Microsoft::WRL::ComPtr<ID3D11Resource>resource;
	DirectX::CreateWICTextureFromFile(device, L"Resources/Textures/RuleTexture.png", resource.GetAddressOf(), m_texture.GetAddressOf());

	//画面の中心を求める
	Microsoft::WRL::ComPtr<ID3D11Texture2D> texture2D;
	resource.As(&texture2D);

	D3D11_TEXTURE2D_DESC desc;
	texture2D->GetDesc(&desc);
	//画面の真ん中に表示する
	m_origin = DirectX::XMFLOAT2(desc.Width / 2.0f, desc.Height / 2.0f);
}
//描画関数
void MissionUI::Render(GameContext& gameContext)
{
	//画面の中央に設定する
	RECT rect = gameContext.deviceResources->GetOutputSize();
	DirectX::XMFLOAT2 center(rect.right / 2.0f, rect.bottom / 2.0f);

	//描画する処理
	m_spriteBatch->Begin();
	m_spriteBatch->Draw(
		m_texture.Get(),
		center,
		nullptr,
		DirectX::Colors::White,
		0.0f,
		m_origin,
		DirectX::XMFLOAT2(1.0f,1.0f)
		);
	m_spriteBatch->End();
}