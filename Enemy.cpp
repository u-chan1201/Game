#include "pch.h"
#include "Enemy.h"
#include "Abe/Player/Player.h"
#include "Abe/Parameter/Parameter.h"
#include "Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeSelecter.h"
#include "Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeSequence.h"
#include "Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeSendActionMessage.h"
#include "Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeLookAtPlayer.h"
#include "Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeSendBlockMessage.h"
#include "Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeConditionAction.h"

//コンストラクタ
Enemy::Enemy()
	:Character{                 
		Parameter::ENEMY_POSITION , //敵の位置
		Parameter::SPEED,           //移動速度
		Parameter::SCALE,           //敵の大きさ
		Parameter::ENEMY_MAXHP,     //敵の最大体力
		Parameter::ENEMY_HP,        //敵の体力
		Parameter::MAXSTAMINA,      //敵の最大スタミナ
		Parameter::STAMINA,         //敵のスタミナ
		Parameter::ENEMY_MODEL      //敵のモデル
},      
	m_player    { nullptr},         //プレイヤー
	m_messageID {}                  //敵の状態
{
	//敵のアニメーションモデルの設定
	SetAnimPrefix(L"Enemy_");
}

//デストラクタ
Enemy::~Enemy()
{}

//初期化関数
void Enemy::Initialize(GameContext& gameContext)
{
	//それぞれの状態の初期化
	InitializeState(gameContext);
	//初期状態を「待機」状態にする
	ChangeState(GetIdlingState());

	//敵AIの作成
	m_enemyAI = std::make_unique<EnemyAI>(this);
	m_enemyAI->Initialize();
}

//メッセージ
void Enemy::OnMessageAccepted(Message::MessageID messageID)
{
	//取得したステートの変数
	Move* currentState = GetState();
	//パンチのアニメーションが流れている間強制的に通知を切る処理
	if (currentState == GetLightAttack() ||
		currentState == GetLightAttack2() ||
		currentState == GetSmash() ||
		currentState == GetHeavyAttack() ||
		currentState == GetStundUp() ||
		currentState == GetDown() ||
		currentState == GetBackStep() ||
		currentState == GetHitReaction() ||
		currentState == GetSideHitReaction()||
		currentState == GetParry()||
		currentState == GetParryReaction()
		)return;

	//敵の状態
	switch (messageID)
	{
	case Message::MessageID::ENEMY_IDLING:
		ChangeState(GetIdlingState());//プレイヤーを「待機」状態
		break;
	case Message::MessageID::ENEMY_RUNNING:
		ChangeState(GetRunningState());
		break;
	case Message::MessageID::ENEMY_RIGHTWALK:
		ChangeState(GetRightWalking());
		break;
	case Message::MessageID::ENEMY_LEFTWALK:
		ChangeState(GetLeftWalking());
		break;
	case Message::MessageID::ENEMY_BACKWALK:
		ChangeState(GetBackWalking());
		break;
	case Message::MessageID::ENEMY_BLOCK:
		ChangeState(GetBlockingState());
		break;
	case Message::MessageID::ENEMY_LIGHTATTACK1:
		ChangeState(GetLightAttack());
		break;
	case Message::MessageID::ENEMY_LIGHTATTACK2:
		ChangeState(GetLightAttack2());
		break;
	case Message::MessageID::ENEMY_SMASH:
		ChangeState(GetSmash());
		break;
	case Message::MessageID::ENEMY_HEAVYATTACK:
		ChangeState(GetHeavyAttack());
		break;
	case Message::MessageID::ENEMY_STUNDUP:
		ChangeState(GetStundUp());
		break;
	case Message::MessageID::ENEMY_DOWN:
		ChangeState(GetDown());
		break;
	case Message::MessageID::ENEMY_BACKSTEP:
		ChangeState(GetBackStep());
		break;
	case Message::MessageID::ENEMY_HITREACTION:
		ChangeState(GetHitReaction());
		break;
	case Message::MessageID::ENEMY_SIDEHITREACTION:
		ChangeState(GetSideHitReaction());
		break;
	case Message::MessageID::ENEMY_PARRY:
		ChangeState(GetParry());
		break;
	case Message::MessageID::ENEMY_PARRYREACTION:
		ChangeState(GetParryReaction());
		break;
	default:
		break;
	}
}

//更新関数
void Enemy::Update(GameContext& gameContext, float elapsedTime)
{	
	//死亡したら終了
	if (IsDead())return;

	//敵AIの更新
	m_enemyAI->Update(elapsedTime);
	//ビヘイビアツリーの更新
	if (m_behaviorTreeNode)m_behaviorTreeNode->Tick();

	//スタミナの回復時間
	UpdateStamina(elapsedTime);

	//それぞれの状態の更新
	UpdateState(gameContext, elapsedTime);
	//ワールド行列
	GetWorld() = DirectX::SimpleMath::Matrix::CreateScale( GetScale() ) * 
		         DirectX::SimpleMath::Matrix::CreateFromYawPitchRoll(GetYaw(), 0.0f, 0.0f) * 
		         DirectX::SimpleMath::Matrix::CreateTranslation( GetPosition());
}

//描画関数
void Enemy::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//体力が0になったら終了
	if (IsDead())return;

	//それぞれの状態の描画
	RenderState(gameContext, view, projection);
}

//ビヘイビアツリーを組み立てる関数
void Enemy::BuildBehaviorTree()
{
	m_enemyAI->BuildBehaviorTree();
}

//敵の状態を変更する関数
void Enemy::ChangeState(Move* nextmove)
{
	if (GetState() == nextmove) return;
	//敵の現在の状態
	Character::ChangeState(nextmove);
}


