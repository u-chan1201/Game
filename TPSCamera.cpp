#include "pch.h"
#include "TPSCamera.h"
#include"Abe/InputManager/InputManager.h"

//コンストラクタ
TPSCamera::TPSCamera()
	:m_view     {},
	 m_eye      {},
	 m_target   {},
	 m_rotation { DirectX::SimpleMath::Quaternion::Identity },
	 m_player   { nullptr },
	 m_yaw      { 0.0f },
	 m_pitch    { 0.15f }
{}
//デストラクタ
TPSCamera::~TPSCamera()
{}

//初期化関数
void TPSCamera::Initialize(GameContext& gameContext)
{
	m_yaw = 0.0f;
	m_pitch = 0.15f;
}

//更新関数
void TPSCamera::Update(GameContext& gameContext)
{
	if (!m_player)return;
	
	//マウスの取得 
	DirectX::Mouse::State mouseState= gameContext.mouseState;
	//マウスの感度
	const float sensitivity = 0.002f;
	//横の回転
	m_yaw -= static_cast<float>(mouseState.x) * sensitivity;
	//縦の回転
	m_pitch -= static_cast<float>(mouseState.y) * sensitivity;
	//行き過ぎないように上下を制限
	m_pitch = std::max(-0.2f, std::min(0.6f, m_pitch));
	//回転
	m_rotation = DirectX::SimpleMath::Quaternion::CreateFromYawPitchRoll(m_yaw, m_pitch, 0.0f);

	//プレイヤーの位置
	DirectX::SimpleMath::Vector3 playerPosition = m_player->GetPosition();
	//カメラの位置
	DirectX::SimpleMath::Vector3 localOffset = DirectX::SimpleMath::Vector3(0.7f,1.5f,2.9f);
	
	DirectX::SimpleMath::Vector3 offset = DirectX::SimpleMath::Vector3::Transform(localOffset,m_rotation);
	
	//視点
	m_eye = playerPosition + offset;

	//注視点
	DirectX::SimpleMath::Vector3 targetOffset = DirectX::SimpleMath::Vector3(0.0f, 1.3f, -1.5f);
	DirectX::SimpleMath::Vector3 rotatedTargetOffset = DirectX::SimpleMath::Vector3::Transform(targetOffset, m_rotation);
	m_target = playerPosition + rotatedTargetOffset;

	//ビュー行列
	m_view = DirectX::SimpleMath::Matrix::CreateLookAt(m_eye, m_target, DirectX::SimpleMath::Vector3::Up);
}
