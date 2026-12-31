#include "pch.h"
#include "CollisionManager.h"
#include"Abe/Character/Character.h"
#include"Abe/Player/Player.h"
#include"Abe/Enemy/Enemy.h"
#include"Abe/Move/LightAttack.h"
#include"Abe/Move/LightAttack2.h"
#include"Abe/Move/Smash.h"
#include"Abe/Move/HeavyAttack.h"
#include"Abe/Move/Blocking.h"
#include"Abe/Obstacles/Wall.h"
#include"Abe/Message/Messanger.h"
#include"Abe/Message/Message.h"
#include"Abe/Effect/EffectManager.h"

//コンストラクタ
CollisionManager::CollisionManager()
	:m_messanger     { nullptr }, //メッセンジャー
	m_effectManager { nullptr } //エフェクトマネージャー
{
}

//デストラクタ
CollisionManager::~CollisionManager()
{}

//衝突判定
bool CollisionManager::CheckHit(
	const SphereCollision& sphereCollision,
	const AABBCollision& aabbCollision)
{
	return sphereCollision.GetBoundingSphere().Intersects(aabbCollision.GetBoundingBox());
}

//衝突判定の処理
bool CollisionManager::CollisionHandling(
	Character* attacker,
	Character* target,
	SphereCollision& sphereCollision,
	const AABBCollision& aabbCollision
)
{
	//攻撃判定が出ていないなら処理はしない
	if (!sphereCollision.GetIsActive())return false;
	//攻撃が当たり済みなら処理はしない
	if (sphereCollision.GetHasHit())return false;
	//相手が倒れているとき立ち上がるときは攻撃を食らわない
	if (target->GetState() == target->GetDown() || target->GetState() == target->GetStundUp()){
		return false;
	}
	//球体とボックスが当たっていないなら処理はしない
	if (!CheckHit(sphereCollision,aabbCollision))return false;

	//アニメーションが流れているときに攻撃が当たったら当たり判定をなくす
	auto distributeAttackCollision = [](Character* character)
	{
		for (auto& attackCollision : character->GetAttackCollisions()){
			if (attackCollision)attackCollision->SetIsActive(false);
		}
	};

	//強攻撃かどうか
	bool isHeavyAttack = dynamic_cast<HeavyAttack*>(attacker->GetState()) != nullptr;

	bool isLightAttack = dynamic_cast<LightAttack*>(attacker->GetState()) != nullptr;

	//ガード状態
	Blocking* blockState = dynamic_cast<Blocking*>(target->GetState());

	//攻撃エフェクトの発生位置
	DirectX::SimpleMath::Vector3 lightAttackEffectPosition = { 0.0f,1.2f,0.0f };
	//防御エフェクトの発生位置
	DirectX::SimpleMath::Vector3 blockEffectPosition = { 0.0f,1.2f,0.0f };

	//ガード状態かつパリィの受付時間以内なら
	if (blockState && blockState->IsParryWindowTime()){
		//攻撃を受けない
		target->TakeDamage(0);
		//パリィ状態へ
		target->ChangeState(target->GetParry());
		//攻撃された状態
		attacker->ChangeState(attacker->GetParryReaction());

		//パリィの音を流す
		if (m_messanger)m_messanger->Notify(Message::MessageID::SE_PARRY);
	}

	//ガード中の処理
	if (!isHeavyAttack && target->GetState() == target->GetBlockingState()){
		//攻撃を受けない
		target->TakeDamage(0);

		//ガードしたときの音を流す
		if (m_messanger)m_messanger->Notify(Message::MessageID::SE_BLOCK);
		//パンチが当たったときにエフェクトを流す
		m_effectManager->Play(EffectType::BLOCK, target->GetPosition() + blockEffectPosition); 
	
		//攻撃を防いだら連続で当たらないようにする
		sphereCollision.SetHasHit(true);
		return true;
	}

	//攻撃がパンチの場合
	if (dynamic_cast<LightAttack*>(attacker->GetState())){
		//10ダメージを与える
		target->TakeDamage(10);
		//攻撃を受けた状態に切り替える
		target->ChangeState(target->GetHitReaction());

		//パンチの当たった時のサウンドを流す通知を送る処理
		if (m_messanger){ m_messanger->Notify(Message::MessageID::SE_LightAttack_HIT); }
		//パンチが当たったときにエフェクトを流す
		if (m_effectManager) { m_effectManager->Play(EffectType::LIGHTATTACK, target->GetPosition() + lightAttackEffectPosition); }
	}

	// 攻撃がパンチの場合は倒れる状態へ変更する
	if (dynamic_cast<LightAttack2*>(attacker->GetState())){
		//10ダメージを与える
		target->TakeDamage(12);
		//状態をDownに切り替える
		target->ChangeState(target->GetSideHitReaction());

		//パンチ2の当たった時のSEの通知を送る処理
		if (m_messanger)m_messanger->Notify(Message::MessageID::SE_LightAttack2_HIT);
		//パンチが当たったときにエフェクトを流す
		if (m_effectManager) { m_effectManager->Play(EffectType::LIGHTATTACK, target->GetPosition() + lightAttackEffectPosition); }
	}

	//攻撃がぶっ飛ばすの場合は倒れる状態へ変更する
	if (dynamic_cast<Smash*>(attacker->GetState())){
		//15ダメージを与える
		target->TakeDamage(16);
		//状態をDownに切り替える
		target->ChangeState(target->GetDown());
		
		//キックの当たった時のSEの通知を送る処理
		if (m_messanger)m_messanger->Notify(Message::MessageID::SE_SMASH_HIT);
		//パンチが当たったときにエフェクトを流す
		if (m_effectManager) { m_effectManager->Play(EffectType::LIGHTATTACK, target->GetPosition() + lightAttackEffectPosition); }
	}

	//ダメージを与える処理
	if (dynamic_cast<HeavyAttack*>(attacker->GetState())){
		//20ダメージを与える
		target->TakeDamage(20);
		//スタミナが減る
		target->UseStamina(10);
		//ひるむようにする
		target->ChangeState(target->GetHitReaction());

		//攻撃を防いだら連続で当たらないようにする
		sphereCollision.SetHasHit(true);

		//強攻撃の音を再生
		if (m_messanger)m_messanger->Notify(Message::MessageID::SE_HEAVYATTACK_HIT);
		return true;
	}
	//攻撃が当たらないようにする
	sphereCollision.SetHasHit(true);
	return true;
}

