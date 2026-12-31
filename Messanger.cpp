#include "pch.h"
#include "Messanger.h"

//オブザーバーを登録する関数
void Messanger::AddObserver(IStateObserver* observer)
{
	m_istateObservers.push_back(observer);
}
//状態を破棄する関数
void Messanger::RemoveObserver(IStateObserver* observer)
{
	//オブザーバーがnullptrなら週s量
	if (observer == nullptr)return;
	//状態を削除
	m_istateObservers.erase(
		std::remove(m_istateObservers.begin(), m_istateObservers.end(), observer),
		m_istateObservers.end());
}
//IStateObserver通知をする関数
void Messanger::Notify(Message::MessageID messageID)
{
	//オブザーバーのすべてをチェック
	for (auto obs : m_istateObservers){
		//状態を変更する
		obs->OnMessageAccepted(messageID);
	}
}
