#include "pch.h"
#include "RightWalking.h"
#include"Abe/GameContext.h"
#include "Abe/Enemy/Enemy.h"

//コンストラクタ
RightWalking::RightWalking(Character* character, const std::wstring& animPath)
	:m_world         {},           // ワールド行列
	 m_position      {},           //位置
	 m_scale         {},           //大きさ
	 m_rotation      {},           //回転
	 m_rotationSpeed {},           //回転速度
	 m_speed         { 5.0f },     //速度
	 m_boneCount     {},           // キャラクターの骨の数
	 m_character     { character },//キャラクター
	 m_player        {},           //プレイヤー
	 m_characterModel{ nullptr },  // モデル
	 m_drawBone      {},           // キャラクターのボーン
	 m_animation     {},           // アニメーション
	 m_animPath      { animPath }  //アニメーションのパス
{
	//Playerにキャストする
	m_player = dynamic_cast<Player*>(m_character);
}
//デストラクタ
RightWalking::~RightWalking()
{}
//初期化関数
void RightWalking::Initialize(GameContext& gameContext)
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
	m_animation->SetEndTime(1.0);
}
//状態開始時の初期化関数
void RightWalking::OnEnter()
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
void RightWalking::Update(GameContext& gameContext, float elapsedTime)
{
	//右方向のベクトルを作る
	DirectX::SimpleMath::Vector3 rightWalking = GetMoveRightWalking();	
	//Y軸を強制的に0にし地面にもぐったり空へ飛ぶのを防ぐ
	rightWalking.y = 0.0f;
	//正規化する
	rightWalking.Normalize();
	//移動量の作成
	DirectX::SimpleMath::Vector3 moveVeclocity = rightWalking * m_speed * elapsedTime;
	//キャラクターの移動
	m_character->SetPosition(m_character->GetPosition() + moveVeclocity);
	//キャラクターの横回転を取得
	m_character->SetYaw(m_character->GetCamera()->GetYaw());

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
void RightWalking::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//キャラクタースキンの描画
	m_character->GetModel()->DrawSkinned(context, *m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}

//左へ歩く関数
DirectX::SimpleMath::Vector3 RightWalking::GetMoveRightWalking()
{
	//プレイヤーの場合
	if (auto player = dynamic_cast<Player*>(m_character)){
		//右方向のベクトルを作る
		DirectX::SimpleMath::Vector3 rightWalking =
			DirectX::SimpleMath::Vector3::Transform(
				DirectX::SimpleMath::Vector3(1.0f, 0.0f, 0.0f),
				m_character->GetCamera()->GetRotation()
			);
		//Y軸を強制的に0にし地面にもぐったり空へ飛ぶのを防ぐ
		rightWalking.y = 0.0f;
		//正規化する
		rightWalking.Normalize();
		return rightWalking;
	}
	//敵の場合
	if (auto enemy = dynamic_cast<Enemy*>(m_character)){
		//右方向のベクトルを作る
		DirectX::SimpleMath::Vector3 rightWalking =
			DirectX::SimpleMath::Vector3::Transform(
				DirectX::SimpleMath::Vector3(1.0f, 0.0f, 0.0f),
				m_character->GetCamera()->GetRotation()
			);
		//Y軸を強制的に0にし地面にもぐったり空へ飛ぶのを防ぐ
		rightWalking.y = 0.0f;
		//正規化する
		rightWalking.Normalize();
		return rightWalking;
	}
	return DirectX::SimpleMath::Vector3::Zero;
}