//壁の当たり判定
void CollisionManager::CollisionWall(Character* character, const Wall& wall, const DirectX::SimpleMath::Vector3& prevPosition)
{
	if (!character || !character->GetBodyCollision())return;

	//キャラクタート机のBoundingBoxを取得
	const DirectX::BoundingBox& characterbox = character->GetBodyCollision()->GetBoundingBox();

	//4の壁がプレイヤーに当たっているかすべて確認する
	for (const DirectX::BoundingBox& wallBox : wall.GetBoundingBox()){
		//壁がキャラクターの判定に当たっていたら
		if (characterbox.Intersects(wallBox)){
			//キャラクターの位置を設定する
			character->SetPosition(prevPosition);
			//キャラクターの当たり判定を更新する関数
			character->GetBodyCollision()->Update(character);
		}
	}
}
//キャラクター同士の当たり判定をする関数
void CollisionManager::CollisionCharacter(
	Character* player, 
	Character* enemy, 
	const DirectX::SimpleMath::Vector3& prevPlayerPosition,
	const DirectX::SimpleMath::Vector3& prevEnemyPosition
)
{
	if (!player || !player->GetBodyCollision())return;
	if (!enemy || !enemy->GetBodyCollision())return;

	//プレイヤーの当たり判定ボックス
	const DirectX::BoundingBox& playerbox = player->GetBodyCollision()->GetBoundingBox();
	//敵の当たり判定ボックス
	const DirectX::BoundingBox& enemybox = enemy->GetBodyCollision()->GetBoundingBox();
	//プレイヤーのボックスと敵のボックスが当たったら
	if (playerbox.Intersects(enemybox)){	
		player->SetPosition(prevPlayerPosition);
		//当たり判定の更新をする
		player->GetBodyCollision()->Update(player);
		enemy->SetPosition(prevEnemyPosition);
		//当たり判定の更新をする
		enemy->GetBodyCollision()->Update(enemy);
	}
}
//カメラと壁の当たり判定の関数
void CollisionManager::CollisionCamera(TPSCamera* tpsCamera,Character* character,const Wall& wall)
{
	//ないなら終了
	if (!tpsCamera)return;
	
	if (!character||!character->GetBodyCollision())return;
	
	//カメラの球の衝突範囲
	const float radius = 0.2f;
	const float minDistance = 0.5f;
	const float step = 0.1f;

	//プレイヤーの箱
	DirectX::SimpleMath::Vector3 playerBox = character->GetBodyCollision()->GetBoundingBox().Center;
	//視点
	DirectX::SimpleMath::Vector3 eye = tpsCamera->GetEye();
	//プレイヤーとカメラの向き
	DirectX::SimpleMath::Vector3 dis = eye - playerBox;

	float length = dis.Length();
	if (length < 0.001f)return;
	DirectX::SimpleMath::Vector3 direction = dis / length;

	float safeDistance = std::min(minDistance, length);
	float distance = safeDistance;

	while (distance < length){
		distance = std::min(distance + step, length);

		//カメラの球の位置の設定
		DirectX::BoundingSphere cameraSphere(playerBox + direction * distance, radius);

		//当たっているかどうか
		bool isHit = false;
		for ( const DirectX::BoundingBox& wallBox:wall.GetBoundingBox()){
			if (cameraSphere.Intersects(wallBox)){
				isHit = true;
				break;
			}
		}
		if (isHit) break;
		
		safeDistance = distance;
	}
	if (safeDistance < length){
		tpsCamera->SetEye(playerBox + direction * safeDistance);
	}
}