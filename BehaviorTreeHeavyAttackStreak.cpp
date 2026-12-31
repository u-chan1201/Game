#include "pch.h"
#include "BehaviorTreeHeavyAttackStreak.h"
#include"Abe/Enemy/EnemyAI.h"
#include "Abe/PlayerActionCounter/PlayerActionCounter.h"

//コンストラクタ
BehaviorTreeHeavyAttackStreak::BehaviorTreeHeavyAttackStreak(EnemyAI* ai, int minStreak)
	:m_ai { ai },
	m_minStreak { minStreak }
{}

//プレイヤーの強攻撃が指定回数以上連続しているか判定する
NodeStatus BehaviorTreeHeavyAttackStreak::Tick()
{
	//敵またはプレイヤーがいないなら終了
	if (!m_ai || !m_ai->GetPlayerActionCounter())return NodeStatus::Failure;

	//強攻撃の連続回数が指定回数以上なら
	if (m_ai->GetPlayerActionCounter()->GetHeavyAttackStreak() >= m_minStreak){
		//成功
		return NodeStatus::Success;
	}
	//それ以外は失敗
	return NodeStatus::Failure;
}
