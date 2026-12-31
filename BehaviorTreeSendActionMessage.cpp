#include "pch.h"
#include"Abe/Enemy/Enemy.h"
#include "BehaviorTreeSendActionMessage.h"

//コンストラクタ
BehaviorTreeSendActionMessage::BehaviorTreeSendActionMessage(Enemy* enemy, Message::MessageID messageID)
	:m_enemy     { enemy },     //敵
	m_messageID  { messageID } //メッセージID
{

}

//動きのメッセージを送る処理を実行する関数
NodeStatus BehaviorTreeSendActionMessage::Tick()
{
	if (!m_enemy)return NodeStatus::Failure;
	//敵にメッセージを送る
	m_enemy->OnMessageAccepted(m_messageID);
	//成功
	return NodeStatus::Success;
}
