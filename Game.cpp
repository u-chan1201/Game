//
// Game.cpp
//

#include "pch.h"
#include "Game.h"

extern void ExitGame() noexcept;

using namespace DirectX;

using Microsoft::WRL::ComPtr;

Game::Game() noexcept(false)
    :m_gameContext{},
    m_commonStates{},
    m_keyBoardTracker{},
    m_mouse{}
{
    //デバイスリソーシーズの作成
    m_deviceResources = std::make_unique<DX::DeviceResources>();


    //シーンマネージャーの作成
    m_sceneManager = std::make_unique<SceneManager>();

    //ゲームコンテキストの作成
    m_gameContext = std::make_unique<GameContext>();

    m_deviceResources->RegisterDeviceNotify(this);
}

// Initialize the Direct3D resources required to run.
void Game::Initialize(HWND window, int width, int height)
{
    m_deviceResources->SetWindow(window, width, height);

    m_deviceResources->CreateDeviceResources();
    CreateDeviceDependentResources();

    m_deviceResources->CreateWindowSizeDependentResources();
    CreateWindowSizeDependentResources();


    // ----------------------------------------------------- //

    //シーンマネージャーの初期化
    m_sceneManager->Initialize(*m_gameContext);

    m_gameContext->mouse->SetMode(DirectX::Mouse::MODE_RELATIVE);
}

#pragma region Frame Update

void Game::Tick()
{
    m_timer.Tick([&]()
    {
        Update(m_timer);
    });

    Render();
}

void Game::Update(DX::StepTimer const& timer)
{
    //経過時間
    float elapsedTime = float(timer.GetElapsedSeconds());

    // ----------------------------------------------//
    //auto key = DirectX::Keyboard::Get().GetState();

    m_gameContext->keyBoardState = m_gameContext->keyBoard->Get().GetState();

    m_gameContext->mouseState = m_gameContext->mouse->Get().GetState();

    m_keyBoardTracker.Update(m_gameContext->keyBoardState);
    m_gameContext->mouseTracker.Update(m_gameContext->mouseState);

    //シーンマネージャーの更新
    m_sceneManager->Update(*m_gameContext);
}
#pragma endregion

#pragma region Frame Render
// Draws the scene.
void Game::Render()
{
    if (m_timer.GetFrameCount() == 0)
    {
        return;
    }

    Clear();

    // ----------------------------------------- //
    
    const auto viewPort = m_deviceResources->GetScreenViewport();
    RECT fullScreenRect = { 0,0,static_cast<LONG>(viewPort.Width),static_cast<LONG>(viewPort.Height) };

    m_spritebatch->Begin();
    m_spritebatch->Draw(m_backGroundTextures.Get(), fullScreenRect);
    m_spritebatch->End();

    auto context = m_deviceResources->GetD3DDeviceContext();
    context->OMSetDepthStencilState(m_commonStates->DepthDefault(), 0);

    //シーンマネージャーの描画
    m_sceneManager->Render(*m_gameContext);

    m_deviceResources->PIXBeginEvent(L"Render");
    m_deviceResources->PIXEndEvent();
    m_deviceResources->Present();
}


void Game::Clear()
{
    m_deviceResources->PIXBeginEvent(L"Clear");
    
    auto context = m_deviceResources->GetD3DDeviceContext();
    auto renderTarget = m_deviceResources->GetRenderTargetView();
    auto depthStencil = m_deviceResources->GetDepthStencilView();

    context->ClearRenderTargetView(renderTarget, Colors::CornflowerBlue);
    context->ClearDepthStencilView(depthStencil, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
    context->OMSetRenderTargets(1, &renderTarget, depthStencil);

   
    const auto viewport = m_deviceResources->GetScreenViewport();
    context->RSSetViewports(1, &viewport);

    m_deviceResources->PIXEndEvent();
}
#pragma endregion

#pragma region Message Handlers

void Game::OnActivated()
{
    
}

void Game::OnDeactivated()
{
    
}

void Game::OnSuspending()
{
    
}

void Game::OnResuming()
{
    m_timer.ResetElapsedTime();

    
}

void Game::OnWindowMoved()
{
    const auto r = m_deviceResources->GetOutputSize();
    m_deviceResources->WindowSizeChanged(r.right, r.bottom);
}

void Game::OnDisplayChange()
{
    m_deviceResources->UpdateColorSpace();
}

void Game::OnWindowSizeChanged(int width, int height)
{
    if (!m_deviceResources->WindowSizeChanged(width, height))
        return;

    CreateWindowSizeDependentResources();

    
}


void Game::GetDefaultSize(int& width, int& height) const noexcept
{
    width = 1280;
    height = 720;
}
#pragma endregion

#pragma region Direct3D Resources

void Game::CreateDeviceDependentResources()
{
    auto device = m_deviceResources->GetD3DDevice();

    auto context = m_deviceResources->GetD3DDeviceContext();

    //コモンステートの作成
    m_commonStates = std::make_unique<DirectX::CommonStates>(device);
    
    m_spritebatch = std::make_unique<DirectX::SpriteBatch>(context);

    DX::ThrowIfFailed(
        CreateWICTextureFromFile(device, L"Resources/Textures/SkyBox.png", nullptr, m_backGroundTextures.ReleaseAndGetAddressOf())
    );

    //ゲームコンテキストの設定
    m_gameContext->stepTimer = &m_timer,                      // StepTimer
    m_gameContext->device = device,                           // Device
    m_gameContext->context = context,                         // DeviceContext
    m_gameContext->commonStates = m_commonStates.get(),       // CommonStates
    m_gameContext->deviceResources = m_deviceResources.get(), // DeviceResources
    m_gameContext->mouse = m_mouse.get();                     // Mouse
    m_gameContext->keyBoard = &DirectX::Keyboard::Get();
    m_gameContext->keyBoardTrack = &m_keyBoardTracker,               // KeyBoardTracker
    m_gameContext->mouse = &DirectX::Mouse::Get();
}

// Allocate all memory resources that change on a window SizeChanged event.
void Game::CreateWindowSizeDependentResources()
{}
void Game::OnDeviceLost()
{}
void Game::OnDeviceRestored()
{
    CreateDeviceDependentResources();
    CreateWindowSizeDependentResources();
}
#pragma endregion