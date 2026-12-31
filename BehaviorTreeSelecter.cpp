#include "pch.h"
#include "BehaviorTreeSelecter.h"

//敵の行動を選択処理を実行する関数
NodeStatus BehaviorTreeSelector::Tick()
{
	//すべての子ノードを確認する
	for (auto& chiled : m_children){
		//子ノードを順番に実行する
		NodeStatus status = chiled->Tick();
		//Failureじゃないなら
		if (status != NodeStatus::Failure)return status;
	}
	//全部だめなら失敗
	return NodeStatus::Failure;
}
