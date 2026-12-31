#include "pch.h"
#include "BehaviorTreeLightAttackStreak.h"
#include"Abe/Enemy/EnemyAI.h"
#include "Abe/PlayerActionCounter/PlayerActionCounter.h"

//コンストラクタ
BehaviorTreeLightAttackStreak::BehaviorTreeLightAttackStreak(EnemyAI* ai, int minStreak)
	:m_ai { ai },
	m_minStreak { minStreak }
{}

NodeStatus BehaviorTreeLightAttackStreak::Tick()
{
	//敵またはプレイヤーがいないなら終了
	if (!m_ai || !m_ai->GetPlayerActionCounter())return NodeStatus::Failure;

	//弱攻撃の連続回数が指定回数以上なら
	if (m_ai->GetPlayerActionCounter()->GetLightAttackStreak() >= m_minStreak){
		//成功
		return NodeStatus::Success;
	}
	//それ以外は失敗
	return NodeStatus::Failure;
}
