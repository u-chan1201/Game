#include "pch.h"
#include "SphereCollision.h"

//コンストラクタ
SphereCollision::SphereCollision()
	:m_boundingSphere {},        //バウンディングスフィア
	 m_radius         { 0.2f },  //球の半径
	 m_isActive       { false }, //攻撃中かどうか
	 m_hasHit         { false } //攻撃
{
	//中心の位置
	m_boundingSphere.Center = { 0.0f,-5.0f,0.0f };
	//半径を設定
	m_boundingSphere.Radius = m_radius;
}

//デストラクタ
SphereCollision::~SphereCollision()
{}

//更新関数
void SphereCollision::Update(const DirectX::SimpleMath::Vector3& bonePosition)
{
	//バウンディングスフィアの手・足の骨の位置
	m_boundingSphere.Center = bonePosition;
}
