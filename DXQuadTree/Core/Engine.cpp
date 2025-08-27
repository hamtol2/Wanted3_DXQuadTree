#include "Engine.h"
#include "Window.h"
#include "Level/Level.h"

Engine* Engine::instance = nullptr;

LRESULT Engine::WindowProcedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if (wparam == VK_ESCAPE)
		{
			if (MessageBoxA(nullptr, "Quit Program?", "Quit", MB_YESNO) == IDYES)
			{
				DestroyWindow(window);
				return 0;
			}
		}
		break;
	}

	return DefWindowProc(window, message, wparam, lparam);
}

Engine::Engine(uint32 width, uint32 height, HINSTANCE hInstance)
{
	instance = this;

	window = new Window(width, height, hInstance, WindowProcedure);

	uint32 flag = 0;
#if _DEBUG
	flag |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	D3D_FEATURE_LEVEL featureLevels[] =
	{
		D3D_FEATURE_LEVEL_11_1,
		D3D_FEATURE_LEVEL_11_0
	};

	D3D_FEATURE_LEVEL resultFeatureLevel;

	auto result = D3D11CreateDevice(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		flag,
		featureLevels,
		_countof(featureLevels),
		D3D11_SDK_VERSION,
		&device,
		&resultFeatureLevel,
		&context
	);

	if (FAILED(result))
	{
		__debugbreak();
		return;
	}

	IDXGIFactory* factory = nullptr;
	result = CreateDXGIFactory(IID_PPV_ARGS(&factory));

	if (FAILED(result))
	{
		__debugbreak();
		return;
	}

	DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
	swapChainDesc.BufferCount = 1;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.BufferDesc.Width = window->GetWidth();
	swapChainDesc.BufferDesc.Height = window->GetHeight();
	swapChainDesc.OutputWindow = window->GetHandle();
	swapChainDesc.Windowed = true;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.SampleDesc.Quality = 0;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	result = factory->CreateSwapChain(
		device,
		&swapChainDesc,
		&swapChain
	);

	if (FAILED(result))
	{
		SafeRelease(factory);
		__debugbreak();
		return;
	}

	SafeRelease(factory);

	ID3D11Texture2D* backbuffer = nullptr;
	result = swapChain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));
	if (FAILED(result))
	{
		__debugbreak();
		return;
	}

	result = device->CreateRenderTargetView(
		backbuffer,
		nullptr,
		&renderTargetView
	);

	if (FAILED(result))
	{
		SafeRelease(backbuffer);
		__debugbreak();
		return;
	}

	SafeRelease(backbuffer);

	viewport.TopLeftX = 0.0f;
	viewport.TopLeftY = 0.0f;
	viewport.Width = (float)window->GetWidth();
	viewport.Height = (float)window->GetHeight();
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;

	context->RSSetViewports(1, &viewport);

	//mesh = new TriangleMesh();
	//shader = new Shader(L"HLSLShader/Default");
}

Engine::~Engine()
{
	SafeDelete(window);
	SafeDelete(mainLevel);
	//SafeDelete(shader);
	//SafeDelete(mesh);

	SafeRelease(device);
	SafeRelease(renderTargetView);
	SafeRelease(swapChain);
	SafeRelease(context);
}

void Engine::Run()
{
	LARGE_INTEGER frequency = {};
	QueryPerformanceFrequency(&frequency);

	LARGE_INTEGER currentTime = {};
	LARGE_INTEGER previousTime = {};
	QueryPerformanceCounter(&currentTime);
	previousTime = currentTime;

	float targetFrameRate = 120.0f;
	float oneFrameTime = 1.0f / targetFrameRate;

	// 메시지 루프.
	MSG msg = {};
	while (msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, nullptr, 0u, 0u, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else
		{
			QueryPerformanceCounter(&currentTime);

			float deltaTime = (float)(currentTime.QuadPart - previousTime.QuadPart) / (float)frequency.QuadPart;

			if (deltaTime >= oneFrameTime)
			{
				Update(deltaTime);
				Render();

				if (mainLevel)
				{
					mainLevel->ProcessAddAndDeleteActor();
				}

				ProcessLevelTransition();
			}
		}
	}
}

void Engine::AddLevel(Level* newLevel)
{
	changeRequestedLevel = newLevel;
}

Engine& Engine::Get()
{
	return *instance;
}

void Engine::ProcessInput()
{
}

void Engine::Update(float deltaTime)
{
	// 장면 업데이트.
	if (mainLevel)
	{
		mainLevel->Update(deltaTime);
	}
}

void Engine::Render()
{
	// 렌더링.
	// Begin Render.
	float backgroundColor[] = { 0.4f, 0.6f, 0.8f, 1.0f };
	BeginScene(backgroundColor);
	
	// Render.
	DrawScene();

	// End Render.
	EndScene();
}

void Engine::BeginScene(float* backgroundColor)
{
	// Clear.
	context->OMSetRenderTargets(1, &renderTargetView, nullptr);
	context->ClearRenderTargetView(renderTargetView, backgroundColor);
}

void Engine::DrawScene()
{
	//shader->Bind();
	//mesh->Draw();
	if (mainLevel)
	{
		mainLevel->Draw();
	}
}

void Engine::EndScene()
{
	// Swap Chain.
	swapChain->Present(0, 0);
}

void Engine::ProcessLevelTransition()
{
	if (changeRequestedLevel)
	{
		if (mainLevel)
		{
			SafeDelete(mainLevel);
		}

		mainLevel = changeRequestedLevel;
		changeRequestedLevel = nullptr;
	}
}