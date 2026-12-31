#include "pch.h"
#include "Character.h"
#include "Abe/Move/Idling.h"
#include "Abe/Move/Running.h"
#include "Abe/Move/Blocking.h"
#include "Abe/Move/BackWalking.h"
#include "Abe/Move/LeftWalking.h"
#include "Abe/Move/RightWalking.h"
#include "Abe/Move/LightAttack.h"
#include "Abe/Move/LightAttack2.h"
#include "Abe/Move/Smash.h"
#include "Abe/Move/HeavyAttack.h"
#include "Abe/Move/Down.h"
#include "Abe/Move/BackStep.h"
#include "Abe/Move/StundUp.h"
#include "Abe/Move/HitReaction.h"
#include "Abe/Move/SideHitReaction.h"
#include "Abe/Move/Parry.h"
#include "Abe/Move/ParryReaction.h"
#include "Abe/Collision/CollisionManager.h"
#include "Abe/Collision/AABBCollision.h"
#include "Abe/Collision/SphereCollision.h"

//コンストラクタ
Character::Character(
	 DirectX::SimpleMath::Vector3 position,
	 const float& speed, 
	 const float& scale, 
	 const int& maxHp, 
	 const int& hp ,
	 const int& maxStamina,
	 const int& stamina,
	 const std::wstring& modelDirectory
)
	: m_currentState  {},           //キャラクターの状態
	 m_tpsCamera     { nullptr  }, //TPSCamera
	 m_position      { position }, //キャラクターの位置
	 m_velocity      { speed    }, //キャラクターの速度
	 m_rotation      {},           //キャラクターの回転
	 m_rotationSpeed {},           //キャラクターの回転速度
	 m_scale         { scale    }, //キャラクターの大きさ
	 m_yaw           { 0.0f     }, //キャラクターの横回転
	 m_maxHp         { maxHp    }, //最大体力
	 m_hp            { hp       }, //体力
	 m_maxStamina    { maxStamina },
	 m_stamina       { stamina },
	 m_isExhausted   {false},
	 m_staminaDelayTimer {0.0f},
	 m_staminaRemainder {0.0f},
	 m_modelDirectory { modelDirectory }
{}
//デストラクタ
Character::~Character()
{}

//状態を初期化する関数
void Character::InitializeState(GameContext& gameContext)
{
	//デバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//キャラクターモデルの作成
	m_characterModel = std::make_unique<DirectX::Model>();

	//エフェクトファクトリーの作成
	m_effectFactory = std::make_unique<DirectX::EffectFactory>(device);
	//テクスチャを設定する
	m_effectFactory->SetDirectory(L"Resources/SDKmesh");
	
	//コモンステートの作成
	m_states = std::make_unique<DirectX::CommonStates>(device);

	//キャラクターモデルの作成
	m_characterModel = DirectX::Model::CreateFromSDKMESH(
		device,
		m_modelDirectory.c_str(),
		*m_effectFactory,
		DirectX::ModelLoader_Clockwise | DirectX::ModelLoader_IncludeBones
	);
	//ボーンの設定
	m_drawBone = DirectX::ModelBone::MakeArray(m_characterModel->bones.size());

	//キャラクターの待機状態を作成
	m_characterIdling = std::make_unique<Idling>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"Idling.sdkmesh_anim");
	m_characterIdling->Initialize(gameContext);
	//キャラクターの走る状態を作成
	m_characterRunning = std::make_unique<Running>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"Running.sdkmesh_anim");
	m_characterRunning->Initialize(gameContext);
	//キャラクターの防御状態を作成
	m_characterBlocking = std::make_unique<Blocking>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"Blocking.sdkmesh_anim");
	m_characterBlocking->Initialize(gameContext);
	//キャラクターの後ろへ歩く状態
	m_characterBackWalking = std::make_unique<BackWalking>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"BackWalking.sdkmesh_anim");
	m_characterBackWalking->Initialize(gameContext);
	//キャラクターの右へ歩く状態
	m_characterRightWalking = std::make_unique<RightWalking>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"RightWalking.sdkmesh_anim");
	m_characterRightWalking->Initialize(gameContext);
	//キャラクターの左へ歩く状態
	m_characterLeftWalking = std::make_unique<LeftWalking>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"LeftWalking.sdkmesh_anim");
	m_characterLeftWalking->Initialize(gameContext);
	//キャラクターの弱攻撃状態
	m_characterLightAttack = std::make_unique<LightAttack>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"LightAttack.sdkmesh_anim");
	m_characterLightAttack->Initialize(gameContext);
	//キャラクターの弱攻撃2状態
	m_characterLightAttack2 = std::make_unique<LightAttack2>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"LightAttack2.sdkmesh_anim");
	m_characterLightAttack2->Initialize(gameContext);
	//キャラクターの飛ばす攻撃状態
	m_characterSmash = std::make_unique<Smash>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"Smash.sdkmesh_anim");
	m_characterSmash->Initialize(gameContext);
	//キャラクターの強攻撃状態
	m_characterHeavyAttack = std::make_unique<HeavyAttack>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"HeavyAttack.sdkmesh_anim");
	m_characterHeavyAttack->Initialize(gameContext);
	//キャラクターの立ち上がる状態の作成
	m_characterStundUp = std::make_unique<StundUp>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"StundUp.sdkmesh_anim");
	m_characterStundUp->Initialize(gameContext);
	//キャラクターの倒れる状態の作成
	m_characterDown = std::make_unique<Down>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"Down.sdkmesh_anim");
	m_characterDown->Initialize(gameContext);
	//キャラクターの避ける状態の作成
	m_characterBackStep = std::make_unique<BackStep>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"BackStep.sdkmesh_anim");
	m_characterBackStep->Initialize(gameContext);
	//キャラクターの攻撃が当たった状態の作成
	m_characterHitReaction = std::make_unique<HitReaction>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"HitReaction.sdkmesh_anim");
	m_characterHitReaction->Initialize(gameContext);
	//キャラクターの横から攻撃が当たったときの状態の作成
	m_characterSideHitReaction = std::make_unique<SideHitReaction>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"SideHitReaction.sdkmesh_anim");
	m_characterSideHitReaction->Initialize(gameContext);
	//キャラクターのパリィした状態の作成
	m_characterParry = std::make_unique<Parry>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"Parry.sdkmesh_anim");
	m_characterParry->Initialize(gameContext);
	//キャラクターのパリィされた状態の作成
	m_characterParryReaction = std::make_unique<ParryReaction>(this, L"Resources\\SDKmesh\\" + m_animPrefix + L"ParryReaction.sdkmesh_anim");
	m_characterParryReaction->Initialize(gameContext);

	//初期の状態
	SetState(m_characterIdling.get());

	//キャラクター、オブジェクト用のAABBの生成
	m_bodyCollision = std::make_unique<AABBCollision>();
	//攻撃用のSphereの生成
	m_attackCollision.clear();
	//右手の当たり判定
	m_attackCollision.push_back(std::make_unique<SphereCollision>());
	//左手の当たり判定
	m_attackCollision.push_back(std::make_unique<SphereCollision>());
	//足の当たり判定
	m_attackCollision.push_back(std::make_unique<SphereCollision>());
	//攻撃判定(右手)
	m_attackCollision[0]->SetIsActive(true);
	//攻撃判定(左手)
	m_attackCollision[1]->SetIsActive(true);
	//攻撃判定(左足)
	m_attackCollision[2]->SetIsActive(true);
}

