#include "pch.h"
#include "EffectManager.h"
#include"Abe/Message/Messanger.h"

//コンストラクタ
EffectManager::EffectManager()
	:m_effekManager { nullptr },
	 m_effekRender { nullptr }
{}
//デストラクタ
EffectManager::~EffectManager()
{
	//すべてのエフェクトを確認する
	for (auto& effect:m_effects) effect.Reset();

	//解放する
	m_effekManager.Reset();
	m_effekRender.Reset();
}

void EffectManager::Initialize(GameContext& gameContext)
{
	//デバイスを取得する変数
	ID3D11Device* device = gameContext.deviceResources->GetD3DDevice();
	//コンテキストを取得する変数
	ID3D11DeviceContext* context = gameContext.deviceResources->GetD3DDeviceContext();

	//レンダラーを作成する
	m_effekRender = EffekseerRendererDX11::Renderer::Create(device, context, 8000);

	//マネージャーを作成する
	m_effekManager = Effekseer::Manager::Create(8000);

	//描画用のレンダラーを登録する
	m_effekManager->SetSpriteRenderer(m_effekRender->CreateSpriteRenderer());
	m_effekManager->SetRibbonRenderer(m_effekRender->CreateRibbonRenderer());
	m_effekManager->SetRingRenderer(m_effekRender->CreateRingRenderer());
	m_effekManager->SetTrackRenderer(m_effekRender->CreateTrackRenderer());
	m_effekManager->SetModelRenderer(m_effekRender->CreateModelRenderer());
	//ファイルの読み込み用のローダーを登録
	m_effekManager->SetTextureLoader(m_effekRender->CreateTextureLoader());
	m_effekManager->SetModelLoader(m_effekRender->CreateModelLoader());
	m_effekManager->SetMaterialLoader(m_effekRender->CreateMaterialLoader());
	m_effekManager->SetCurveLoader(Effekseer::MakeRefPtr<Effekseer::CurveLoader>());

	//エフェクトのパス
	static const char16_t* EFFECT_PATHS[] = {
		u"Resources/Effects/ffffffff.efk",  //弱攻撃
		u"Resources/Effects/fef.efk",       //強攻撃
		u"Resources/Effects/efe.efk"        //防御
	};
	//すべてのエフェクトの読み込み
	for (size_t i = 0; i < m_effects.size(); i++) {
		m_effects[i] = Effekseer::Effect::Create(m_effekManager, EFFECT_PATHS[i]);
	}
}
//更新関数
void EffectManager::Update()
{
	if (!m_effekManager) return;
	//エフェクトマネージャを更新する
	m_effekManager->Update();
}
//描画関数
void EffectManager::Render(const DirectX::SimpleMath::Matrix& view, const DirectX::SimpleMath::Matrix& projection)
{
	if (!m_effekManager)return;
	//カメラ行列を渡す
	m_effekRender->SetCameraMatrix(ToEffekseerMatrix(view));
	m_effekRender->SetProjectionMatrix(ToEffekseerMatrix(projection));

	//描画する
	m_effekRender->BeginRendering();
	m_effekManager->Draw();
	m_effekRender->EndRendering();
}

//エフェクトを再生する関数
Effekseer::Handle EffectManager::Play(EffectType type, const DirectX::SimpleMath::Vector3& position)
{
	if (!m_effekManager) return-1;
	const auto& effect = m_effects[static_cast<size_t>(type)];
	if (!effect)return -1;

	return m_effekManager->Play(effect, position.x, position.y, position.z);
}

Effekseer::Matrix44 EffectManager::ToEffekseerMatrix(const DirectX::SimpleMath::Matrix& matrix)
{
	Effekseer::Matrix44 result;

	for (int i = 0; i < 4; i++){
		for (int j = 0; j < 4; j++){
			result.Values[i][j] = matrix.m[i][j];
		}
	}
	return result;
}

