#pragma once

#include "Core.h"
#include <Window.h>
#include <d3d11.h>
#include <dxgi.h>

class Window;
class Shader;
class Mesh;
class Level;
class Engine
{
public:
	Engine(uint32 width, uint32 height, HINSTANCE instance);
	~Engine();

	void Run();

	void AddLevel(Level* newLevel);

	static Engine& Get();

	ID3D11Device* GetDevice() const { return device; }
	ID3D11DeviceContext* GetContext() const { return context; }

private:
	// GameLoop.
	void ProcessInput();
	void Update(float deltaTime);
	void Render();

private:
	void BeginScene(float* backgroundColor);
	void DrawScene();
	void EndScene();

	void ProcessLevelTransition();

private:
	static LRESULT WindowProcedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

private:
	// window.
	Window* window = nullptr;

	// Devices.
	ID3D11Device* device = nullptr;
	ID3D11DeviceContext* context = nullptr;
	IDXGISwapChain* swapChain = nullptr;

	ID3D11RenderTargetView* renderTargetView = nullptr;
	D3D11_VIEWPORT viewport = { };

	//Shader* shader = nullptr;
	//Mesh* mesh = nullptr;
	Level* mainLevel = nullptr;
	Level* changeRequestedLevel = nullptr;

	static Engine* instance;
};