#pragma once

#include <vector>
#include <Windows.h>
#include <string>
#include "../Entity/Entity.h"
#include "../Component/Component.h"
#include "../Script/Script.h"

class Scene;
class Object : public Entity
{
public:
	~Object()
	{
		for (uint32_t i = 0;i < (uint32_t)ComponentType::End;++i)
		{
			if (Comps[i])
			{
				delete Comps[i];
				Comps[i] = nullptr;
			}
		}
	}

	void Begin(HWND WindowHandle);
	void Update();
	void Render(HDC DeviceContext);
	void End();

	template<typename T, typename... Args>
	T* AddComponent(Args&&... args)
	{
		ComponentType Type = GetCompType<T>();
		//static_assert((uint32_t)Type < (uint32_t)ComponentType::End, "This is Not Component!!");

		if (Comps[(uint32_t)Type] == nullptr)
		{
			Comps[(uint32_t)Type] = new T(std::forward<Args>(args)...);
			Comps[(uint32_t)Type]->SetOwner(this);
		}

		return static_cast<T*>(Comps[(uint32_t)Type]);
	}

	template<typename T>
	void RemoveComponent()
	{
		ComponentType Type = GetCompType<T>();
		Component* comp = Comps[(uint32_t)Type];

		if (comp)
		{
			delete comp;
			Comps[(uint32_t)Type] = nullptr;
		}
	}

	template<typename T>
	T* GetComponent()
	{
		ComponentType Type = GetCompType<T>();

		Component* comp = Comps[(uint32_t)Type];

		if (comp)
		{
			return static_cast<T*>(comp);
		}

		return nullptr;
	}

	template<typename T>
	T* AddScript()
	{
		T* ScriptInstance = new T;

		Scripts.push_back(ScriptInstance);

		return ScriptInstance;
	}

	void RemoveScript()
	{

	}

	void SetScene(Scene* InMyScene) { MyScene = InMyScene;}

	Scene* GetScene() const{ return MyScene;}

private:
	Component* Comps[(uint32_t)ComponentType::End] = {};
	std::vector<Script*> Scripts = {};

	Scene* MyScene;
};