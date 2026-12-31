//-----------------------------------------------------------------------------//
//
// @File：Messanger.h
// 
// @Name：阿部佑竜
//
// @Date：2026/7/01
//
// Messageへ送るクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"Abe/Observer/IStateObserver.h"
class Messanger
{
public:
	//オブザーバーを登録する関数
	void AddObserver(IStateObserver* observer);
	//オブザーバーの登録を解除する関数
	void RemoveObserver(IStateObserver* observer);
	//IStateObserver通知をする関数
	void Notify(Message::MessageID messageID);
private:
	//オブザーバー
	std::vector<IStateObserver*> m_istateObservers;
};

