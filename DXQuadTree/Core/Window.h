#pragma once

#include "Core.h"
#include <Windows.h>

class Window
{
public:
	Window(uint32 width, uint32 height, HINSTANCE instance, WNDPROC windowProcedure);
	~Window();

	uint32 GetWidth() const { return width; }
	uint32 GetHeight() const { return height; }
	HWND GetHandle() const { return handle; }

private:
	wchar_t* title = nullptr;
	uint32 width = 0;
	uint32 height = 0;
	HINSTANCE instance = nullptr;
	HWND handle = nullptr;
};