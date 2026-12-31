#include "pch.h"
#include "EnemyAI.h"
#include"Abe/Enemy/Enemy.h"
#include"Abe/Player/Player.h"
#include "Abe/PlayerActionCounter/PlayerActionCounter.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"
#include"Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeSelecter.h"
#include"Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeSequence.h"
#include"Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeSendActionMessage.h"
#include"Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeLookAtPlayer.h"
#include"Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeConditionAction.h"
#include"Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeBlockRatio.h"
#include"Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeHeavyAttackStreak.h"
#include"Abe/BehaviorTreeNode/BehaviorTree/BehaviorTreeLightAttackStreak.h"
#include<random>

//コンストラクタ
EnemyAI::EnemyAI(Enemy* enemy)
	:m_enemy  { enemy }    //敵
{}
//デストラクタ
EnemyAI::~EnemyAI()
{}

//初期化関数
void EnemyAI::Initialize()
{
	//プレイヤーのアクションカウンターを作成
	m_playerActionCounter = std::make_unique<PlayerActionCounter>();
}

//ビヘイビアツリーを組み立てる関数
void EnemyAI::BuildBehaviorTree()
{
	//プレイヤーを取得する
	Player* player = m_enemy->GetPlayer();

	//ビヘイビアツリーを作成
	std::shared_ptr<BehaviorTreeSelector> root = std::make_shared<BehaviorTreeSelector>();

	// ==== 敵がガードする状態 ==== //
	std::shared_ptr<BehaviorTreeSequence>blockSequence = std::make_shared<BehaviorTreeSequence>();

	blockSequence->AddChild(std::make_shared<BehaviorTreeConditionAction>(
		m_enemy,
		Message::MessageID::ENEMY_BLOCK));
	//弱攻撃がどれくらい連続しているか
	blockSequence->AddChild(std::make_shared<BehaviorTreeLightAttackStreak>(
		this,
		2));
	//プレイヤーの方を見る
	blockSequence->AddChild(std::make_shared<BehaviorTreeLookAtPlayer>(
		m_enemy,
		player));
	//ガードの状態へ変更する
	blockSequence->AddChild(std::make_shared<BehaviorTreeSendActionMessage>(
		m_enemy,
		Message::MessageID::ENEMY_BLOCK));

	// ===== 敵の「弱攻撃」する処理 ===== //
	std::shared_ptr<BehaviorTreeSequence>lightattackSequence = std::make_shared<BehaviorTreeSequence>();

	lightattackSequence->AddChild(std::make_shared<BehaviorTreeConditionAction>(
		m_enemy,
		Message::MessageID::ENEMY_LIGHTATTACK1));
	//攻撃するメッセージを送る処理
	lightattackSequence->AddChild(std::make_shared<BehaviorTreeSendActionMessage>(
		m_enemy,
		Message::MessageID::ENEMY_LIGHTATTACK1));

	// ==== 敵が強攻撃をする状態 ==== //
	std::shared_ptr<BehaviorTreeSequence>heavyAttackSequence = std::make_shared<BehaviorTreeSequence>();
	
	heavyAttackSequence->AddChild(std::make_shared<BehaviorTreeConditionAction>(
		m_enemy,
		Message::MessageID::ENEMY_HEAVYATTACK));
	//プレイヤーの防御する割合を調べる
	heavyAttackSequence->AddChild(std::make_shared<BehaviorTreeBlockRatio>(
		this,
		0.3f));
	//プレイヤーの方を見る
	heavyAttackSequence->AddChild(std::make_shared<BehaviorTreeLookAtPlayer>(
		m_enemy,
		player));
	//強攻撃状態へメッセージを送る処理
	heavyAttackSequence->AddChild(std::make_shared<BehaviorTreeSendActionMessage>(
		m_enemy,
		Message::MessageID::ENEMY_HEAVYATTACK));

	// ===== 敵がプレイヤーを追跡する処理 =====
	std::shared_ptr<BehaviorTreeSequence> chaseSequence = std::make_shared<BehaviorTreeSequence>();

	chaseSequence->AddChild(std::make_shared<BehaviorTreeConditionAction>(
		m_enemy,
		Message::MessageID::ENEMY_RUNNING));

	//敵がプレイヤーのいる方向を見る処理
	chaseSequence->AddChild(std::make_shared<BehaviorTreeLookAtPlayer>(
		m_enemy,
		player));

	//走る動きのメッセージを送る処理
	chaseSequence->AddChild(std::make_shared<BehaviorTreeSendActionMessage>(
		m_enemy,
		Message::MessageID::ENEMY_RUNNING));

	//攻撃処理から順番に行動する
	root->AddChild(blockSequence);
	root->AddChild(heavyAttackSequence);
	root->AddChild(lightattackSequence);
	root->AddChild(chaseSequence);
	//現在の動き
	m_behaviorTreeNode = root;
}

//更新関数
void EnemyAI::Update(float elapsedTime)
{
	if (m_behaviorTreeNode)m_behaviorTreeNode->Tick();
}


