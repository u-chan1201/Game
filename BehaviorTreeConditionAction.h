//-----------------------------------------------------------------------------//
//
// @File：BehaviorTreeConditionAction.h
// 
// @Name：阿部佑竜
//
// @Date：2026/10/12
//
// EnemyAIで選択された動きかどうか判定するクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Abe/Message/Messanger.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"

class Player;
class Enemy;

class BehaviorTreeConditionAction : public BehaviorTreeNode
{
public:
	//コンストラクタ
	BehaviorTreeConditionAction(Enemy* enemy, Message::MessageID targetAction);
	//敵が選択した動きかどうかを判別処理を実行する関数
	NodeStatus Tick()override;

private:
	//敵
	Enemy* m_enemy;

	//メッセージ
	Message::MessageID m_targetAction;
};
