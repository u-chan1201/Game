//-----------------------------------------------------------------------------//
//
// @File：BehaviorTreeSendActionMessage.h
// 
// @Name：阿部佑竜
//
// @Date：2026/7/27
//
// ビヘイビアツリー（敵AIの攻撃する動きのメッセージを送り実行するクラス）
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include <vector>
#include"Abe/Message/Messanger.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"

class Enemy;

//メッセージを送るクラス
class BehaviorTreeSendActionMessage : public BehaviorTreeNode
{
public:
	//コンストラクタ
	BehaviorTreeSendActionMessage(Enemy* enemy, Message::MessageID messageID);
	//動きのメッセージを送る処理を実行する関数
	NodeStatus Tick()override;
private:

	//敵
	Enemy* m_enemy;

	//メッセージID
	Message::MessageID m_messageID;
};