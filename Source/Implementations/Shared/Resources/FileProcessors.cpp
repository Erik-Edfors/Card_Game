#include "Shared.pch.h"
#include "FileProcessors.h"
#include "CardResource.h"

#include <Core/Logger/Logger.h>

#pragma warning(push)
#pragma warning(disable : 5054)

#include <External/rapidjson/document.h>
#include <External/rapidjson/istreamwrapper.h>
#include <External/rapidjson/error/en.h>

#pragma warning(pop)

#include <fstream>

#define FILE_CATEGORY "FileProcessors.cpp"

namespace shared
{
	static bool HasExtension(const std::filesystem::path& aPath, std::string_view aExtension)
	{
		std::string extension = aPath.extension().string();
		std::transform(
			extension.begin(),
			extension.end(),
			extension.begin(),
			[](char c) {
				return static_cast<char>(tolower(c));
			}
		);

		return extension == aExtension;
	}

	void ProcessCardFile(const assets::FileProcessorData<void>& aData)
	{
#define LOG_CATEGORY FILE_CATEGORY"->ProcessCardFile"

		if (not HasExtension(aData.Path, ".json"))
		{
			LOG_WARNING(LOG_CATEGORY, "Unexpected file extension '%s', expected '.json'! File '%s'. File will be skipped.", aData.Path.extension().string(), aData.Path.string());
			return;
		}

		// Plain text, so no binary flag.
		std::ifstream file(aData.Path);

		if (not file.is_open())
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to open file! File '%s'.", aData.Path.string());
			return;
		}

		CardResource resource = {
		};

		rapidjson::Document doc;
		rapidjson::IStreamWrapper reader(file);
		doc.ParseStream(reader);

		if (doc.HasParseError())
		{
			rapidjson::ParseErrorCode error = doc.GetParseError();
			LOG_ERROR(LOG_CATEGORY, "Failed to parse json! File '%s'. Error: '%s'.", aData.Path.string(), rapidjson::GetParseError_En(error));
			return;
		}

		if (not doc.HasMember("Name"))
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to process Card file! File '%s'. No member 'Name' found.", aData.Path.string());
			return;
		}
		if (not doc["Name"].IsString())
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to process Card file! File '%s'. Member 'Name' was not a 'String'.", aData.Path.string());
			return;
		}

		if (not doc.HasMember("Description"))
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to process Card file! File '%s'. No member 'Description' found.", aData.Path.string());
			return;
		}
		if (not doc["Description"].IsString())
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to process Card file! File '%s'. Member 'Description' was not a 'String'.", aData.Path.string());
			return;
		}

		if (not doc.HasMember("Cost"))
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to process Card file! File '%s'. No member 'Cost' found.", aData.Path.string());
			return;
		}
		if (not doc["Cost"].IsUint())
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to process Card file! File '%s'. Member 'Cost' was not an 'Unsigned Integer'.", aData.Path.string());
			return;
		}

		if (not doc.HasMember("ScriptGraph"))
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to process Card file! File '%s'. No member 'ScriptGraph' found.", aData.Path.string());
			return;
		}
		if (not doc["ScriptGraph"].IsString())
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to process Card file! File '%s'. Member 'ScriptGraph' was not a 'String'.", aData.Path.string());
			return;
		}

		resource.Name = doc["Name"].GetString();
		resource.Description = doc["Description"].GetString();
		resource.Cost = doc["Cost"].GetUint();
		resource.ScriptGraph = doc["ScriptGraph"].GetString();

		assets::AssetManager::GetRegistry<CardResource>().Register(aData.ID, std::move(resource));

#undef LOG_CATEGORY
	}
}

#undef FILE_CATEGORY
