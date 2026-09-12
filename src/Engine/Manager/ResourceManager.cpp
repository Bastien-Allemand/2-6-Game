#include "pch.h"
#include "ResourceManager.h"
#include <filesystem>

String ResourceManager::GetPath(const char* _filename)
{
	TCHAR wc[MAX_PATH];
	GetModuleFileName(NULL, wc, sizeof(wc));

	std::filesystem::path current = std::filesystem::path(wc).parent_path();

	for (int i = 0; i < 5; ++i)
	{
		const std::filesystem::path resPath = current / "res";
		if (std::filesystem::is_directory(resPath))
		{
			return (resPath / _filename).string();
		}

		if (!current.has_parent_path())
			break;

		current = current.parent_path();
	}

	Log(true, String("ResourceManager: cannot find /res for file: ") + _filename);
	return String(_filename);
}
