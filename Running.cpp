#include "pch.h"
#include "Running.h"
#include"Abe/GameContext.h"
#include "Abe/Enemy/Enemy.h"

//コンストラクタ
Running::Running(Character* character, const std::wstring& animPath)
	:m_world         {},           // ワールド行列
	 m_rotation      {},           // 回転
	 m_speed         { 5.0f },     // 速度
	 m_boneCount     {},           // 骨の数
	 m_character     { character },// キャラクター
	 m_player        {},           //プレイヤー
	 m_characterModel{},           //キャラクターのモデル
	 m_drawBone      {},           // キャラクターのボーン
	 m_animation     {},           // アニメーション
	 m_animPath      { animPath }  //アニメーションのパス
{
	//Playerにキャストする
	m_player = dynamic_cast<Player*>(m_character);
}
//デストラクタ
Running::~Running()
{}
//初期化関数
void Running::Initialize(GameContext& gameContext)
{
	//DirectXのデバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//キャラクタークラスからモデルを取得する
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
	m_animation->SetEndTime(1.0f);
}
//状態開始時の初期化関数
void Running::OnEnter()
{
	//キャラクターモデルのボーン数
	m_boneCount = m_characterModel->bones.size();

	//アニメーションの開始時間を設定
	m_animation->SetAnimTime(0.0f);
	//モデルにアニメーションを適用する
	m_animation->Apply(*m_characterModel, m_boneCount, m_drawBone.get());
	//スキン変形用行列を適用する
	m_animation->ApplySkinMatrix(*m_characterModel, m_boneCount, m_drawBone.get());
	//ワールド行列
	m_world = m_character->GetWorld();
}
//更新関数
void Running::Update(GameContext& gameContext, float elapsedTime)
{
	//前方向のベクトルを作る
	DirectX::SimpleMath::Vector3 forward = GetMoveRunning();
	//移動量の作成
	DirectX::SimpleMath::Vector3 moveVeclocity = forward * m_speed * elapsedTime;
	//キャラクターの移動
	m_character->SetPosition(m_character->GetPosition() + moveVeclocity);
	//プレイヤーの場合
	if (auto player = dynamic_cast<Player*>(m_character)){
		//キャラクターの横回転を取得
		m_character->SetYaw(player->GetCamera()->GetYaw());
	}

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
void Running::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//キャラクタースキンの描画
	m_character->GetModel()->DrawSkinned(context,*m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}

//走る動きを取得する関数
DirectX::SimpleMath::Vector3 Running::GetMoveRunning()
{
	//プレイヤーの場合
	if (auto player = dynamic_cast<Player*>(m_character)){
		//プレイヤーの移動
		DirectX::SimpleMath::Vector3 forward = 
			DirectX::SimpleMath::Vector3::Transform(
				DirectX::SimpleMath::Vector3(0, 0, -1), 
				player->GetCamera()->GetRotation()
			);
		//Y方向を0にする
		forward.y = 0.0f;
		//正規化
		forward.Normalize();
		//forwardを返す
		return forward;
	}
	//敵の場合
	if (auto enemy = dynamic_cast<Enemy*>(m_character))
	{
		//目標
		auto target = enemy->GetPlayer()->GetPosition() - enemy->GetPosition();
		//Y軸方向を0にする
		target.y = 0.0f;

		if (target.LengthSquared() > 0.0001f){
			//正規化
			target.Normalize();
		}
		return target;
	}
	return DirectX::SimpleMath::Vector3::Zero;
}