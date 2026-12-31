#include "pch.h"
#include"Abe/Player/Player.h"
#include"Abe/Enemy/Enemy.h"
#include "BehaviorTreeLookAtPlayer.h"

//コンストラクタ
BehaviorTreeLookAtPlayer::BehaviorTreeLookAtPlayer(Enemy* enemy, Player* player)
	: m_enemy  { enemy  }, //敵
	  m_player { player } //プレイヤー
	
{}

NodeStatus BehaviorTreeLookAtPlayer::Tick()
{
	//敵またはプレイヤーが存在しなら失敗
	if (!m_enemy || !m_player)return NodeStatus::Failure;

	//プレイヤーと敵の位置を持つ変数
	DirectX::SimpleMath::Vector3 direction = m_player->GetPosition() - m_enemy->GetPosition();
	//移動しても上に行かないようにする
	direction.y = 0.0f;
	//指定距離以内なら
	if (direction.LengthSquared() < 0.0001f){
		//成功
		return NodeStatus::Success;
	}
	//正規化
	direction.Normalize();

	//横回転
	float yaw = std::atan2f(-direction.x, -direction.z);
	//横回転の設定
	m_enemy->SetYaw(yaw);

	//失敗
	return NodeStatus::Success;
}
