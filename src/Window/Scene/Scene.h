#pragma once

#include <vector>
#include <Windows.h>
#include "../Entity/Entity.h"
#include "../Object/Object.h"

class Scene : public Entity
{
public:
	Scene() = default;
	virtual ~Scene();

	virtual void Begin(HWND WindowHandle);
	virtual void Update();
	virtual void Render(HDC DeviceContext);
	virtual void End();

	void AddObject(Object* Instance)
	{
		if (Instance)
		{
			Instance->SetScene(this);
			Objects.push_back(Instance);
		}
	}

	void RemoveObject(const std::wstring& Name)
	{
		std::vector<Object*>::iterator iter = Objects.begin();

		for (;iter != Objects.end();iter++)
		{
			Object* FindObject = *iter;
			if (FindObject)
			{
				if (FindObject->GetName() == Name)
				{
					delete FindObject;
					FindObject = nullptr;
					break;
				}
			}
		}
	}

	Object* FindObject(const std::wstring& Name)
	{
		std::vector<Object*>::iterator iter = Objects.begin();
		Object* ReturnObject = nullptr;
		for (;iter != Objects.end();iter++)
		{
			Object* FindObject = *iter;
			if (FindObject)
			{
				if (FindObject->GetName() == Name)
				{
					ReturnObject = FindObject;
					break;
				}
			}
		}

		return ReturnObject;
	}

private:
	std::vector<Object*> Objects;
};