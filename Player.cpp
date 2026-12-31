#include"pch.h"
#include "Player.h"
#include"Abe/Parameter/Parameter.h"

//コンストラクタ
Player::Player()
	:Character        { 
  Parameter::PLAYER_POSITION,//プレイヤーの位置
  Parameter::SPEED, 		 //プレイヤーの速度
  Parameter::SCALE, 		 //プレイヤーの大きさ
  Parameter::PLAYER_MAXHP, 	 //プレイヤーの最大体力
  Parameter::PLAYER_HP,		 //プレイヤーの体力
  Parameter::MAXSTAMINA,	 //プレイヤーの最大スタミナ
  Parameter::STAMINA,		 //プレイヤーのスタミナ
  Parameter::PLAYER_MODEL	 //プレイヤーのモデル
}, 
	m_messageID      {},           //プレイヤーの状態
	m_yaw            { 0.0f }      //横回転
{
	SetAnimPrefix(L"Player_");
}

//デストラクタ
Player::~Player()
{}

//初期化関数
void Player::Initialize(GameContext& gameContext)
{
	//それぞれの状態の初期化
	 InitializeState(gameContext);
	
	//初期状態を「待機」状態にする
	ChangeState(GetIdlingState());
}

//メッセージ
void Player::OnMessageAccepted(Message::MessageID messageID)
{
	//状態を取得する変数
	Move* currentState = GetState();
	//パンチのアニメーションが流れている間強制的に通知を切る処理
	if (currentState == GetLightAttack() ||
		currentState == GetLightAttack2() ||
		currentState == GetSmash() ||
		currentState == GetHeavyAttack() ||
		currentState == GetStundUp()||
		currentState == GetDown()||
		currentState == GetBackStep()||
		currentState == GetHitReaction()||
		currentState == GetSideHitReaction()||
		currentState == GetParry()||
		currentState == GetParryReaction()
		)return;

	//プレイヤーの状態
	switch (messageID){
	case Message::MessageID::PLAYER_IDLING:
		ChangeState(GetIdlingState()); //プレイヤーを「待機」状態に切り替え
		break;
	case Message::MessageID::PLAYER_RUNNING:
		ChangeState(GetRunningState());//プレイヤーを「走る」状態に切り替え
		break;
	case Message::MessageID::PLAYER_RIGHTWALK:
		ChangeState(GetRightWalking());
		break;
	case Message::MessageID::PLAYER_LEFTWALK:
		ChangeState(GetLeftWalking());
		break;
	case Message::MessageID::PLAYER_BACKWALK:
		ChangeState(GetBackWalking());
		break;
	case Message::MessageID::PLAYER_BLOCK:
		ChangeState(GetBlockingState());
		break;
	case Message::MessageID::PLAYER_LIGHTATTACK1:
		ChangeState(GetLightAttack());
		break;
	case Message::MessageID::PLAYER_LIGHTATTACK2:
		ChangeState(GetLightAttack2());
		break;
	case Message::MessageID::PLAYER_SMASH:
		ChangeState(GetSmash());
		break;
	case Message::MessageID::PLAYER_HEAVYATTACK:
		ChangeState(GetHeavyAttack());
		break;
	case Message::MessageID::PLAYER_STUNDUP:
		ChangeState(GetStundUp());
		break;
	case Message::MessageID::PLAYER_DOWN:
		ChangeState(GetDown());
		break;
	case Message::MessageID::PLAYER_BACKSTEP:
		ChangeState(GetBackStep());
		break;
	case Message::MessageID::PLAYER_HITREACTION:
		ChangeState(GetHitReaction());
		break;
	case Message::MessageID::PLAYER_SIDEHITREACTION:
		ChangeState(GetSideHitReaction());
		break;
	case Message::MessageID::PLAYER_PARRY:
		ChangeState(GetParry());
		break;
	case Message::MessageID::PLAYER_PARRYREACTION:
		ChangeState(GetParryReaction());
		break;
	default:
		break;
	}
}

//更新関数
void Player::Update(GameContext& gameContext, float elapsedTime)
{	
	//死んだら終了
	if (IsDead())return;

	//スタミナの回復時間
	UpdateStamina(elapsedTime);

	//それぞれの状態の更新
	UpdateState(gameContext, elapsedTime);
	//ワールド行列
	 GetWorld() =
		 DirectX::SimpleMath::Matrix::CreateScale(GetScale()) *
		 DirectX::SimpleMath::Matrix::CreateFromYawPitchRoll(GetYaw(), 0.0f, 0.0f) * 
		 DirectX::SimpleMath::Matrix::CreateTranslation(GetPosition());
}

//描画関数
void Player::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//死んだら描画しない
	if (IsDead())return;
	//それぞれの状態の描画
    RenderState(gameContext, view, projection);
}

//プレイヤーの状態を変更する関数
void Player::ChangeState(Move* nextmove)
{
	//プレイヤーの現在の状態
	Character::ChangeState(nextmove);
}
