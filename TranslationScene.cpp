#include "pch.h"
#include "TranslationScene.h"
#include"Scecne/SceneManager/SceneManager.h"

TranslationScene::TranslationScene(
	SceneManager* sceneManager,
	std::unique_ptr<SceneBase>oldScene,
	std::unique_ptr<SceneBase>newScene)
	:m_sceneManager{sceneManager}
	,m_oldScene {std::move(oldScene)}
	,m_newScene {std::move(newScene)}
	,m_width    {0}
	,m_height   {0}
	,m_time     {0.0f}
	,m_duration {1.0f}
{}
//初期化関数
void TranslationScene::Initialize(GameContext& gameContext)
{
	//デバイスの取得
	auto device = gameContext.deviceResources->GetD3DDevice();
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	RECT rect = gameContext.deviceResources->GetOutputSize();

	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);
	
	m_width = rect.right;
	m_height = rect.bottom;

	D3D11_TEXTURE2D_DESC desc = {};
	desc.Width = m_width;
	desc.Height = m_height;
	desc.MipLevels = 1;
	desc.ArraySize = 1;
	desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

	device->CreateTexture2D(&desc, nullptr, &m_oldTexture);
	device->CreateRenderTargetView(m_oldTexture.Get(), nullptr, &m_oldRenderTargetView);
	device->CreateShaderResourceView(m_oldTexture.Get(), nullptr, &m_oldShaderResourceView);

	device->CreateTexture2D(&desc, nullptr, &m_newTexture);
	device->CreateRenderTargetView(m_newTexture.Get(), nullptr, &m_newRenderTargetView);
	device->CreateShaderResourceView(m_newTexture.Get(), nullptr, &m_newShaderResourceView);
}
void TranslationScene::Update(GameContext& gameContext)
{
	float elapsedTime = gameContext.stepTimer->GetElapsedSeconds();
	m_time += elapsedTime;

	if (m_time>= m_duration){
		m_sceneManager->ChangeScene(SceneState::PlayScene, gameContext);
	}
}
void TranslationScene::Render(GameContext& gameContext)
{
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	context->OMSetRenderTargets(1, m_oldRenderTargetView.GetAddressOf(), nullptr);

	m_oldScene->Render(gameContext);

	auto rtv = gameContext.deviceResources->GetRenderTargetView();
	auto dsv = gameContext.deviceResources->GetDepthStencilView();
	context->OMSetRenderTargets(1, &rtv, dsv);

	float t = m_time / m_duration;
	float offset = m_width * t;

	m_spriteBatch->Begin();
	m_spriteBatch->Draw(m_oldShaderResourceView.Get(),
		DirectX::SimpleMath::Vector2(-offset, 0));
	m_spriteBatch->End();
}