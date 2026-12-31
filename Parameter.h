#pragma once
#include"pch.h"

class Parameter
{
public:
	//プレイヤーの初期位置
	static const DirectX::SimpleMath::Vector3 PLAYER_POSITION;
	//敵の初期位置
	static const DirectX::SimpleMath::Vector3 ENEMY_POSITION;
	//速度
	static const float SPEED;
	//大きさ
	static const float SCALE;

	//プレイヤーの体力
	static const int PLAYER_HP;
	//プレイヤーの最大体力
	static const int PLAYER_MAXHP;

	//敵の体力
	static const int ENEMY_HP;
	//敵の最大体力
	static const int ENEMY_MAXHP;

	//体力バーの位置
	static const DirectX::SimpleMath::Vector2 HPBAR_POSITION;
	//体力バーの幅
	static const float HPBAR_WIDTH;
	//体力バーの立幅
	static const float HPBAR_HEIGHT;

	//スタミナ
	static const int STAMINA;
	//最大スタミナ
	static const int MAXSTAMINA;

	//プレイヤーのモデル
	static const std::wstring PLAYER_MODEL;
	//敵のモデル
	static const std::wstring ENEMY_MODEL;
};