#pragma once

#include <Windows.h>
#include "../Entity/Entity.h"
#include "../Object/Object.h"

class Script : public Entity
{
public:
	virtual void Begin(HWND WindowHandle) = 0;
	virtual void Update() = 0;
	virtual void Render(HDC DeviceContext);
	virtual void End() = 0;

	void SetOwner(Object* InOwner) { Owner = InOwner; }
	Object* GetOwner() const { return Owner; }

private:
	Object* Owner;
}