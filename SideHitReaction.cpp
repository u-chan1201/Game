#include "pch.h"
#include "SideHitReaction.h"
#include"Abe/GameContext.h"

//コンストラクタ
SideHitReaction::SideHitReaction(Character* character, const std::wstring& animPath)
	:m_world         {},           // ワールド行列
	 m_position      {},	       // 位置
	 m_scale         {},	       // 大きさ
	 m_quaternion    {},           // クォータニオン
	 m_rotationSpeed {},           // 回転速度
	 m_boneCount     {},           // キャラクターの骨の数
	 m_character     { character },// キャラクター
	 m_characterModel{ nullptr },  // モデル
	 m_drawBone      {},           // キャラクターのボーン
	 m_animation     {},           // アニメーション
	 m_animPath      { animPath }  //アニメーションのパス
{}
//デストラクタ
SideHitReaction::~SideHitReaction()
{}
//初期化関数
void SideHitReaction::Initialize(GameContext& gameContext)
{
	//DirectXのデバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//キャラクターモデルの作成
	m_characterModel = m_character->GetModel();
	//ボーン用のトランスフォーム配列を生成する
	m_drawBone = DirectX::ModelBone::MakeArray(m_characterModel->bones.size());

	//アニメーションの作成
	m_animation     = std::make_unique<DX::AnimationSDKMESH>();
	//キャラクターのアニメーションの読み込み
	m_animation->Load(m_animPath.c_str());
	//キャラクターモデルをバインドする
	m_animation->Bind(*m_character->GetModel());
	//アニメーションの開始時間を設定
	m_animation->SetAnimTime(0.0f);
	//アニメーションの終了時間を設定
	m_animation->SetEndTime(0.4f);
}
//状態開始時の初期化関数
void SideHitReaction::OnEnter()
{
	//キャラクターモデルのボーン数
	m_boneCount = m_characterModel->bones.size();
	//アニメーションの時間を0にする
	m_animation->SetAnimTime(0.0f);
	//モデルにアニメーションを適用する
	m_animation->Apply(*m_characterModel, m_boneCount, m_drawBone.get());
	//スキン変形用行列を適用する
	m_animation->ApplySkinMatrix(*m_characterModel, m_boneCount, m_drawBone.get());
	//ワールド行列
	m_world = m_character->GetWorld();
}
//更新関数
void SideHitReaction::Update(GameContext& gameContext, float elapsedTime)
{
	//アニメーションの時間
	float currentTime = static_cast<float>(m_animation->GetAnimTime());
	//アニメーションの終了時間
	float endTime = static_cast<float>(m_animation->GetEndTime());

	//アニメーションが終わる時間よりも短い場合
	if (currentTime < endTime){
		//アニメーションの更新
		m_animation->Update(elapsedTime);
	}
	else{
		m_animation->SetAnimTime(0.0f);
		//アニメーションが終了したら立ち上がるアニメーションへ変更
		m_character->ChangeState(m_character->GetIdlingState());
		//フレームの更新を終了する
		return;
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
void SideHitReaction::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//キャラクタースキンの描画
	m_character->GetModel()->DrawSkinned(context,*m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}