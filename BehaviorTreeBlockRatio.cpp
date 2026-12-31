#include "pch.h"
#include "BehaviorTreeBlockRatio.h"
#include"Abe/Enemy/EnemyAI.h"
#include "Abe/PlayerActionCounter/PlayerActionCounter.h"

//コンストラクタ
BehaviorTreeBlockRatio::BehaviorTreeBlockRatio(EnemyAI* ai, float minRatio)
	:m_ai { ai },
	m_minRatio { minRatio }
{
}

NodeStatus BehaviorTreeBlockRatio::Tick()
{
	//敵またはプレイヤーがいないなら終了
	if (!m_ai || !m_ai->GetPlayerActionCounter())return NodeStatus::Failure;

	//防御の割合が指定値以上なら
	if (m_ai->GetPlayerActionCounter()->GetBlockRatio()>= m_minRatio){
		//成功
		return NodeStatus::Success;
	}
	//それ以外は失敗
	return NodeStatus::Failure;
}
