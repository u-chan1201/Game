#include "pch.h"
#include "AABBCollision.h"

//コンストラクタ
AABBCollision::AABBCollision()
	: m_boundingBox {},                //バウンディングボックス
	  m_scale       { 0.3f,1.0f,0.3f}, //大きさ
	  m_isActive    { false },         //攻撃中かどうか
	  m_isVisible   { false }		  //可視化のON・OFF
{
	//バウンディングボックスの中心の位置
	m_boundingBox.Center = { 0.0f,1.0f,0.0f };
	//バウンディングボックスの大きさの設定
	m_boundingBox.Extents = m_scale;
}

//デストラクタ
AABBCollision::~AABBCollision()
{}

//更新関数
void AABBCollision::Update(Character* character)
{
	//プレイヤーの高さ
	const  DirectX::SimpleMath::Vector3 playerHeight = DirectX::SimpleMath::Vector3(0.0f, 1.0f, 0.0f);
	//キャラクターの中心
	m_boundingBox.Center = character->GetPosition() + playerHeight;
	//半径を反映
	m_boundingBox.Extents = m_scale;
}
