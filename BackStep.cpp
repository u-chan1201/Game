#include "pch.h"
#include "BackStep.h"
#include"Abe/GameContext.h"
#include "Abe/Enemy/Enemy.h"
#include "Abe/Player/Player.h"

//コンストラクタ
BackStep::BackStep(Character* character, const std::wstring& animPath)
	:m_world         {},            // ワールド行列
	 m_position      {},	        // 位置	
	 m_scale         {},	        // 大きさ
	 m_quaternion    {},            // クォータニオン
	 m_rotationSpeed {},            // 回転速度
	 m_boneCount     {},            // キャラクターの骨の数
	 m_character     { character }, // キャラクター
	 m_characterModel{ nullptr },   // モデル
	 m_drawBone      {},            // キャラクターのボーン
	 m_animation     {},            // アニメーション
	 m_animPath      { animPath }   //アニメーションのパス
{}
//デストラクタ
BackStep::~BackStep()
{}
//初期化関数
void BackStep::Initialize(GameContext& gameContext)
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
	//ボーン用のトランスフォーム配列を生成する
	m_drawBone = DirectX::ModelBone::MakeArray(m_characterModel->bones.size());
	//アニメーションの開始時間を設定
	m_animation->SetAnimTime(0.0f);
	//アニメーションの終了時間を設定
	m_animation->SetEndTime(0.5f);
}
//状態開始時の初期化関数
void BackStep::OnEnter()
{
	//アニメーションの時間を0にする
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
void BackStep::Update(GameContext& gameContext, float elapsedTime)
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
		return;
	}

	if (currentTime >= 0.1f && currentTime<=endTime*0.6f){
		DirectX::SimpleMath::Vector3 backDir = DirectX::SimpleMath::Vector3::Zero;

		//プレイヤーの場合
		if (auto player = dynamic_cast<Player*>(m_character)){
			DirectX::SimpleMath::Vector3 forward = DirectX::SimpleMath::Vector3::Transform(
				DirectX::SimpleMath::Vector3(0.0f, 0.0f, -1.0f),
				player->GetCamera()->GetRotation());

			forward.y = 0.0f;
			if (forward.LengthSquared()> 0.0001f) forward.Normalize();
			backDir = -forward;
		}
		//敵の場合
		else if (auto enemy = dynamic_cast<Enemy*>(m_character)){
			backDir = enemy->GetPosition() - enemy->GetPlayer()->GetPosition();
			//Y軸方向に移動量を0にする
			backDir.y = 0.0f;
			if (backDir.LengthSquared() > 0.0001f) backDir.Normalize();
		}
		//下がる速度
		float backSpeed = 3.0f;
		DirectX::SimpleMath::Vector3 moveVelocity = backDir * backSpeed * elapsedTime;
		//キャラクターの移動量
		m_character->SetPosition(m_character->GetPosition() + moveVelocity);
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
void BackStep::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//キャラクタースキンの描画
	m_character->GetModel()->DrawSkinned(context,*m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}
