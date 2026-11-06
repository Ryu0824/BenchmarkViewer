#pragma once

#include "Scene.h"

class ActiveScene : public Scene
{
public:
	virtual void Begin(HWND WindowHandle) override;
	virtual void Update() override;
	virtual void Render(HDC DeviceContext) override;
	virtual void End() override;
};