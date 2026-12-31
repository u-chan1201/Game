//-----------------------------------------------------------------------------//
//
// @File：BehaviorTreeSelector.h
// 
// @Name：阿部佑竜
//
// @Date：2026/7/28
//
// ビヘイビアツリーセレクター（敵AIの行動を選択するクラス）
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include <vector>
#include"Abe/Message/Messanger.h"
#include"Abe/BehaviorTreeNode/BehaviorTreeNode.h"

//ビヘイビアツリーの行動を選択するクラス
class BehaviorTreeSelector : public BehaviorTreeNode
{
public:
	//子ノードを追加
	void AddChild(std::shared_ptr<BehaviorTreeNode> child) { m_children.push_back(child); }
	//敵の行動を選択処理を実行する関数
	NodeStatus Tick()override;
private:
	//子ノードを管理する変数
	std::vector<std::shared_ptr<BehaviorTreeNode>> m_children;
};
