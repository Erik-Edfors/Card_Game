#include "FileProcessors.h"
#include "NodeCategoryResource.h"
#include "NodeInfoResource.h"

#include <Core/Logger/Logger.h>

#include <fstream>

#pragma warning(push)
#pragma warning(disable : 5054)

#include <External/rapidjson/document.h>
#include <External/rapidjson/istreamwrapper.h>
#include <External/rapidjson/error/en.h>

#pragma warning(pop)

#define FILE_CATEGORY "FileProcessors.cpp"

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

void ProcessScriptGraphCaretegoryFile(const assets::FileProcessorData<void>& aData)
{
#define LOG_CATEGORY FILE_CATEGORY"->ProcessScriptGraphCaretegoryFile"

	if (not HasExtension(aData.Path, ".json"))
	{
		LOG_ERROR(LOG_CATEGORY, "File did not have expected file extension! Expected '.json', actual '%s'. File: '%s'", aData.Path.extension().string(), aData.Path.string());
		return;
	}

	std::ifstream stream(aData.Path);
	if (not stream.is_open())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to open file! File: '%s'", aData.Path.string());
		return;
	}

	rapidjson::IStreamWrapper input(stream);
	rapidjson::Document doc;
	doc.ParseStream(input);

	if (doc.HasParseError())
	{
		rapidjson::ParseErrorCode error = doc.GetParseError();
		LOG_ERROR(LOG_CATEGORY, "Failed to parse json! File '%s'. Error: '%s'.", aData.Path.string(), rapidjson::GetParseError_En(error));
		return;
	}

	if (not doc.HasMember("Name"))
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Category file! File '%s'. No member 'Name' found.", aData.Path.string());
		return;
	}
	else if (not doc["Name"].IsString())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Category file! File '%s'. Member 'Name' was not a 'String'.", aData.Path.string());
		return;
	}

	if (not doc.HasMember("Description"))
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Category file! File '%s'. No member 'Description' found.", aData.Path.string());
		return;
	}
	else if (not doc["Description"].IsString())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Category file! File '%s'. Member 'Description' was not a 'String'.", aData.Path.string());
		return;
	}

	if (not doc.HasMember("Parent"))
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Category file! File '%s'. No member 'Parent' found.", aData.Path.string());
		return;
	}
	else if (not doc["Parent"].IsString() && not doc["Parent"].IsNull())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Category file! File '%s'. Member 'Parent' was not a 'String' or 'null'.", aData.Path.string());
		return;
	}

	if (not doc.HasMember("Color"))
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Category file! File '%s'. No member 'Color' found.", aData.Path.string());
		return;
	}
	else if (
		not doc["Color"].IsArray() && not doc["Color"].IsNull()
		|| doc["Color"].IsArray() && (
			std::any_of(doc["Color"].GetArray().Begin(), doc["Color"].GetArray().End(), [](const rapidjson::Value& aValue) { return not aValue.IsNumber(); })
			|| doc["Color"].GetArray().Size() != 3
			)
		)
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Category file! File '%s'. Member 'Color' was not 'null' or an array of exactly 3 'number'.", aData.Path.string());
		return;
	}

	NodeCategoryResource resource = {
	};

	resource.Name = doc["Name"].GetString();
	resource.Description = doc["Description"].GetString();
	resource.Parent = doc["Parent"].IsNull() ? "" : doc["Parent"].GetString();

	resource.Color = { 0.f, 0.f, 0.f, 0.f };
	if (doc["Color"].IsArray())
	{
		rapidjson::GenericArray<false, rapidjson::Value> array = doc["Color"].GetArray();
		resource.Color.x = array[0].GetFloat();
		resource.Color.y = array[1].GetFloat();
		resource.Color.z = array[2].GetFloat();
		resource.Color.w = 1.f;
	}

	assets::AssetManager::GetRegistry<NodeCategoryResource>().Register(aData.ID, std::move(resource));

#undef LOG_CATEGORY
}

void ProcessScriptGraphNodeInfoFile(const assets::FileProcessorData<void>& aData)
{
#define LOG_CATEGORY FILE_CATEGORY"->ProcessScriptGraphNodeInfoFile"

	if (not HasExtension(aData.Path, ".json"))
	{
		LOG_ERROR(LOG_CATEGORY, "File did not have expected file extension! Expected '.json', actual '%s'. File: '%s'", aData.Path.extension().string(), aData.Path.string());
		return;
	}

	std::ifstream stream(aData.Path);
	if (not stream.is_open())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to open file! File: '%s'", aData.Path.string());
		return;
	}

	rapidjson::IStreamWrapper input(stream);
	rapidjson::Document doc;
	doc.ParseStream(input);

	if (doc.HasParseError())
	{
		rapidjson::ParseErrorCode error = doc.GetParseError();
		LOG_ERROR(LOG_CATEGORY, "Failed to parse json! File '%s'. Error: '%s'.", aData.Path.string(), rapidjson::GetParseError_En(error));
		return;
	}

	if (not doc.HasMember("ID"))
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Node Info file! File '%s'. No member 'ID' found.", aData.Path.string());
		return;
	}
	else if (not doc["ID"].IsString())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Node Info file! File '%s'. Member 'ID' was not a 'String'.", aData.Path.string());
		return;
	}

	if (not doc.HasMember("Name"))
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Node Info file! File '%s'. No member 'Name' found.", aData.Path.string());
		return;
	}
	else if (not doc["Name"].IsString())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Node Info file! File '%s'. Member 'Name' was not a 'String'.", aData.Path.string());
		return;
	}

	if (not doc.HasMember("Description"))
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Node Info file! File '%s'. No member 'Description' found.", aData.Path.string());
		return;
	}
	else if (not doc["Description"].IsString())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Node Info file! File '%s'. Member 'Description' was not a 'String'.", aData.Path.string());
		return;
	}

	if (not doc.HasMember("Category"))
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Node Info file! File '%s'. No member 'Category' found.", aData.Path.string());
		return;
	}
	else if (not doc["Category"].IsString())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to process ScriptGraph Node Info file! File '%s'. Member 'Category' was not a 'String'.", aData.Path.string());
		return;
	}

	NodeInfoResource resource = {
	};

	resource.ID = doc["ID"].GetString();
	resource.Name = doc["Name"].GetString();
	resource.Description = doc["Description"].GetString();
	resource.Category = doc["Category"].GetString();

	assets::AssetManager::GetRegistry<NodeInfoResource>().Register(aData.ID, std::move(resource));

#undef LOG_CATEGORY
}

#undef FILE_CATEGORY