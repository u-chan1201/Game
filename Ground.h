//-----------------------------------------------------------------------------//
//
// @File：Ground.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/03
//
// ゲームの地面の作成
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"Abe/GameContext.h"
//グラウンドクラス
class Ground
{
public:
	//コンストラクタ
	Ground(GameContext& gameContext);
	//デストラクタ
	~Ground();
	//描画関数
	void Render(
		GameContext& gameContext, 
		DirectX::SimpleMath::Matrix view, 
		DirectX::SimpleMath::Matrix proj);
private:

	//ワールド行列
	DirectX::SimpleMath::Matrix m_world;
	//共通ステートへのポインタ
	DirectX::CommonStates* m_states;

	//ベーシックエフェクトへのポインタ
	std::unique_ptr<DirectX::BasicEffect>m_basicEffect;
	//頂点座標へのポインタ
	std::unique_ptr<DirectX::PrimitiveBatch<DirectX::VertexPositionTexture>> m_primitiveBatch;
	//入力レイアウト
	Microsoft::WRL::ComPtr<ID3D11InputLayout>m_inputLayout;
	//テクスチャ
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>m_texture;
};

