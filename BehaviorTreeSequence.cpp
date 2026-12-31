#include "pch.h"
#include "BehaviorTreeSequence.h"

NodeStatus BehaviorTreeSequence::Tick()
{
	for (auto& chiled : m_children){
		//子ノードを順番に実行する
		NodeStatus status = chiled->Tick();
		//1つでも失敗したら
		if (status != NodeStatus::Success)return status;
	}
	//全部だめなら失敗
	return NodeStatus::Success;
}
