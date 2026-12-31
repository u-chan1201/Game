#include "pch.h"
#include "Idling.h"
#include"Abe/GameContext.h"
#include"Abe/Collision/SphereCollision.h"
#include"Abe/Collision/AABBCollision.h"

//コンストラクタ
Idling::Idling(Character* character, const std::wstring& animPath)
	:m_world         {},           // ワールド行列
	 m_position      {},	       // 位置
	 m_scale         {},	       // 大きさ
	 m_quaternion    {},           // クォータニオン
	 m_rotationSpeed {},           // 回転速度
	 m_boneCount     {},           // キャラクターの骨の数
	 m_character     { character}, // キャラクター
	 m_characterModel{ nullptr },  // キャラクターモデル
	 m_drawBone      {},           // キャラクターのボーン
	 m_animation     {},           // アニメーション
	 m_animPath      { animPath } //アニメーションのパス
{}
//デストラクタ
Idling::~Idling()
{}
//初期化関数
void Idling::Initialize(GameContext& gameContext)
{
	//DirectXのデバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//キャラクターモデルの作成
	m_characterModel = m_character->GetModel();
	//アニメーションの作成
	m_animation     = std::make_unique<DX::AnimationSDKMESH>();
	//キャラクターのアニメーションの読み込み
	m_animation->Load(m_animPath.c_str());
	//キャラクターモデルをバインドする
	m_animation->Bind(*m_character->GetModel());
	//アニメーションの開始時間を設定
	m_animation->SetAnimTime(0.0f);
	//アニメーションの終了時間を設定
	m_animation->SetEndTime(7.5f);

	//ボーン用のトランスフォーム配列を生成する
	m_drawBone = DirectX::ModelBone::MakeArray(m_characterModel->bones.size());
}
//状態を初期化する関数
void Idling::OnEnter()
{
	//アニメーションの開始時間
	m_animation->SetAnimTime(0.0f);
	for (auto& attackCollision : m_character->GetAttackCollisions()){
		if (attackCollision){
			attackCollision->SetHasHit(false);
			attackCollision->SetIsActive(false);
		}
	}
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
void Idling::Update(GameContext& gameContext, float elapsedTime)
{
	//アニメーションが終わる時間よりも短い場合
	if (m_animation->GetAnimTime() < m_animation->GetEndTime()){
		//アニメーションの更新
		m_animation->Update(elapsedTime);
	}
	else{
		//アニメーションの時間を0からスタート
		m_animation->SetAnimTime(0.0f);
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
void Idling::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//キャラクタースキンの描画
	m_character->GetModel()->DrawSkinned(context,*m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}