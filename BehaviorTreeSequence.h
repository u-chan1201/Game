//-----------------------------------------------------------------------------//
//
// @File：BehaviorTreeSequence.h
// 
// @Name：阿部佑竜
//
// @Date：2026/7/27
//
// ビヘイビアツリー（敵AIの動きを選択するクラス）
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include <vector>
#include"Abe/Message/Messanger.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"

//ビヘイビアツリーの行動を順番に選択するクラス
class BehaviorTreeSequence : public BehaviorTreeNode
{
public:
	//子ノードを追加する
	void AddChild(std::shared_ptr<BehaviorTreeNode> child) { m_children.push_back(child); }
	//行動を順番に選択する処理を実行する関数
	NodeStatus Tick()override;
private:
	//子ノード
	std::vector<std::shared_ptr<BehaviorTreeNode>> m_children;
};
