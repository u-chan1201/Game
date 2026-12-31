#include "pch.h"
#include "Abe/Enemy/Enemy.h"
#include "Abe/Player/Player.h"
#include "Abe/Collision/CollisionManager.h"
#include "BehaviorTreeSendBlockMessage.h"

//コンストラクタ
BehaviorTreeSendBlockMessage::BehaviorTreeSendBlockMessage(Enemy* enemy, Player* player, float distanceThresHold)
	:m_enemy{ enemy },     //敵
	m_player{ player },    //プレイヤー
	m_distanceThresHold{ distanceThresHold }//距離の判定
{}

//防御の動きメッセージを送る処理を実行する関数
NodeStatus BehaviorTreeSendBlockMessage::Tick()
{
	if (!m_enemy)return NodeStatus::Failure;

	//プレイヤーと敵の位置の距離を調べる
	float distance = DirectX::SimpleMath::Vector3::Distance(
		m_player->GetPosition(), 
		m_enemy->GetPosition()
	);
	//指定した距離よりも離れていたら
	if (distance > m_distanceThresHold) {
		//失敗
		return NodeStatus::Failure;
	}
	//プレイヤーの状態を取得する変数
	Move* playerState = m_player->GetState();
	//攻撃しているかどうかの変数
	bool IsAttacking = (playerState == m_player->GetLightAttack() ||
		                playerState == m_player->GetLightAttack2()||
		                playerState == m_player->GetSmash()
		);
	//攻撃中なら
	if (IsAttacking){
		//成功
		return NodeStatus::Success;
	}
	//失敗
	return NodeStatus::Failure;
}
