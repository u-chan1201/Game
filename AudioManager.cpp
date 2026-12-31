#include "pch.h"
#include "AudioManager.h"
#include"Abe/Message/Messanger.h"

//コンストラクタ
AudioManager::AudioManager()
	:m_audioEngine{} //オーディオエンジン
	,m_sound      {} //音声
{}
AudioManager::~AudioManager()
{
	if (m_audioEngine)m_audioEngine->Reset();
}
//初期化関数
void AudioManager::Initialize()
{
	//オーディオエンジンの作成
	m_audioEngine = std::make_unique<DirectX::AudioEngine>();

	//パンチが当たったときの音の読み込み
	m_sound[Message::MessageID::SE_LightAttack_HIT] = std::make_unique<DirectX::SoundEffect>(m_audioEngine.get(), L"Resources/Sound/SE/LightAttack.wav");
	//パンチ2が当たったときの音の読み込み
	m_sound[Message::MessageID::SE_LightAttack2_HIT] = std::make_unique<DirectX::SoundEffect>(m_audioEngine.get(), L"Resources/Sound/SE/LightAttack2.wav");
	//キックが当たったときの音の読み込み
	m_sound[Message::MessageID::SE_SMASH_HIT] = std::make_unique<DirectX::SoundEffect>(m_audioEngine.get(), L"Resources/Sound/SE/Smash.wav");
	//	強攻撃が当たったときの音の読み込み
	m_sound[Message::MessageID::SE_HEAVYATTACK_HIT] = std::make_unique<DirectX::SoundEffect>(m_audioEngine.get(), L"Resources/Sound/SE/HeavyAttack.wav");
	//ガードしたときの音の読み込み
	m_sound[Message::MessageID::SE_BLOCK] = std::make_unique<DirectX::SoundEffect>(m_audioEngine.get(), L"Resources/Sound/SE/Block.wav");
	//パリィに成功したときの音の読み込み
	m_sound[Message::MessageID::SE_PARRY] = std::make_unique<DirectX::SoundEffect>(m_audioEngine.get(), L"Resources/Sound/SE/Parry.wav");
}
//通知を受け取る関数
void AudioManager::OnMessageAccepted(Message::MessageID messageID)
{
	//音声を見つける
	auto it = m_sound.find(messageID);

	if (it != m_sound.end() && it->second){
		//SEを再生する
		it->second->Play();
	}
}
//更新関数
void AudioManager::Update()
{
	//更新する
	if (m_audioEngine){
		//音の更新
		m_audioEngine->Update();
	}
}