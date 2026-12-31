#pragma once
#include<unordered_map>
#include"Abe/Observer/IStateObserver.h"

class AudioManager:public IStateObserver
{
public:
	//コンストラクタ
	AudioManager();
	//デストラクタ
	~AudioManager();
	//初期化関数
	void Initialize();
	//通知を受け取る処理
	void OnMessageAccepted(Message::MessageID messageID) override;
	//更新関数
	void Update();
private:
	//オーディオエンジン
	std::unique_ptr<DirectX::AudioEngine> m_audioEngine;
	//メッセージIDと音データを管理する
	std::unordered_map<Message::MessageID, std::unique_ptr<DirectX::SoundEffect>>m_sound;
};