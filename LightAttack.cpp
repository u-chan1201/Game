#include "pch.h"
#include "LightAttack.h"
#include"Abe/GameContext.h"
#include"Abe/Collision/SphereCollision.h"
#include"Abe/Collision/AABBCollision.h"

//コンストラクタ
LightAttack::LightAttack(Character* character, const std::wstring& animPath)
	:m_world           {},           // ワールド行列
	 m_position        {},	         // 位置
	 m_velocity        {},	         // 移動
	 m_scale           {},	         // 大きさ
	 m_quaternion      {},           // クォータニオン
	 m_rotationSpeed   {},           // 回転速度
	 m_boneCount       {},           // キャラクターの骨の数
	 m_character       { character },//キャラクター
	 m_characterModel  { nullptr },  // モデル
	 m_rightHandBone   (14),         //右手のボーン番号
	 m_combRequest     { false },    // コンボのリクエスト
	 m_canAcceptCombo  { false },    //コンボリクエストを承認したかどうか
	 m_drawBone        {},           // キャラクターのボーン
	 m_animation       {},           // アニメーション
	 m_animPath        { animPath }  //アニメーションのパス
{}
//デストラクタ
LightAttack::~LightAttack()
{}
//初期化関数
void LightAttack::Initialize(GameContext& gameContext)
{
	//DirectXのデバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//キャラクターモデルの作成
	m_characterModel = m_character->GetModel();
	//ボーン用のトランスフォーム配列を生成する
	m_drawBone = DirectX::ModelBone::MakeArray(m_characterModel->bones.size());
	
	//アニメーションの作成
	m_animation       = std::make_unique<DX::AnimationSDKMESH>();
	//キャラクターのアニメーションの読み込み
	m_animation->Load(m_animPath.c_str());
	//キャラクターモデルをバインドする
	m_animation->Bind(*m_character->GetModel());
	//アニメーションの開始時間を設定
	m_animation->SetAnimTime(0.0f);
	//アニメーションの終了時間を設定
	m_animation->SetEndTime(0.5f);
}

//状態開始時の初期化関数
void LightAttack::OnEnter()
{
	//消費スタミナ
	 int staminaCost = 5;

	if (!m_character->UseStamina(staminaCost)){
		m_character->ChangeState(m_character->GetIdlingState());
		return;
	}

	m_animation->SetAnimTime(0.0f);
	m_combRequest = false;
	m_canAcceptCombo = false;

	//当たり判定をすべて✓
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
void LightAttack::Update(GameContext& gameContext, float elapsedTime)
{
	//マウス
	auto mouseTracker = gameContext.mouseTracker;

	//アニメーションの時間
	float currentTime = static_cast<float>(m_animation->GetAnimTime());
	//アニメーションの終了時間
	float endTime = static_cast<float>(m_animation->GetEndTime());

	//右手の当たり判定の球
	auto attackCollision = m_character->GetAttackCollision(0);

	//アニメーションが終了するまでに左クリックをしたら
	if (currentTime >= endTime * 0.2f && currentTime<= endTime * 0.9f){
		//プレイヤーの場合
		if (dynamic_cast<Player*>(m_character)){
			if (mouseTracker.leftButton == DirectX::Mouse::ButtonStateTracker::PRESSED){
				//コンボをつなげられるようにする
				m_combRequest = true;
			}
		}
		//敵の場合
		else if (dynamic_cast<Enemy*>(m_character)){
			//敵の場合はコンボを常につなげられるようにする
			m_combRequest = true;
		}
	}

	if (currentTime < endTime)m_animation->Update(elapsedTime);
	else{
		if (attackCollision)attackCollision->SetIsActive(false);
		//trueならパンチ２へ状態を変更できるようにする
		if (m_combRequest){
			//パンチ2へ状態を変更する
			m_character->ChangeState(m_character->GetLightAttack2());
		}
		else{
			//待機状態へ変更する
			m_character->ChangeState(m_character->GetIdlingState());
		}

		//アニメーションの時間を0に戻す
		m_animation->SetAnimTime(0.0f);

		//コンボできない状態にする
		m_combRequest = false;
		return;
	}

	if (attackCollision){
		if (currentTime >= endTime*0.2f && currentTime<=endTime*0.6f){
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
void LightAttack::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//キャラクタースキンの描画
	m_character->GetModel()->DrawSkinned(context, *m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}
//当たり判定の更新関数
void LightAttack::UpdateCollision()
{
	//ボーンの位置を取得
	DirectX::SimpleMath::Matrix animBoneMatrix = m_drawBone[m_rightHandBone];
	//ボーンの位置を更新する
	DirectX::SimpleMath::Matrix boneMatrix = animBoneMatrix * m_world;
	//右手の位置の中心
	DirectX::SimpleMath::Vector3 rightHandPosition(
		boneMatrix._41,
		boneMatrix._42,
		boneMatrix._43
		);
	//当たり判定
	auto attackCollision = m_character->GetAttackCollision(0);
	//右手の位置を更新する
	if (attackCollision){
		attackCollision->Update(rightHandPosition);
	}
}