#include "Font.h"
#include "../Manager/PathManager.h"

Font::~Font()
{
	if (FontSource)
	{
		DeleteObject(FontSource);
		FontSource = nullptr;
	}
}

bool Font::Load(const std::wstring& Path)
{
	if (AddFontResourceExW(Path.c_str(), FR_PRIVATE, nullptr) == 0)
	{
#ifdef _DEBUG
		printf("Font Load Func : %ls Font Loading Failed\n", Path.c_str());
#endif
		return false;
	}

	FontSource = CreateFontW(
		-24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS,
		CLEARTYPE_QUALITY, VARIABLE_PITCH, GetName().c_str()
	);

	if (!FontSource)
	{
		return false;
	}

#ifdef _DEBUG
	printf("Font Load Func : %ls Font Loading Successed!\n", GetName().c_str());
#endif

	return true;
}