#pragma once

#include <Windows.h>

class Script
{
public:
	virtual void Begin(HWND WindowHandle) = 0;
	virtual void Update() = 0;
	virtual void Render(HDC DeviceContext);
	virtual void End() = 0;
};