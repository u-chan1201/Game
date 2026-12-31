//-----------------------------------------------------------------------------//
//
// @File：BehaviorTreeSendBlockMessage.h
// 
// @Name：阿部佑竜
//
// @Date：2026/7/27
//
// ビヘイビアツリー（敵AIの攻撃する動きのメッセージを送るクラス）
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include <vector>
#include"Abe/Message/Messanger.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"

class Enemy;

//防御メッセージを送るクラス
class BehaviorTreeSendBlockMessage : public BehaviorTreeNode
{
public:
	//コンストラクタ
	BehaviorTreeSendBlockMessage(Enemy* enemy, Player* player,float distanceThresHold);
	//防御の動きメッセージを送る処理を実行する関数
	NodeStatus Tick()override;
private:
	//敵
	Enemy* m_enemy;
	//プレイヤー
	Player* m_player;

	//距離の判定
	float m_distanceThresHold;
};