#pragma once
#include "Abe/Player/Player.h"

class AABBCollision
{
public:
	//コンストラクタ
	AABBCollision();
	//デストラクタ
	~AABBCollision();
	//更新関数
	void Update(Character* character);
public:

	//バウンディングボックスを取得する関数
	const DirectX::BoundingBox& GetBoundingBox()const { return m_boundingBox; }
	//球の半径を取得する関数
	const DirectX::SimpleMath::Vector3& GetScale() { return m_scale; }

	//攻撃中を取得する関数
	const bool GetIsActive() { return m_isActive; }
	//攻撃中を設定する関数
	void SetIsActive(bool isActive) { m_isActive = isActive; }

	//当たり判定の可視化を取得する関数
	const bool GetIsVisible() { return m_isVisible; }
	//当たり判定の可視化を設定する関数
	void SetIsVisible(bool isVisible) { m_isVisible = isVisible; }
private:
	//バウンディングボックス
	DirectX::BoundingBox m_boundingBox;
	//大きさ
	DirectX::SimpleMath::Vector3 m_scale;

	//攻撃発生時だけ
	bool m_isActive;
	//デバッグ可視化
	bool m_isVisible;
};

