#include "pch.h"
#include "HeavyAttack.h"
#include"Abe/GameContext.h"
#include"Abe/Collision/SphereCollision.h"
#include"Abe/Collision/AABBCollision.h"

//コンストラクタ
HeavyAttack::HeavyAttack(Character* character, const std::wstring& animPath)
	:m_world           {},           // ワールド行列
	 m_position        {},	         // 位置
	 m_velocity        {},	         // 移動
	 m_scale           {},	         // 大きさ
	 m_quaternion      {},           // クォータニオン
	 m_rotationSpeed   {},           // 回転速度
	 m_boneCount       {},           // キャラクターの骨の数
	 m_character       { character },//キャラクター
	 m_characterModel  { nullptr },  // モデル
	 m_rightHandBone   ( 66 ),       //右手ボーンの番号
	 m_drawBone        {},           // キャラクターのボーン
	 m_animation       {},           // アニメーション
	 m_animPath        { animPath }  //アニメーションのパス
{}
//デストラクタ
HeavyAttack::~HeavyAttack()
{}
//初期化関数
void HeavyAttack::Initialize(GameContext& gameContext)
{
	//DirectXのデバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//キャラクターモデルの作成
	m_characterModel = m_character->GetModel();
	//アニメーションの作成
	m_animation       = std::make_unique<DX::AnimationSDKMESH>();
	//キャラクターのアニメーションの読み込み
	m_animation->Load(m_animPath.c_str());
	//キャラクターモデルをバインドする
	m_animation->Bind(*m_character->GetModel());
	//ボーン用のトランスフォーム配列を生成する
	m_drawBone = DirectX::ModelBone::MakeArray(m_characterModel->bones.size());
	//アニメーションの開始時間を設定
	m_animation->SetAnimTime(0.0f);
	//アニメーションの終了時間を設定
	m_animation->SetEndTime(1.5f);
}
//状態開始時の初期化関数
void HeavyAttack::OnEnter()
{
	//消費スタミナ
	 int staminaCost = 20;
	 //スタミナが足りなかった場合
	if (!m_character->UseStamina(staminaCost)){
		//攻撃できなくする
		m_character->ChangeState(m_character->GetIdlingState());
		return;
	}
	//アニメーションをリセットする
	m_animation->SetAnimTime(0.0f);
	for(auto& attackCollision : m_character->GetAttackCollisions()){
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
void HeavyAttack::Update(GameContext& gameContext, float elapsedTime)
{
	//マウス
	auto mouseTracker = gameContext.mouseTracker;

	//アニメーションの時間
	float currentTime = static_cast<float>(m_animation->GetAnimTime());
	//アニメーションの終了時間
	float endTime = static_cast<float>(m_animation->GetEndTime());

	//右手の当たり判定の球
	auto attackCollision = m_character->GetAttackCollision(2);
	
	if (currentTime < endTime){
		m_animation->Update(elapsedTime);
	}
	else{
		if (attackCollision)attackCollision->SetIsActive(false);
		//待機状態へ変更する
		m_character->ChangeState(m_character->GetIdlingState());
		//アニメーションの時間を0に戻す
		m_animation->SetAnimTime(0.0f);
		return;
	}

	if (attackCollision){
		if (currentTime >= endTime * 0.2f && currentTime <= endTime * 0.6f){
			attackCollision->SetIsActive(true);
		}
		else{
			attackCollision->SetIsActive(false);
		}
	}
	
	//キャラクターモデルのボーンの数を取得
	m_boneCount = m_characterModel->bones.size();
	//モデルにアニメーションを適用する
	m_animation->Apply(*m_characterModel, m_boneCount, m_drawBone.get());
	//当たり判定を更新する
	UpdateCollision();
	//スキン変形用行列を適用する
	m_animation->ApplySkinMatrix(*m_characterModel, m_boneCount, m_drawBone.get());
	//ワールド行列
	m_world = m_character->GetWorld();
}
//描画関数
void HeavyAttack::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//モデルの描画
	m_character->GetModel()->DrawSkinned(context, *m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}

//当たり判定の更新処理
void HeavyAttack::UpdateCollision()
{
	//ボーンの位置を取得
	DirectX::SimpleMath::Matrix animBoneMatrix = m_drawBone[m_rightHandBone];
	//ボーンの位置を更新する
	DirectX::SimpleMath::Matrix boneMatrix = animBoneMatrix * m_world;
	//右手の中心に当たり判定をつける
	DirectX::SimpleMath::Vector3 rightHandPosition(
		boneMatrix._41,
		boneMatrix._42,
		boneMatrix._43
		);
	//左手に当たり判定をつける
	auto attackCollision = m_character->GetAttackCollision(2);
	if (attackCollision){
		attackCollision->Update(rightHandPosition);
	}
}