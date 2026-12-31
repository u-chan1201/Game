//-----------------------------------------------------------------------------//
//
// @File：IStateObserver.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/30
//
// オブザーバークラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include "Abe/Message/Message.h"

//オブザーバークラス
class IStateObserver
{
public:
	//ステートを受け取る関数
	virtual void OnMessageAccepted(Message::MessageID messageID) = 0;
};