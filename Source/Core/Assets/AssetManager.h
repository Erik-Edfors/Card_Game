#pragma once
#include "ResourceID.h"
#include "Registry.hpp"

#include <Core/CommonUtilities/Something.hpp>

#include <fstream>
#include <unordered_map>
#include <filesystem>
#include <typeindex>

namespace assets
{
	class AssetManager
	{
	public:
		static bool Initialize(const std::filesystem::path& aAssetsPath);

		static bool Shutdown();

		static std::filesystem::path NormalizeFilePath(const std::filesystem::path& aPath);

		static const std::filesystem::path& GetAssetsPath();

		static assets::ResourceID FormatID(const char* aNameSpace, const std::filesystem::path& aPath);
		static assets::ResourceID FormatID(const char* aNameSpace, const char* aPath);

		template<class _ResourceTy>
		static Registry<assets::ResourceID, _ResourceTy>& GetRegistry();

	private:
		static std::unordered_map<std::type_index, CommonUtilities::Something> myRegistries;
	};

	template<class _ResourceTy>
	inline Registry<assets::ResourceID, _ResourceTy>& AssetManager::GetRegistry()
	{
		CommonUtilities::Something& registryHolder = myRegistries[typeid(_ResourceTy)];
		if (registryHolder.IsNull())
		{
			registryHolder = Registry<assets::ResourceID, _ResourceTy>();
		}
		return *registryHolder.Get<Registry<assets::ResourceID, _ResourceTy>>();
	}
}