#include "pch.h"
#include "SkyBox.h"

//コンストラクタ
SkyBox::SkyBox()
	:m_position{DirectX::SimpleMath::Vector3::Zero} //位置
	,m_scale{1.0f,1.0f,1.0f}                        //大きさ
{
}

//デストラクタ
SkyBox::~SkyBox()
{
}

//初期化関数
void SkyBox::Initialize(GameContext& gameContext)
{
	//デバイスの取得
	auto device = gameContext.deviceResources->GetD3DDevice();

	DirectX::DX11::EffectFactory fx(device);
	fx.SetDirectory(L"Resources/Obj");
	//モデルの作成
	m_model = DirectX::Model::CreateFromCMO(device, L"Resources/Obj/Sky.cmo", fx);

}

//更新関数
void SkyBox::Update()
{
	//ワールド行列の更新
	m_world = DirectX::SimpleMath::Matrix::CreateScale(m_scale) *
		DirectX::SimpleMath::Matrix::CreateTranslation(m_position);
}

//描画関数
void SkyBox::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//モデルがないなら終了
	if (!m_model)return;

	//コンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();

	//モデルを描画する
	m_model->Draw(context, *gameContext.commonStates, m_world, view, projection);
}
