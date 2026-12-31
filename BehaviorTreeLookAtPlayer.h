//-----------------------------------------------------------------------------//
//
// @File：BehaviorTreeLookAtPlayer.h
// 
// @Name：阿部佑竜
//
// @Date：2026/7/27
//
// 敵がプレイヤーのいる方向に向く処理
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include <vector>
#include"Abe/Message/Messanger.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"

class Player;
class Enemy;

//敵とプレイヤーがどれだけはなれているかのクラス
class BehaviorTreeLookAtPlayer : public BehaviorTreeNode
{
public:
	//コンストラクタ
	BehaviorTreeLookAtPlayer(Enemy* enemy, Player* player);
	//敵がプレイヤーのいる位置を向く処理を実行する関数
	NodeStatus Tick()override;
private:
	//敵
	Enemy* m_enemy;
	//プレイヤー
	Player* m_player;
};
