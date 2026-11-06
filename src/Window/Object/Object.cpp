#include "Object.h"

void Object::Begin(HWND WindowHandle)
{
	for (uint32_t i = 0;i < (uint32_t)ComponentType::End;++i)
	{
		if (Comps[i])
		{
			Comps[i]->Begin(WindowHandle);
		}
	}

	for (size_t i = 0;i < Scripts.size();++i)
	{
		if (Scripts[i])
		{
			Scripts[i]->Begin(WindowHandle);
		}
	}
}

void Object::Update()
{
	for (uint32_t i = 0;i < (uint32_t)ComponentType::End;++i)
	{
		if (Comps[i])
		{
			Comps[i]->Update();
		}
	}

	for (size_t i = 0;i < Scripts.size();++i)
	{
		if (Scripts[i])
		{
			Scripts[i]->Update();
		}
	}
}

void Object::Render(HDC DeviceContext)
{
	for (uint32_t i = 0;i < (uint32_t)ComponentType::End;++i)
	{
		if (Comps[i])
		{
			Comps[i]->Render(DeviceContext);
		}
	}

	for (size_t i = 0;i < Scripts.size();++i)
	{
		if (Scripts[i])
		{
			Scripts[i]->Render(DeviceContext);
		}
	}
}

void Object::End()
{
	for (uint32_t i = 0;i < (uint32_t)ComponentType::End;++i)
	{
		if (Comps[i])
		{
			Comps[i]->End();
		}
	}

	for (size_t i = 0;i < Scripts.size();++i)
	{
		if (Scripts[i])
		{
			Scripts[i]->End();
		}
	}
}
