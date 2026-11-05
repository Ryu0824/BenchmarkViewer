#pragma once

#include <string>

class Entity
{
public:
	Entity() = default;
	virtual ~Entity() = default;

	void SetName(std::wstring& InName) { Name = InName; }
	std::wstring& GetName() { return Name; }

private:
	std::wstring Name;
};