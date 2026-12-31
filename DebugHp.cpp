#include "pch.h"
#include "DebugHp.h"
#include"Abe/Character/Character.h"

DebugHp::DebugHp()
{
}

DebugHp::~DebugHp()
{
}

void DebugHp::Initialize(GameContext& gameContext)
{
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	auto device = gameContext.deviceResources->GetD3DDevice();

	m_spriteBatch = std::make_unique<DirectX::SpriteBatch>(context);

	m_spriteFont = std::make_unique<DirectX::SpriteFont>(device, L"Resources\\Font\\Font.spritefont");
}

void DebugHp::Render(GameContext& gameContext, Character* player, Character* enemy)
{
	if (!m_spriteBatch || !m_spriteFont) { return; }
	
	RECT viewport = gameContext.deviceResources->GetOutputSize();
	float screenWidth = static_cast<float>(viewport.right - viewport.left);

	m_spriteBatch->Begin();
	
	// 1. プレイヤーのHP（画面左上）
	if (player)
	{
		std::wstring playerStr = L"PLAYER HP: " + std::to_wstring(player->GetHp()) + L" / " + std::to_wstring(player->GetMaxHp());
		m_spriteFont->DrawString(
			m_spriteBatch.get(),
			playerStr.c_str(),
			DirectX::XMFLOAT2(20.0f, 20.0f),
			DirectX::Colors::Green
		);
	}

	// 2. 敵のHP（画面右上）
	if (enemy)
	{
		std::wstring enemyStr = L"ENEMY HP: " + std::to_wstring(enemy->GetHp()) + L" / " + std::to_wstring(enemy->GetMaxHp());

		// 文字の長さを取得して右詰めに配置
		DirectX::SimpleMath::Vector2 textSize = m_spriteFont->MeasureString(enemyStr.c_str());
		float posX = screenWidth - textSize.x - 20.0f;

		m_spriteFont->DrawString(
			m_spriteBatch.get(),
			enemyStr.c_str(),
			DirectX::XMFLOAT2(posX, 20.0f),
			DirectX::Colors::Red
		);
	}

	m_spriteBatch->End();
}
