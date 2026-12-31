//-----------------------------------------------------------------------------//
//
// @File：InputManager.h
// 
// @Name：阿部佑竜
//
// @Date：2026/7/24
//
//  入力処理を行うクラス
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Abe/Message/Messanger.h"
#include"Abe/GameContext.h"

class InputManager 
{
public:
	//コンストラクタ
	InputManager();
	//デストラクタ
	~InputManager();
	//初期化関数
	void Initialize(GameContext& gameContext);
	//更新関数
	void Update(GameContext& gameContext, float elapsedTime);
	//メッセージを設定する関数
	void SetMessanger(Messanger* messanger);
	//マウスを取得する関数
	const DirectX::Mouse::ButtonStateTracker& GetMouseState() { return m_buttonStateTracker; }
private:
	//キーボード
	DirectX::Keyboard::KeyboardStateTracker m_keyBoardTracker;
	//マウス
	DirectX::Mouse::ButtonStateTracker m_buttonStateTracker;

	//メッセージを送る
	Messanger* m_messanger;
};