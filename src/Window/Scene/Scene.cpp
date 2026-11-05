#include "Scene.h"
#include "../Object/Object.h"

Scene::~Scene()
{
	if (Objects.empty()) return;
	
	for (Object* ReleaseObject : Objects)
	{
		if (ReleaseObject)
		{
			delete ReleaseObject;
			ReleaseObject = nullptr;
		}
	}
}

void Scene::Begin(HWND WindowHandle)
{
	for (Object* Obj : Objects)
	{
		if (Obj)
		{
			Obj->Begin(WindowHandle);
		}
	}
}

void Scene::Update()
{
	for (Object* Obj : Objects)
	{
		if (Obj)
		{
			Obj->Update();
		}
	}
}

void Scene::Render(HDC DeviceContext)
{
	for (Object* Obj : Objects)
	{
		if (Obj)
		{
			Obj->Render(DeviceContext);
		}
	}
}

void Scene::End()
{
	for (Object* Obj : Objects)
	{
		if (Obj)
		{
			Obj->End();
		}
	}
}