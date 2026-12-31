#include "pch.h"
#include "Abe/Ground/Ground.h"
#include"Abe/GameContext.h"
//コンストラクタ
Ground::Ground(GameContext& gameContext)
{
	//コモンステートの所持
	m_states = gameContext.commonStates;

	//プリミティブバッチの作成
	m_primitiveBatch = std::make_unique<DirectX::DX11::PrimitiveBatch<DirectX::DX11::VertexPositionTexture>>(gameContext.context);

	//ベーシックエフェクトの作成
	m_basicEffect = std::make_unique<DirectX::BasicEffect>(gameContext.device);
	//頂点に色をつけない
	m_basicEffect->SetVertexColorEnabled(false);
	//テクスチャを張る
	m_basicEffect->SetTextureEnabled(true);
	m_basicEffect->SetLightingEnabled(false);

	//テクスチャ画像の読み込み
	DX::ThrowIfFailed(
		DirectX::CreateWICTextureFromFile(
			gameContext.device,
			L"Resources\\Textures\\Ground.png",
			nullptr,
			m_texture.ReleaseAndGetAddressOf()));
	//入力レイアウトの作成
	DX::ThrowIfFailed(
		DirectX::CreateInputLayoutFromEffect<DirectX::VertexPositionTexture>(
			gameContext.device,
			m_basicEffect.get(),
			m_inputLayout.ReleaseAndGetAddressOf()));
}
//デストラクタ
Ground::~Ground()
{}
//描画関数
void Ground::Render(GameContext& gameContext,DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix proj)
{
	gameContext.context->OMSetBlendState(m_states->Opaque(), nullptr, 0xFFFFFFFF);
	gameContext.context->OMSetDepthStencilState(m_states->DepthDefault(), 0);
	gameContext.context->RSSetState(m_states->CullNone());
	
	m_basicEffect->SetTexture(m_texture.Get()); //テクスチャの設定
	m_basicEffect->SetWorld(m_world);           //ワールド行列の設定
	m_basicEffect->SetView(view);               //ビュー行列の設定
	m_basicEffect->SetProjection(proj);         //プロジェクション行列の設定
	m_basicEffect->Apply(gameContext.context);

	auto sampler = m_states->LinearWrap();
	gameContext.context->PSSetSamplers(0, 1, &sampler);
	gameContext.context->IASetInputLayout(m_inputLayout.Get());

	//頂点座標の登録
	DirectX::DX11::VertexPositionTexture vertex[4]{
		DirectX::DX11::VertexPositionTexture(DirectX::SimpleMath::Vector3( 5.0f,0.0f, 5.0f),DirectX::SimpleMath::Vector2(1.0f,1.0f)),
		DirectX::DX11::VertexPositionTexture(DirectX::SimpleMath::Vector3( 5.0f,0.0f,-5.0f),DirectX::SimpleMath::Vector2(1.0f,0.0f)),
		DirectX::DX11::VertexPositionTexture(DirectX::SimpleMath::Vector3(-5.0f,0.0f, 5.0f),DirectX::SimpleMath::Vector2(0.0f,1.0f)),
		DirectX::DX11::VertexPositionTexture(DirectX::SimpleMath::Vector3(-5.0f,0.0f,-5.0f),DirectX::SimpleMath::Vector2(0.0f,0.0f))
	};
	//プリミティブバッチの描画
	m_primitiveBatch->Begin();
	m_primitiveBatch->Draw(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP, vertex, 4);
	m_primitiveBatch->End();
}