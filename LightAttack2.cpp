#include "pch.h"
#include "LightAttack2.h"
#include"Abe/Collision/CollisionManager.h"

//コンストラクタ
LightAttack2::LightAttack2(Character* character, const std::wstring& animPath)
	:m_world         {},           // ワールド行列
	 m_position      {},	       // 位置
	 m_velocity      {},	       // 移動
	 m_scale         {},	       // 大きさ
	 m_quaternion    {},           // クォータニオン
	 m_rotationSpeed {},           // 回転速度
	 m_boneCount     {},           // キャラクターの骨の数
	 m_leftHandBone  (44),         //左手のボーン番号
	 m_combRequest   { false },    // コンボのリクエスト
	 m_canAcceptCombo{ false },    //コンボリクエストを受け付けるかどうか
	 m_character     { character },//キャラクター
	 m_characterModel{ nullptr },  // モデル
	 m_drawBone      {},           // キャラクターのボーン
	 m_animation     {},           // アニメーション
	 m_animPath      { animPath }  //アニメーションのパス
{}
//デストラクタ
LightAttack2::~LightAttack2()
{}
//初期化関数
void LightAttack2::Initialize(GameContext& gameContext)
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
	m_animation->SetEndTime(0.3f);
}

//状態開始時の初期化関数
void LightAttack2::OnEnter()
{
	//開始時間を0
	m_animation->SetAnimTime(0.0f);
	//リクエストをしない
	m_combRequest = false;
	//リクエストを受け付けない
	m_canAcceptCombo = false;

	//消費スタミナ
	int staminaCost = 10;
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
void LightAttack2::Update(GameContext& gameContext, float elapsedTime)
{
	//マウス
	auto mouseTracker = gameContext.mouseTracker;

	//アニメーションの時間
	float currentTime = static_cast<float>(m_animation->GetAnimTime());
	//アニメーションの終了時間
	float endTime = static_cast<float>(m_animation->GetEndTime());

	//攻撃の当たり判定
	auto attackCollsion = m_character->GetAttackCollision(1);

	//アニメーションが終了するまでに左クリックをしたら
	if (currentTime >= endTime * 0.2f && currentTime <= endTime * 0.9f){
		//プレイヤーの場合
		if (dynamic_cast<Player*>(m_character)){
			if (mouseTracker.leftButton == DirectX::Mouse::ButtonStateTracker::PRESSED){
				//コンボをつなげられるようにする
				m_combRequest = true;
			}
		}
		//敵の場合
		else if (dynamic_cast<Enemy*>(m_character)){
			//敵の場合はコンボを常につなげられるようにする
			m_combRequest = true;
		}
	}
	//アニメーションが終わる時間よりも短い場合
	if (currentTime < endTime){
		//アニメーションの更新
		m_animation->Update(elapsedTime);
	}
	else{
		//アニメーション終了時
		if (attackCollsion) attackCollsion->SetIsActive(false);
		
		//trueならパンチ２へ状態を変更できるようにする
		if (m_combRequest){
			//パンチ2へ状態を変更する
			m_character->ChangeState(m_character->GetSmash());
		}
		else{
			//待機状態へ変更する
			m_character->ChangeState(m_character->GetIdlingState());
		}

		//コンボできない状態にする
		m_combRequest = false;

		//アニメーションの時間を0からスタート
		m_animation->SetAnimTime(0.0f);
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
void LightAttack2::Render(GameContext& gameContext, DirectX::SimpleMath::Matrix view, DirectX::SimpleMath::Matrix projection)
{
	//デバイスコンテキストの取得
	auto context = gameContext.deviceResources->GetD3DDeviceContext();
	
	//キャラクターの骨の数を取得
	m_boneCount = m_character->GetModel()->bones.size();
	//キャラクタースキンの描画
	m_character->GetModel()->DrawSkinned(context, *m_character->GetCommonStates(), m_boneCount, m_drawBone.get(), m_world, view, projection, false);
}

//当たり判定を更新する関数
void LightAttack2::UpdateCollision()
{
	//アニメーションのボーンの位置
	DirectX::SimpleMath::Matrix animBoneMatrix = m_drawBone[m_leftHandBone];
	//ボーンマトリックス
	DirectX::SimpleMath::Matrix boneMatrix = animBoneMatrix * m_world;
	//左手の中心位置の設定
	DirectX::SimpleMath::Vector3 leftHandPosition(
		boneMatrix._41,
		boneMatrix._42,
		boneMatrix._43
	);

	//左手の当たり判定
	auto attackCollision = m_character->GetAttackCollision(1);
	if (attackCollision){
		//左手の位置を更新する
		attackCollision->Update(leftHandPosition);
	}
}