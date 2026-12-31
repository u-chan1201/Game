//-----------------------------------------------------------------------------//
//
// @File：PlayerActionCounter.h
// 
// @Name：阿部佑竜
//
// @Date：2026/11/25
//
// ビヘイビアツリー（プレイヤーのアクションメッセージを受け取るクラス）
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Abe/Observer/IStateObserver.h"

class PlayerActionCounter : public IStateObserver
{
public:
	//コンストラクタ
	PlayerActionCounter();
	//メッセージを受け取る関数
	void OnMessageAccepted(Message::MessageID messageID) override;
public:
	//直前の履歴
	float GetRatio(Message::MessageID messageID)const;

	//メッセージがどれくらい連続しているか
	int GetStreak(Message::MessageID messageID)const;

	//弱攻撃の割合
	float GetLightAttackRatio() const;
	//強攻撃の割合
	float GetHeavyAttackRatio() const;
	//ガードの割合
	float GetBlockRatio() const;

	//弱攻撃が何回連続しているかどうか
	int GetLightAttackStreak()const;
	//強攻撃が何回連続しているかどうか
	int GetHeavyAttackStreak()const;
private:
	//弱攻撃
	static bool IsLightAttack(Message::MessageID id);
	//強攻撃
	static bool IsHeavyAttack(Message::MessageID id);
	//防御
	static bool IsBlock(Message::MessageID id);
private:

	//履歴最大件数
	  size_t MAX_HISTORY;
	//履歴最小件数
	  size_t MIN_HISTORY;

	//プレイヤーの行動履歴
	std::vector<Message::MessageID> m_history;

	//最後に通知したメッセージ
	Message::MessageID m_lastMessage;
};