//状態の更新する関数
void Character::UpdateState(GameContext& gameContext, float elapsedTime)
{
	//状態の更新
	if (m_currentState)m_currentState->Update(gameContext, elapsedTime);
	//胴体の位置の更新
	if (m_bodyCollision)m_bodyCollision->Update(this);
}

//状態の描画する関数
void Character::RenderState(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//状態の描画
	m_currentState->Render(gameContext, view, projection);
}

//ダメージを受ける関数
void Character::TakeDamage(int damage)
{
	//ダメージを受ける
	m_hp -= damage;

	//0よりも下になったら体力は0
	if (m_hp < 0) m_hp = 0;
}

//スタミナを消費する関数
bool Character::UseStamina(int stamina)
{
	//現在のスタミナよりも消費スタミナのほうが大きければ消費しない
	if (m_isExhausted || m_stamina <= 0) return false;
	//スタミナを消費する
	LoseStamina(stamina);
	return true;
}

//スタミナを回復する関数
void Character::RecoverStamina(int stamina)
{
	//スタミナを回復する
	m_stamina += stamina;
	//最大値を超えないようにする
	if (m_stamina > m_maxStamina){ m_stamina = m_maxStamina; }
}
//ダメージでスタミナが削られるようにする
void Character::DrainStamina(int stamina)
{
	//スタミナを減らす
	LoseStamina(stamina);
}
//スタミナを毎フレーム回復する
void Character::UpdateStamina(float elapsedTime)
{
	//スタミナを減らした直後は回復以内
	if (m_staminaDelayTimer > 0.0f){
		m_staminaDelayTimer -= elapsedTime;
		return;
	}
	//1秒関あたりの回復量
	float staminaRecoverSecond = 15.0f;
	//経過時間に応じて回復する
	m_staminaRemainder += staminaRecoverSecond * elapsedTime;

	const int wholeAmount = static_cast<int>(m_staminaRemainder);
	if (wholeAmount){
		m_staminaRemainder -= static_cast<float>(wholeAmount);
		RecoverStamina(wholeAmount);
	}
	//全回復したらスタミナ切れが終わる
	if (m_stamina >= m_maxStamina){
		m_isExhausted = false;
	}
}
//スタミナを減らす処理
void Character::LoseStamina(int stamina)
{
	m_stamina = (std::max)(0, m_stamina - stamina);
	//スタミナを消費してから回復するまでの時間
	float staminaRecoverDelay = 1.0f;
	//減らしたら少しの間回復しない
	m_staminaDelayTimer = staminaRecoverDelay;
	if (m_stamina<= 0){
		m_isExhausted = true;
	}
}