//-----------------------------------------------------------------------------//
//
// @File：CollisionManager.h
// 
// @Name：阿部佑竜
//
// @Date：2026/8/25
//
// 球とボックスの当たり判定の処理を行うクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"Abe/Collision/SphereCollision.h"
#include"Abe/Collision/AABBCollision.h"

class Wall;
class EffectManager;

class CollisionManager
{
public:
	//コンストラクタ
	CollisionManager();
	//デストラクタ
	~CollisionManager();
	//衝突判定
	bool CheckHit(
		const SphereCollision& sphereCollision,
		const AABBCollision& aabbCollision
	);
	//衝突判定後の関数
	bool CollisionHandling(
		Character* attacker,
		Character* target,
		 SphereCollision& sphereCollision,
		const AABBCollision& aabbCollision
	);
	//壁の衝突判定後の関数
	void CollisionWall(
		Character* character,
		const Wall& wall,
		const DirectX::SimpleMath::Vector3& prevPosition
	);
	//壁の衝突判定後の関数
	void CollisionCharacter(
		Character* player,
		Character* enemy,
		const DirectX::SimpleMath::Vector3& prevPlayerPosition,
		const DirectX::SimpleMath::Vector3& prevEnemyPosition
	);
	//カメラと壁の衝突判定の関数
	void CollisionCamera(TPSCamera* tpsCamera, Character* character, const Wall& wall);

	//メッセンジャーのポインタを設定する
	void SetMessanger(Messanger* messanger) { m_messanger = messanger; }
	//エフェクトのポインタを設定する
	void SetEffectManager(EffectManager* effectManager) { m_effectManager = effectManager; }
private:
	//メッセンジャー
	Messanger* m_messanger;

	//エフェクトマネージャー
	EffectManager* m_effectManager;
};