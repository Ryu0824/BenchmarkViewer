#pragma once

#include <vector>
#include <Windows.h>
#include "../Entity/Entity.h"

class Object;
class Scene : public Entity
{
public:
	Scene() = default;
	virtual ~Scene();

	void Begin(HWND WindowHandle);
	void Update();
	void Render(HDC DeviceContext);
	void End();

private:
	std::vector<Object*> Objects;
};