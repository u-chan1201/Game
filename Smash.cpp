#include "pch.h"
#include "Smash.h"
#include"Abe/Collision/CollisionManager.h"

//コンストラクタ
Smash::Smash(Character* character, const std::wstring& animPath)
	:m_world         {},           // ワールド行列
	 m_position      {},	       // 位置
	 m_scale         {},	       // 大きさ
	 m_quaternion    {},           // クォータニオン
	 m_rotationSpeed {},           // 回転速度
	 m_boneCount     {},           // キャラクターの骨の数
	 m_rightLegBone  (14),         // 右手のボーン番号
	 m_character     { character },// キャラクター
	 m_characterModel{ nullptr },  // モデル
	 m_drawBone      {},           // キャラクターのボーン
	 m_animation     {},           // アニメーション
	 m_animPath      { animPath }  //アニメーションのパス
{}
//デストラクタ
Smash::~Smash()
{}
//初期化関数
void Smash::Initialize(GameContext& gameContext)
{
	//DirectXのデバイスを取得する
	auto device = gameContext.deviceResources->GetD3DDevice();

	//キャラクターモデルの作成
	m_characterModel = m_character->GetModel();
	//ボーン用のトランスフォーム配列を生成する
	m_drawBone = DirectX::ModelBone::MakeArray(m_characterModel->bones.size());

	//アニメーションの作成
	m_animation     = std::make_unique<DX::AnimationSDKMESH>();
	//キャラクターのアニメーションの読み込み
	m_animation->Load(m_animPath.c_str());
	//キャラクターモデルをバインドする
	m_animation->Bind(*m_character->GetModel());
	//アニメーションの開始時間を設定
	m_animation->SetAnimTime(0.0f);
	//アニメーションの終了時間を設定
	m_animation->SetEndTime(0.5f);
}
//状態開始時の初期化関数
void Smash::OnEnter()
{
	//アニメーションの開始時間の設定
	m_animation->SetAnimTime(0.0f);
	
	//消費スタミナ
	int staminaCost = 15;
	//スタミナの消費
	m_character->UseStamina(staminaCost);

	for (auto& attackCollision : m_character->GetAttackCollisions()){
		if (attackCollision){
			attackCollision->SetHasHit(false);
			attackCollision->SetIsActive(false);
		}
	}

	//キャラクターモデルのボーン数
	m_boneCount = m_characterModel->bones.size();

	//モデルにアニメーションを適用する
	m_animation->Apply(*m_characterModel, m_boneCount, m_drawBone.get());
	//スキン変形用行列を適用する
	m_animation->ApplySkinMatrix(*m_characterModel, m_boneCount, m_drawBone.get());
	//ワールド行列
	m_world = m_character->GetWorld();
}
//更新関数
void Smash::Update(GameContext& gameContext, float elapsedTime)
{
	//アニメーションの時間
	float currentTime = static_cast<float>(m_animation->GetAnimTime());
	//アニメーションの終了時間
	float endTime = static_cast<float>(m_animation->GetEndTime());

	//攻撃の当たり判定
	auto attackCollsion = m_character->GetAttackCollision(0);

	//アニメーションが終わる時間よりも短い場合
	if (currentTime < endTime){
		//アニメーションの更新
		m_animation->Update(elapsedTime);
	}
	else{
		//アニメーション終了時
		if (attackCollsion)attackCollsion->SetIsActive(false);
		
		//アニメーションの時間を0からスタート
		m_animation->SetAnimTime(0.0f);
		//キャラクターの状態を「待機」状態にする
		m_character->ChangeState(m_character->GetIdlingState());
		return;
	}
	//当たり判定の切り替え
	if (attackCollsion){
		if (currentTime >= endTime * 0.2f && currentTime <= endTime * 0.6f){
			//攻撃判定を表示する
			attackCollsion->SetIsActive(true);
		}
		else{
			//表示しない
			attackCollsion->SetIsActive(false);
		}
	}

	//キャラクターモデルのボーンの数を取得
	m_boneCount = m_characterModel->bones.size();

	//モデルにアニメーションを適用する
	m_animation->Apply(*m_characterModel, m_boneCount, m_drawBone.get());
	//当たり判定の更新する処理
	UpdateCollision();
	//スキン変形用行列を適用する
	m_animation->ApplySkinMatrix(*m_characterModel, m_boneCount, m_drawBone.get());
	//ワールド行列
	m_world = m_character->GetWorld();
}
//描画関数
void Smash::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//キャラクタースキンの描画
	m_character->GetModel()->DrawSkinned(context, *m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}
//当たり判定を更新する関数
void Smash::UpdateCollision()
{
	//アニメーションのボーンの位置
	DirectX::SimpleMath::Matrix animBoneMatrix = m_drawBone[m_rightLegBone];
	//ボーンマトリックス
	DirectX::SimpleMath::Matrix boneMatrix = animBoneMatrix * m_world;
	//右足の中心位置の設定
	DirectX::SimpleMath::Vector3 rightLegPosition(
		boneMatrix._41,
		boneMatrix._42,
		boneMatrix._43
	);

	//右足の当たり判定
	auto attackCollision = m_character->GetAttackCollision(0);
	if (attackCollision){
		//右足の位置を更新する
		attackCollision->Update(rightLegPosition);
	}
}