#pragma once

#include "Asset.h"
#include <Windows.h>

class Font :public Asset
{
public:
	Font() = default;
	virtual ~Font();
	virtual bool Load(const std::wstring& Path);

	HFONT GetFont() { return FontSource; }

private:
	HFONT FontSource;
};