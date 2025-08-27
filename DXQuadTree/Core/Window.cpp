#include "Window.h"

Window::Window(uint32 width, uint32 height, HINSTANCE instance, WNDPROC windowProcedure)
	: width(width), height(height), instance(instance)
{
	size_t length = lstrlen(L"DX Quad Tree") + 1;
	title = new wchar_t[length];
	lstrcpy(title, L"DX Quad Tree");

	WNDCLASS windowClass = {};
	// 현재 프로그램 포인터.
	windowClass.hInstance = instance;
	windowClass.lpfnWndProc = windowProcedure;
	windowClass.lpszClassName = L"RendererDemoClass";
	windowClass.style = CS_VREDRAW | CS_HREDRAW;

	// 클래스 등록.
	if (!RegisterClass(&windowClass))
	{
		__debugbreak();
		return;
	}

	RECT rect{ 0, 0, (long)width, (long)height };
	AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

	uint32 windowWidth = rect.right - rect.left;
	uint32 windowHeight = rect.bottom - rect.top;

	int xPosition = (GetSystemMetrics(SM_CXSCREEN) - windowWidth) / 2;
	int yPosition = (GetSystemMetrics(SM_CYSCREEN) - windowHeight) / 2;

	handle = CreateWindow(
		windowClass.lpszClassName,
		title,
		WS_OVERLAPPEDWINDOW,
		xPosition, yPosition, 
		windowWidth, windowHeight,
		nullptr,
		nullptr,
		instance,
		nullptr
	);

	if (!handle)
	{
		__debugbreak();
		return;
	}

	// 보여주기 설정.
	ShowWindow(handle, SW_SHOW);
	UpdateWindow(handle);
}

Window::~Window()
{
	UnregisterClass(title, instance);
	SafeDelete(title);
}