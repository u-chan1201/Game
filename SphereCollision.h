//-----------------------------------------------------------------------------//
//
// @File：Character.h
// 
// @Name：阿部佑竜
//
// @Date：2026/8/05
//
// 球の当たり判定を取るクラス
// 
//-----------------------------------------------------------------------------//

#pragma once
#include"pch.h"
#include "Abe/GameContext.h"

class SphereCollision
{
public:
	//コンストラクタ
	SphereCollision();
	//デストラクタ
	~SphereCollision();
	//更新関数
	void Update(const DirectX::SimpleMath::Vector3& bonePosition);
public:
	//バウンディングスフィアを取得する関数
	const DirectX::BoundingSphere& GetBoundingSphere()const { return m_boundingSphere; }
	//球の半径を取得する関数
	 float GetRadius()const { return m_radius; }
	//攻撃中を取得する関数
	 bool GetIsActive() const { return m_isActive; }
	//攻撃中を設定する関数
	void SetIsActive(bool isActive) 
	{
		m_isActive = isActive; 
		//攻撃判定がオフになったら自動的にヒットフラグもリセットする
		if (!m_isActive){
			//攻撃を二回目するときに当たり判定を機能できる
			m_hasHit = false;
		}
	}

	//攻撃ステート中を取得する関数
	 bool GetHasHit()const { return m_hasHit; }
	//攻撃ステートを設定する関数
	void SetHasHit(bool hasHit) { m_hasHit = hasHit; }
private:
	//球の衝突判定
	DirectX::BoundingSphere m_boundingSphere;
	//球の半径
	float m_radius;

	//攻撃発生時だけ
	bool m_isActive;
	//攻撃中かどうか
	bool m_hasHit;
};

