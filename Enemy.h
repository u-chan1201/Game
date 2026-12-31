//-----------------------------------------------------------------------------//
//
// @File：Enemy.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/15
//
// 敵の動きを管理するクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"

#include "Abe/Character/Character.h"
#include "Abe/GameContext.h"
#include "Abe/Move/Move.h"
#include "Abe/Message/Message.h"
#include "Abe/Observer/IStateObserver.h"
#include "Abe/Message/Messanger.h"
#include "Abe/BehaviorTreeNode/BehaviorTreeNode.h"
#include"Abe/Enemy/EnemyAI.h"

//敵クラス
class Enemy : public Character, public Messanger
{
public:
	//コンストラクタ
	Enemy();
	//デストラクタ
	~Enemy();
	//初期化関数
	void Initialize(GameContext& gameContext)override;
	//メッセージの取得
	void OnMessageAccepted(Message::MessageID messageID);
	//更新関数
	void Update(GameContext& gameContext, float elapsedTime)override;
	//描画関数
	void Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)override;
	//ビヘイビアツリーを組み立てる関数
	void BuildBehaviorTree();
	//状態を変更する関数
	void ChangeState(Move* nextmove);

	//プレイヤーを取得
	Player* GetPlayer() { return m_player; }
	//プレイヤーの設定
	void SetPlayer(Player* player) { m_player = player; }

	//敵AIを取得する関数
	EnemyAI* GetEnemyAI()const { return m_enemyAI.get(); }
private:
	//プレイヤー
	Player* m_player;
	
	//メッセージID
	Message::MessageID m_messageID;

	//ビヘイビアツリー
	std::shared_ptr<BehaviorTreeNode> m_behaviorTreeNode;
	//敵のAI
	std::unique_ptr<EnemyAI>m_enemyAI;
};