//-----------------------------------------------------------------------------//
//
// @File：Player.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/15
//
// プレイヤーの動きを管理するクラス
// 
//-----------------------------------------------------------------------------//
#pragma once

#include "pch.h"
#include "Abe/Character/Character.h"
#include "Abe/GameContext.h"
#include "Abe/Move/Move.h"
#include "Abe/Message/Message.h"
#include "Abe/Observer/IStateObserver.h"
#include "Abe/Message/Messanger.h"

//プレイヤークラス
class Player : public Character
{
public:
	//コンストラクタ
	Player();
	//デストラクタ
	~Player();
	//初期化関数
	void Initialize(GameContext& gameContext)override;
	//メッセージの取得
	void OnMessageAccepted(Message::MessageID messageID)override;
	//更新関数
	void Update(GameContext& gameContext, float elapsedTime)override;
	//描画関数
	void Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)override;
	//状態を変更する関数
	void ChangeState(Move* nextmove);

private:

	//メッセージID
	Message::MessageID m_messageID;

	//横回転
	float m_yaw;
};