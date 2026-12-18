#pragma once
#include "ResourceID.h"
#include "AssetManager.h"

#include <filesystem>

namespace assets
{
	template<class _UserDataTy>
	struct FileProcessorData
	{
		ResourceID ID;
		std::filesystem::path Path;
		_UserDataTy* UserData;
	};
	template<>
	struct FileProcessorData<void>
	{
		ResourceID ID;
		std::filesystem::path Path;
	};

	template<class _UserDataTy>
	using FileProcessor = void(*)(const FileProcessorData<_UserDataTy>& aData);

	template<class _UserDataTy>
	void IterateAssets(std::string_view aNamespace, std::filesystem::path aPath, _UserDataTy* aUserData, FileProcessor<_UserDataTy> aFileProcessor);
	void IterateAssets(std::string_view aNamespace, std::filesystem::path aPath, FileProcessor<void> aFileProcessor);



	template<class _UserDataTy>
	inline void IterateAssets(std::string_view aNamespace, std::filesystem::path aPath, _UserDataTy* aUserData, FileProcessor<_UserDataTy> aFileProcessor)
	{
		std::error_code error;

		for (const auto& entry : std::filesystem::recursive_directory_iterator(aPath, error))
		{
			if (entry.is_regular_file())
			{
				FileProcessorData<_UserDataTy> data = {
					.ID = AssetManager::FormatID(aNamespace.data(), entry.path().lexically_relative(aPath)),
					.Path = AssetManager::NormalizeFilePath(entry.path()),
					.UserData = aUserData
				};

				aFileProcessor(data);
			}
		}
		if (error)
		{
			//TODO: Log;
		}
	}
	inline void IterateAssets(std::string_view aNamespace, std::filesystem::path aPath, FileProcessor<void> aFileProcessor)
	{
		std::error_code error;

		for (const auto& entry : std::filesystem::recursive_directory_iterator(aPath, error))
		{
			if (entry.is_regular_file())
			{
				FileProcessorData<void> data = {
					.ID = AssetManager::FormatID(aNamespace.data(), entry.path().lexically_relative(aPath)),
					.Path = AssetManager::NormalizeFilePath(entry.path())
				};

				aFileProcessor(data);
			}
		}
		if (error)
		{
			//TODO: Log;
		}
	}
}