#pragma once
#include"Abe/GameContext.h"

class Character;

class DebugStamina
{
public:

	DebugStamina();
	~DebugStamina();

	void Initialize(GameContext& gameContext);
	void Render(GameContext& gameContext, Character* player, Character* enemy);

private:

	std::unique_ptr<DirectX::SpriteBatch>m_spriteBatch;
	std::unique_ptr<DirectX::SpriteFont>m_spriteFont;


};

