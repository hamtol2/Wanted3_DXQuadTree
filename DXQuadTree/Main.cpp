// Ã¢ »ý¼º.
#include <Windows.h>
#include "Engine.h"

int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nShowCmd)
{
	Engine engine(1280, 800, hInstance);
    engine.Run();
}