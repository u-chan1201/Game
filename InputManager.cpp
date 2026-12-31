#include "pch.h"
#include "InputManager.h"

class Messanger;

//コンストラクタ
InputManager::InputManager()
	:m_keyBoardTracker    {}, //キーボード
	 m_buttonStateTracker {}, //マウス
	 m_messanger          { nullptr } //メッセージを送る	
{}
//デストラクタ
InputManager::~InputManager()
{}
//初期化関数
void InputManager::Initialize(GameContext& gameContext)
{
	//ボタンをリセットする
	m_keyBoardTracker.Reset();
	m_buttonStateTracker.Reset();
}
//更新関数
void InputManager::Update(GameContext& gameContext, float elapsedTime)
{
	//キーボード
	auto keyBoard = gameContext.keyBoardState;
	//キーボードトラッカー
	auto keyBoardTracker = gameContext.keyBoardTrack;
	//マウスを取得
	auto mouseTracker = gameContext.mouseTracker;

	//動いたかどうか
	bool m_isMove = false;

	// ===== 入力したらメッセージを送る処理 ===== //

	//左クリックを押したら
	if (mouseTracker.leftButton == true && !keyBoard.LeftShift){
		m_messanger->Notify(Message::MessageID::PLAYER_LIGHTATTACK1);
		return;
	}
	//右クリックを押したら
	if (mouseTracker.rightButton == true){
		//ガードへ通知を送る
		m_messanger->Notify(Message::MessageID::PLAYER_BLOCK);
		return;
	}
	//左クリックと左シフトを押したら
	if (mouseTracker.leftButton == true && keyBoard.LeftShift){
		//パンチ1へ通知を送る
		m_messanger->Notify(Message::MessageID::PLAYER_HEAVYATTACK);
		return;
	}
	//Wキーを押したら
	if (keyBoard.W){
		//走るへ通知を送る
		m_messanger->Notify(Message::MessageID::PLAYER_RUNNING);
		m_isMove = true;
		return;
	}
	//Sキーを押したら
	if (keyBoard.S){
		//BACKWALKへ通知を送る
		m_messanger->Notify(Message::MessageID::PLAYER_BACKWALK);
		m_isMove = true;
		return;
	}
	//Aキーを押したら
	if (keyBoard.A){
		//LEFTWALKへ通知を送る
		m_messanger->Notify(Message::MessageID::PLAYER_LEFTWALK);
		m_isMove = true;
		return;
	}
	//Dキーを押したら
	if (keyBoard.D){
		//BACKWALKへ通知を送る
		m_messanger->Notify(Message::MessageID::PLAYER_RIGHTWALK);
		m_isMove = true;
		return;
	}
	//Spaceキーを押したら
	if (keyBoardTracker->IsKeyPressed(DirectX::Keyboard::Space)){
		//GUARDへ通知を送る
		m_messanger->Notify(Message::MessageID::PLAYER_BACKSTEP);
		m_isMove = true;
		return;
	}
	//初期の状態を「待機状態」にする
	m_messanger->Notify(Message::PLAYER_IDLING);
}
//メッセンジャーの設定
void InputManager::SetMessanger(Messanger* messanger)
{
	m_messanger = messanger;
}

