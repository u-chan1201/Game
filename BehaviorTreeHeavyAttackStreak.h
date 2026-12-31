//-----------------------------------------------------------------------------//
//
// @File：BehaviorTreeHeavyAttackStreak.h
// 
// @Name：阿部佑竜
//
// @Date：2026/12/8
//
// プレイヤーの強攻撃が指定回数以上連続しているとき成功
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Abe/Message/Messanger.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"

class EnemyAI;

//EnemyAIで選択された動きか動か判定するクラス
class BehaviorTreeHeavyAttackStreak : public BehaviorTreeNode
{
public:
	//コンストラクタ
	BehaviorTreeHeavyAttackStreak(EnemyAI* ai, int minStreak);
	//敵が選択した動きかどうかを判別処理を実行する関数
	NodeStatus Tick()override;
private:

	//AI
	EnemyAI* m_ai;

	//メッセージ
	int m_minStreak;
};
