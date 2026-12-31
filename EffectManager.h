//-----------------------------------------------------------------------------//
//
// @File：EffectManager.h
// 
// @Name：阿部佑竜
//
// @Date：2026/11/25
//
// エフェクトを管理するクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include<unordered_map>
#include<array>
#include "Abe/GameContext.h"
//エフェクトの種類
enum class EffectType
{
	LIGHTATTACK,
	HEAVYATTACK,
	BLOCK,
	Count
};

class EffectManager 
{
public:
	//コンストラクタ
	EffectManager();
	//デストラクタ
	~EffectManager();
	//初期化関数
	void Initialize(GameContext& gameContext);
	//更新関数
	void Update();
	//描画関数
	void Render(const DirectX::SimpleMath::Matrix& view,const DirectX::SimpleMath::Matrix& projection);

	//エフェクトを再生する関数
	Effekseer::Handle Play(EffectType type, const DirectX::SimpleMath::Vector3& position);
private:
	//エフェクトのマトリックス
	static Effekseer::Matrix44 ToEffekseerMatrix(const DirectX::SimpleMath::Matrix& matrix);

	Effekseer::ManagerRef m_effekManager;
	EffekseerRendererDX11::RendererRef m_effekRender;
	
	//エフェクトの配列
	std::array<Effekseer::EffectRef, static_cast<size_t>(EffectType::Count)>m_effects;
};

