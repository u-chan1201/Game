#include "pch.h"
#include "Table.h"

//コンストラクタ
Table::Table()
	:m_position{DirectX::SimpleMath::Vector3::Zero} //位置
	,m_scale{0.3f,0.3f,0.3f}                        //大きさ
{
}

//デストラクタ
Table::~Table()
{
}

//初期化関数
void Table::Initialize(GameContext& gameContext)
{
	//デバイスの取得
	auto device = gameContext.deviceResources->GetD3DDevice();

	DirectX::DX11::EffectFactory fx(device);
	
	//モデルの作成
	m_model = DirectX::Model::CreateFromCMO(device, L"Resources\\Models\\Table.cmo", fx);

	//机の大きさを設定
	m_boundingBox.Extents = DirectX::SimpleMath::Vector3(0.3f, 0.3f, 0.3f) * m_scale;
}

//更新関数
void Table::Update(float elapsedTime)
{
	//ワールド行列の更新
	m_world = DirectX::SimpleMath::Matrix::CreateScale(m_scale) *
		DirectX::SimpleMath::Matrix::CreateTranslation(m_position);

	//机の位置を更新
	m_boundingBox.Center = m_position;
}

//描画関数
void Table::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//モデルがないなら終了
	if (!m_model)return;

	//コンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();

	//モデルを描画する
	m_model->Draw(context, *gameContext.commonStates, m_world, view, projection);
}
