#include "pch.h"
#include "BehaviorTreeConditionAction.h"
#include "Abe/Enemy/Enemy.h"
#include"Abe/Player/Player.h"
#include"Abe/Enemy/EnemyAI.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"

//コンストラクタ
BehaviorTreeConditionAction::BehaviorTreeConditionAction(Enemy* enemy, Message::MessageID targetAction)
	: m_enemy       { enemy  },       //敵
	m_targetAction { targetAction } //相手の行動
{
}

NodeStatus BehaviorTreeConditionAction::Tick()
{
	//敵またはプレイヤーがいないなら終了
	if (!m_enemy || !m_enemy->GetEnemyAI())return NodeStatus::Failure;

	//プレイヤー
	Player* player = m_enemy->GetPlayer();
	if (!player)return NodeStatus::Failure;

	//敵とプレイヤーの距離
	const float distance = DirectX::SimpleMath::Vector3::Distance(
		m_enemy->GetPosition(), 
		player->GetPosition()
	);

	//行動する範囲
	static constexpr float actionRange = 1.0f;
	
	switch (m_targetAction){
	case Message::ENEMY_RUNNING:
	case Message::ENEMY_RIGHTWALK:
	case Message::ENEMY_LEFTWALK:
	case Message::ENEMY_BACKWALK:
		return distance > actionRange ? NodeStatus::Success : NodeStatus::Failure;
	case Message::ENEMY_BLOCK:
	case Message::ENEMY_LIGHTATTACK1:
	case Message::ENEMY_LIGHTATTACK2:
	case Message::ENEMY_SMASH:
	case Message::ENEMY_HEAVYATTACK:
	case Message::ENEMY_PARRY:
		return distance <= actionRange ? NodeStatus::Success : NodeStatus::Failure;
	default:
		return NodeStatus::Failure;
	}
}
