#include "pch.h"
#include "Blocking.h"
#include"Abe/GameContext.h"

//コンストラクタ
Blocking::Blocking(Character* character, const std::wstring& animPath)
	: m_world          {},           // ワールド行列
	  m_position       {},	         // 位置
	  m_scale          {},	         // 大きさ
	  m_quaternion     {},           // クオータニオン
	  m_rotationSpeed  {},           // 回転速度
	  m_boneCount      {},           // キャラクターの骨の数
	  m_character      { character },// キャラクター
	  m_player         {}, 	         // 敵の場合はnullptrを返す
	  m_characterModel {},           // モデル
	  m_drawBone       {},           // キャラクターのボーン
	  m_animation      {},           // アニメーション
	  m_animPath       { animPath }, //アニメーションのパス
	  m_parryTimer     {}            //パリィの受付時間 
{}
//デストラクタ
Blocking::~Blocking()
{}
//初期化関数
void Blocking::Initialize(GameContext& gameContext)
{
	//デバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//キャラクターモデルの作成
	m_characterModel = m_character->GetModel();
	//アニメーションの作成
	m_animation     = std::make_unique<DX::AnimationSDKMESH>();
	//キャラクターのアニメーションの読み込み
	m_animation->Load(m_animPath.c_str());
	//キャラクターモデルをバインドする
	m_animation->Bind(*m_character->GetModel());
	//ボーン用のトランスフォーム配列を生成する
	m_drawBone = DirectX::ModelBone::MakeArray(m_characterModel->bones.size());
	//アニメーションの終了時間を設定
	m_animation->SetEndTime(0.0f);
}
//状態開始時の初期化関数
void Blocking::OnEnter()
{
	//開始時間にする
	m_parryTimer = 0.0f;

	//開始時間を0からスタート
	m_animation->SetAnimTime(0.0f);
	//キャラクターモデルのボーン数
	m_boneCount = m_characterModel->bones.size();
	//モデルにアニメーションを適用する
	m_animation->Apply(*m_characterModel, m_boneCount, m_drawBone.get());
	//スキン変形用行列を適用する
	m_animation->ApplySkinMatrix(*m_characterModel, m_boneCount, m_drawBone.get());
	//ワールド行列
	m_world = m_character->GetWorld();
}
//更新関数
void Blocking::Update(GameContext& gameContext, float elapsedTime)
{
	//経過時間
	m_parryTimer += elapsedTime;

	//アニメーションが終わる時間よりも短い場合
	if (m_animation->GetAnimTime() < m_animation->GetEndTime()){
		//アニメーションの更新
		m_animation->Update(elapsedTime);
	}
	else{
		//アニメーションの時間を0からスタート
		m_animation->SetAnimTime(m_animation->GetEndTime());
	}
	//キャラクターモデルのボーンの数を取得
	m_boneCount = m_characterModel->bones.size();
	//モデルにアニメーションを適用する
	m_animation->Apply(*m_characterModel, m_boneCount, m_drawBone.get());
	//スキン変形用行列を適用する
	m_animation->ApplySkinMatrix(*m_characterModel, m_boneCount, m_drawBone.get());
	//ワールド行列
	m_world = m_character->GetWorld();
}
//描画関数
void Blocking::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//キャラクタースキンの描画
	m_character->GetModel()->DrawSkinned(context, *m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}
//パリィ受付可能時間の設定
bool Blocking::IsParryWindowTime()
{
	//パリィの受付可能時間
	const float parryTimeLimit = 0.1f;

	return m_parryTimer <= parryTimeLimit;
}