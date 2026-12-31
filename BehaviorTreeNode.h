//-----------------------------------------------------------------------------//
//
// @File：BehaviorTree.h
// 
// @Name：阿部佑竜
//
// @Date：2026/7/27
//
// ビヘイビアツリーの親クラス
// 
//-----------------------------------------------------------------------------//
#pragma once

//ノードの状態
enum class NodeStatus
{
	Success,
	Failure,
};

class BehaviorTreeNode
{
public:
	//デストラクタ
	virtual  ~BehaviorTreeNode() = default;
	//更新関数
	virtual NodeStatus Tick() = 0;
};