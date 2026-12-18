#include "Shared.pch.h"
#include "Shared.h"
#include "Resources/FileProcessors.h"

#include <Core/Assets/AssetManager.h>
#include <Core/Assets/Iteration.h>

namespace shared
{
	bool Initialize(App& aApp)
	{
		aApp;

		assets::IterateAssets("core", assets::AssetManager::GetAssetsPath() / "core/card", &ProcessCardFile);
		return true;
	}
}