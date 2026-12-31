//-----------------------------------------------------------------------------//
//
// @File：EnemyAI.h
// 
// @Name：阿部佑竜
//
// @Date：2026/10/08
//
// 敵の動きを確率動かすためのクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"Abe/Message/Message.h"

class Enemy;
class Player;
class PlayerActionCounter;
class BehaviorTreeNode;

class EnemyAI
{
public:
	//コンストラクタ
	EnemyAI(Enemy* enemy);
	//デストラクタ
	~EnemyAI();
	//初期化関数
	void Initialize();
	//ビヘイビアツリーを組み立てる関数
	void BuildBehaviorTree();
	//更新関数
	void Update(float elapsedTime);
	//乱数を取得する関数
	int RollPercent();

	//プレイヤーの行動回数を管理するクラスを取得する関数
	PlayerActionCounter* GetPlayerActionCounter()const { return m_playerActionCounter.get(); }
private:
	//敵
	Enemy* m_enemy;

	//プレイヤーの行動回数を管理するクラス
	std::unique_ptr<PlayerActionCounter> m_playerActionCounter;
	//ビヘイビアツリー
	std::shared_ptr<BehaviorTreeNode> m_behaviorTreeNode;
};

