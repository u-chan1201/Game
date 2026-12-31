#include "pch.h"
#include "StartTexture.h"

//コンストラクタ
StartTexture::StartTexture()
	:m_spriteBatch {}                //スプライトバッチ
	,m_texture     {}                //テクスチャ
	,m_position    { 1280.0f/2.0f, 750.0f } //位置
	,m_speed       { 50.0f }         //速度
	,m_moveUp      { true }          //上がるかどうか
{}
//デストラクタ
StartTexture::~StartTexture()
{}
//初期化関数
void StartTexture::Initialize(GameContext& gameContext)
{
	RECT rect = gameContext.deviceResources->GetOutputSize();
	//デバイスの取得
	auto device = gameContext.deviceResources->GetD3DDevice();
	//コンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();

	//スプライトバッチの作成
	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);
	//テクスチャの読み込み
	DirectX::CreateWICTextureFromFile(device, L"Resources/Textures/StartButton.png", nullptr, m_texture.GetAddressOf());
}
//更新関数
void StartTexture::Update(GameContext& gameContext)
{
	// 経過時間を取得する
	float elapsedTime = static_cast<float>(gameContext.stepTimer->GetElapsedSeconds());
	//速度に経過時間を掛ける
	float speed = m_speed * elapsedTime;

	//もしtrueなら
	if (m_moveUp){
		//上に上がる
		m_position.y -= speed;
	}
	else{
		//下に下がる
		m_position.y += speed;
	}
	//位置が100.0f未満なら
	if (m_position.y < 750.0f){
		//位置はそのまま
		m_position.y = 750.0f;

		//falseに変更
		m_moveUp = false;
	}
	else if(m_position.y > 800.0f){
		m_position.y = 800.0f;
		m_moveUp = true;
	}
}
//描画関数
void StartTexture::Render(GameContext& gameContext)
{
	//描画する
	m_spriteBatch->Begin();
	m_spriteBatch->Draw(m_texture.Get(), DirectX::XMFLOAT2(m_position));
	m_spriteBatch->End();
}
//プロジェクション行列の作成
DirectX::SimpleMath::Matrix StartTexture::CreatePrpjection(GameContext& gameContext)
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