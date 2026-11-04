#pragma once

#include <string>

class Asset
{
public:
	virtual bool Load(const std::wstring& Path) = 0;
	virtual ~Asset() = default;

	void SetFilePath(const std::wstring& InFilePath) { FilePath = InFilePath; }
	std::wstring& GetFilePath() { return FilePath; }

	void SetName(std::wstring InName) { Name = InName; }
	std::wstring GetName() const { return Name; }

private:
	std::wstring FilePath;
	std::wstring Name;
};