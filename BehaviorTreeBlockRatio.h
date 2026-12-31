//-----------------------------------------------------------------------------//
//
// @File：BehaviorTreeBlockRatio.h
// 
// @Name：阿部佑竜
//
// @Date：2026/12/8
//
// プレイヤーの防御の割合が指定値以上のとき成功
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Abe/Message/Messanger.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"

class EnemyAI;

//EnemyAIで選択された動きか動か判定するクラス
class BehaviorTreeBlockRatio : public BehaviorTreeNode
{
public:
	//コンストラクタ
	BehaviorTreeBlockRatio(EnemyAI* ai, float minRatio);
		
	//敵が選択した動きかどうかを判別処理を実行する関数
	NodeStatus Tick()override;
private:

	//AI
	EnemyAI* m_ai;

	//メッセージ
	float m_minRatio;
};
