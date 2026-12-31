#include "pch.h"
#include "TitleScene.h"

//コンストラクタ
TitleScene::TitleScene()
	:m_isStart { false } //開始しているかどうか
{}
//デストラクタ
TitleScene::~TitleScene()
{}

//初期化関数
void TitleScene::Initialize(GameContext& gameContext)
{
	RECT rect = gameContext.deviceResources->GetOutputSize();

	//タイトルテクスチャの作成
	m_titleTexture = std::make_unique<TitleTexture>();
	m_titleTexture->Initialize(gameContext);
	//スタートテクスチャの作成
	m_startTexture = std::make_unique<StartTexture>();
	m_startTexture->Initialize(gameContext);
}
//更新関数
void TitleScene::Update(GameContext& gameContext)
{
	//キーボードトラッカーを取得する
	DirectX::Keyboard::KeyboardStateTracker* keyBoard = gameContext.keyBoardTrack;
	
	//スタートテクスチャの更新
	m_startTexture->Update(gameContext);

	//スペースボタンを押したら
	if (keyBoard->pressed.Space){
		//ゲームを開始する
		m_isStart = true;
	}
}
//描画関数
void TitleScene::Render(GameContext& gameContext)
{
	//プロジェクション行列
	m_projection = CreatePrpjection(gameContext);
	
	//タイトルテクスチャの描画
	m_titleTexture->Render(gameContext);
	//スタートテクスチャの描画
	m_startTexture->Render(gameContext);
}
//プロジェクション行列の作成
DirectX::SimpleMath::Matrix TitleScene::CreatePrpjection(GameContext& gameContext)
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