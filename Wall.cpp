#include "pch.h"
#include "Wall.h"

//コンストラクタ
Wall::Wall()
	:m_position{DirectX::SimpleMath::Vector3( 0.0f,0.0f,0.0f )} //位置
	,m_scale{ 1.0f, 1.0f, 1.0f}                        //大きさ
{
}

//デストラクタ
Wall::~Wall()
{
}

//初期化関数
void Wall::Initialize(GameContext& gameContext)
{
	//デバイスの取得
	auto device = gameContext.deviceResources->GetD3DDevice();

	DirectX::DX11::EffectFactory fx(device);
	fx.SetDirectory(L"Resources\\Models");

	//モデルの作成
	m_model = DirectX::Model::CreateFromCMO(device, L"Resources\\Models\\WA.cmo", fx);

	//壁の位置
	float groundSize = 5.0f;

	//壁の高さ
	float wallHeight = 1.0f;
	
	//壁の当たり判定の厚さ
	float wallthickness = 0.5f;

	// ==== 奥の壁 ==== //

	//奥の壁の位置
	m_wallBoxes[0].Center = DirectX::SimpleMath::Vector3(0.0f, wallHeight, -groundSize);

	//奥の壁の当たり判定の大きさ
	m_wallBoxes[0].Extents = DirectX::SimpleMath::Vector3(groundSize, wallHeight, wallthickness);
	
	// ==== 手前の壁 ==== //

	//手前の壁の壁の位置
	m_wallBoxes[1].Center = DirectX::SimpleMath::Vector3(0.0f, wallHeight, groundSize);

	//手前の壁の当たり判定の大きさ
	m_wallBoxes[1].Extents = DirectX::SimpleMath::Vector3(groundSize, wallHeight, wallthickness);

	// ==== 右の壁 ==== //

	//右の壁の位置
	m_wallBoxes[2].Center = DirectX::SimpleMath::Vector3(groundSize, wallHeight, 0.0f);

	//右の壁の当たり判定の大きさ
	m_wallBoxes[2].Extents = DirectX::SimpleMath::Vector3(wallthickness, wallHeight, groundSize);
	
	// ==== 左の壁 ==== //

	//左の壁の位置
	m_wallBoxes[3].Center = DirectX::SimpleMath::Vector3(-groundSize, wallHeight, 0.0f);

	//左の壁の当たり判定の大きさ
	m_wallBoxes[3].Extents = DirectX::SimpleMath::Vector3(wallthickness, wallHeight, groundSize);

}

//更新関数
void Wall::Update(float elapsedTime)
{
	//ワールド行列の更新
	m_world = DirectX::SimpleMath::Matrix::CreateScale(m_scale) *
		DirectX::SimpleMath::Matrix::CreateTranslation(m_position);
}

//描画関数
void Wall::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//モデルがないなら終了
	if (!m_model)return;

	//コンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();

	//描画する
	m_model->Draw(context, *gameContext.commonStates, m_world, view, projection);
}
