//-----------------------------------------------------------------------------//
//
// @File：GameContext.h
// 
// @Name：阿部佑竜
//
// @Date：2026/6/04
//
// DirectXでよく使う物をまとめたヘッダー
// 
//-----------------------------------------------------------------------------//
#pragma once
#include <pch.h>

//ゲームコンテキストの構造体
struct GameContext
{
	//ステップタイマー
	DX::StepTimer* stepTimer;
	//デバイス
	ID3D11Device* device;
	//デバイスコンテキスト
	ID3D11DeviceContext* context;
	//コモンステート
	DirectX::CommonStates* commonStates;
	//デバイスリソーシーズ
	DX::DeviceResources* deviceResources;
	//キーボード
	DirectX::Keyboard* keyBoard;
	//マウス
	DirectX::Mouse* mouse;
	//キーボードトラック
	DirectX::Keyboard::KeyboardStateTracker* keyBoardTrack;
	//キーボードステート
	DirectX::Keyboard::State keyBoardState;
	//マウスステート
	DirectX::Mouse::State mouseState;
	DirectX::Mouse::ButtonStateTracker mouseTracker;
};