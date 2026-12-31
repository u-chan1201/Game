//-----------------------------------------------------------------------------//
//
// @File：TPSCamera.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/15
//
// カメラ制御
// 
//-----------------------------------------------------------------------------//
#pragma once
#include"pch.h"
#include"Abe/GameContext.h"
#include "Abe/Player/Player.h"

class Player;

class TPSCamera
{
public:
	//コンストラクタ
	TPSCamera();
	//デストラクタ
	~TPSCamera();
	//初期化関数
	void Initialize(GameContext& gameContext);
	//更新関数
	void Update(GameContext& gameContext);
	
	//ビュー行列の取得
	DirectX::SimpleMath::Matrix GetViewMatrix()const { return m_view; }
	//視点を取得する関数
	DirectX::SimpleMath::Vector3 GetEye()const { return m_eye; }
	//視点を設定する関数
	void SetEye(DirectX::SimpleMath::Vector3 eye) { 
		m_eye = eye; 
		//カメラの設定
		m_view = DirectX::SimpleMath::Matrix::CreateLookAt(m_eye, m_target, DirectX::SimpleMath::Vector3::Up);
	}
	//注視点を取得する関数
	DirectX::SimpleMath::Vector3 GetTarget()const { return m_target; }
	//横回転を取得する関数
	float GetYaw() const { return m_yaw; }
	//回転を取得する関数
	const DirectX::SimpleMath::Quaternion& GetRotation()const { return m_rotation; }
	
	//プレイヤーを設定する関数
	void SetPlayer(Player* player) { m_player = player; }
private:
	//ビュー行列
	DirectX::SimpleMath::Matrix m_view;
	//視点
	DirectX::SimpleMath::Vector3 m_eye;
	//注視点
	DirectX::SimpleMath::Vector3 m_target;
	//回転
	DirectX::SimpleMath::Quaternion m_rotation;

	//プレイヤー
	Player* m_player;

	float m_yaw;
	float m_pitch;
};

