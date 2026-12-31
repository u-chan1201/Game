#include "pch.h"
#include<algorithm>
#include "PlayerActionCounter.h"

//コンストラクタ
PlayerActionCounter::PlayerActionCounter()
	:m_lastMessage { Message::MessageID::PLAYER_IDLING }, //待機状態
	 MAX_HISTORY   { 20 },                                //最大保有履歴数
	 MIN_HISTORY   { 5 }                                  //最小保有履歴数
{}
//プレイヤーのメッセージを受け取る回数を数える関数
void PlayerActionCounter::OnMessageAccepted(Message::MessageID messageID)
{
	switch (messageID){
	case Message::MessageID::PLAYER_IDLING:
		m_lastMessage = messageID;
		return;
		//履歴に記録する行動
	case Message::MessageID::PLAYER_RUNNING:
	case Message::MessageID::PLAYER_RIGHTWALK:
	case Message::MessageID::PLAYER_LEFTWALK:
	case Message::MessageID::PLAYER_BACKWALK:
	case Message::MessageID::PLAYER_BLOCK:
	case Message::MessageID::PLAYER_LIGHTATTACK1:
	case Message::MessageID::PLAYER_LIGHTATTACK2:
	case Message::MessageID::PLAYER_SMASH:
	case Message::MessageID::PLAYER_HEAVYATTACK:
	case Message::MessageID::PLAYER_STUNDUP:
	case Message::MessageID::PLAYER_DOWN:
	case Message::MessageID::PLAYER_BACKSTEP:
	case Message::MessageID::PLAYER_HITREACTION:
	case Message::MessageID::PLAYER_SIDEHITREACTION:
	case Message::MessageID::PLAYER_PARRY:
	case Message::MessageID::PLAYER_PARRYREACTION:
		break;
	default:
		return;
	}

	//直前と同じ行動なら記録しない
	if (messageID == m_lastMessage)return;
	m_lastMessage = messageID;
	//メッセージを追加する
	m_history.push_back(messageID);

	//最大値を超えたら
	if (m_history.size()>MAX_HISTORY)
	{
		//古いメッセージを消す
		m_history.erase(m_history.begin());
	}
}
//履歴の中での割合を返す関数
float PlayerActionCounter::GetRatio(Message::MessageID messageID) const
{
	if (m_history.size() < MIN_HISTORY) return 0.0f;
	
	const auto count = std::count(m_history.begin(), m_history.end(), messageID);
	return static_cast<float>(count) / static_cast<float>(m_history.size());
}

//送られたメッセージが何回連続しているかを返す関数
int PlayerActionCounter::GetStreak(Message::MessageID messageID) const
{
	int streak = 0;

	//履歴の後ろから数える
	for (auto it = m_history.rbegin();it != m_history.rend() && *it == messageID; ++it){
		++streak;
	}
	return streak;
}
//弱攻撃の割合
float PlayerActionCounter::GetLightAttackRatio() const
{
	
	if(m_history.size() < MIN_HISTORY) return 0.0f;

	//弱攻撃を数える
	int count = 0;
	for (auto id : m_history){
		if (IsLightAttack(id)) ++count;
	}
	return static_cast<float>(count) / static_cast<float>(m_history.size());
}

//強攻撃の割合
float PlayerActionCounter::GetHeavyAttackRatio() const
{
	if (m_history.size() < MIN_HISTORY) return 0.0f;

	int count = 0;
	//強攻撃を数える
	for (auto id : m_history){
		if (IsHeavyAttack(id)) ++count;
	}
	return static_cast<float>(count) / static_cast<float>(m_history.size());
}
//防御の割合
float PlayerActionCounter::GetBlockRatio() const
{
	if (m_history.size() < MIN_HISTORY) return 0.0f;

	//回数
	int count = 0;
	//防御の割合を数える
	for (auto id : m_history){
		if (IsBlock(id)) ++count;
	}
	return static_cast<float>(count) / static_cast<float>(m_history.size());
}
//弱攻撃の連続回数
int PlayerActionCounter::GetLightAttackStreak() const
{
	int streak = 0;
	//弱攻撃が何回続けているかを数える
	for (auto it = m_history.rbegin(); it != m_history.rend()&&IsLightAttack(*it);++it){
		++streak;
	}
	return streak;
}
//強攻撃の連続回数
int PlayerActionCounter::GetHeavyAttackStreak() const
{
	int streak = 0;
	// 強攻撃が何回続けているかを数える
	for (auto it = m_history.rbegin(); it != m_history.rend() && IsHeavyAttack(*it);++it){
		++streak;
	}
	return streak;
}
//弱攻撃
bool PlayerActionCounter::IsLightAttack(Message::MessageID id)
{
	return id == Message::MessageID::PLAYER_LIGHTATTACK1||
	       id == Message::MessageID::PLAYER_LIGHTATTACK2||
	       id == Message::MessageID::PLAYER_SMASH;
}
//強攻撃
bool PlayerActionCounter::IsHeavyAttack(Message::MessageID id)
{
	return id == Message::MessageID::PLAYER_HEAVYATTACK;
}
//防御
bool PlayerActionCounter::IsBlock(Message::MessageID id)
{
	return id == Message::MessageID::PLAYER_BLOCK;
}