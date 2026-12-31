#include "pch.h"
#include "HpUI.h"
#include"Abe/Parameter/Parameter.h"

class Character;

//コンストラクタ
HpUI::HpUI()
	:m_spriteBatch {},               //スプライトバッチ
	 m_texture     {},               //テクスチャ
	 m_hpBarWitdh  { 400.0f},        //体力ゲージの横幅
	 m_hpBarHeight { 60.0f}          //体力ゲージの立幅
{}
//デストラクタ
HpUI::~HpUI()
{}
//初期化関数
void HpUI::Initialize(GameContext& gameContext)
{
	RECT rect = gameContext.deviceResources->GetOutputSize();
	//デバイスの取得
	auto device = gameContext.deviceResources->GetD3DDevice();
	//コンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();

	//スプライトバッチの作成
	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);
	//テクスチャの読み込み
	DirectX::CreateWICTextureFromFile(device, L"Resources/Textures/Hp.png", nullptr, m_texture.GetAddressOf());
}
//描画関数
void HpUI::Render(GameContext& gameContext, Character* character, DirectX::SimpleMath::Vector2 position)
{
	if (!character || !m_texture)return;

	//キャラクターのHpの割合を取得
	float hpRatio = character->GetHpRatio();
	//割合に応じて描画する画像の幅
	LONG currentWidth = static_cast<LONG>(m_hpBarWitdh * hpRatio);
	//画像の範囲
	RECT sourceRect = { 0,0,currentWidth,static_cast<LONG>(m_hpBarHeight) };

	//描画する処理
	m_spriteBatch->Begin();
	m_spriteBatch->Draw(
		m_texture.Get(),
		position,
		&sourceRect,
		DirectX::Colors::White,
		0.0f,
		DirectX::XMFLOAT2(0.0f,0.0f),
		DirectX::XMFLOAT2(0.5f,0.5f)
		);
	m_spriteBatch->End();
}
//プロジェクション行列の作成
DirectX::SimpleMath::Matrix HpUI::CreatePrpjection(GameContext& gameContext)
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