#pragma once
#include"pch.h"
#include"Scecne/SceneBase.h"

class SceneManager;
class GameContext;

class TranslationScene : public SceneBase
{
public:
	//コンストラクタ
	TranslationScene(SceneManager* sceneManager,
		std::unique_ptr<SceneBase>oldScene,
		std::unique_ptr<SceneBase>newScene);
	//初期化関数
	void Initialize(GameContext& gameContext) override;
	//更新関数
	void Update(GameContext& gameContext) override;
	//描画関数
	void Render(GameContext& gameContext) override;
private:

	//シーンマネージャー
	SceneManager* m_sceneManager;

	//旧シーン
	std::unique_ptr<SceneBase>m_oldScene;
	//新シーン
	std::unique_ptr<SceneBase>m_newScene;
	
	//スプライトバッチ
	std::unique_ptr<DirectX::SpriteBatch>m_spriteBatch;

	//旧シーン
	Microsoft::WRL::ComPtr<ID3D11Texture2D> m_oldTexture;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_oldRenderTargetView;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>m_oldShaderResourceView;

	//新シーン
	Microsoft::WRL::ComPtr<ID3D11Texture2D> m_newTexture;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_newRenderTargetView;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>m_newShaderResourceView;

	//横
	int m_width;
	//縦
	int m_height;

	float m_time;
	float m_duration;
};