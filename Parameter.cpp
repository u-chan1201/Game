#include "pch.h"
#include "Parameter.h"

 //プレイヤーの初期位置
 const DirectX::SimpleMath::Vector3 Parameter::PLAYER_POSITION = { 0.0f,0.0f,2.0f };
 //敵の初期位置
 const DirectX::SimpleMath::Vector3 Parameter::ENEMY_POSITION = { 0.0f,0.0f, -3.0f };

 //キャラクターの移動速度
 const float Parameter::SPEED = 1.0f;
 //キャラクターのモデルの大きさ
 const float Parameter::SCALE = 0.01f;

 //プレイヤーの体力
 const int Parameter::PLAYER_HP = 160;
 //プレイヤーの最大体力
 const int Parameter::PLAYER_MAXHP = 160;

 //敵の体力
 const int Parameter::ENEMY_HP = 200;
 //敵の最大体力
 const int Parameter::ENEMY_MAXHP = 200;

 //体力バーの位置
 const DirectX::SimpleMath::Vector2 Parameter::HPBAR_POSITION = { 550.0f,600.0f };
 //体力バーの幅
 const float Parameter::HPBAR_WIDTH = 300.0f;
 //体力バーの立幅
 const float Parameter::HPBAR_HEIGHT = 60.0f;

 //スタミナ
 const int Parameter::STAMINA = 100;
 //最大スタミナ
 const int Parameter::MAXSTAMINA = 100;

 //プレイヤーのモデル
 const std::wstring Parameter::PLAYER_MODEL = L"Resources/SDKmesh/Player.sdkmesh";
 //敵のモデル
 const std::wstring Parameter::ENEMY_MODEL = L"Resources/SDKmesh/Enemy.sdkmesh";