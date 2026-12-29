#pragma once
#include <memory>
#include <filesystem>

struct ScriptGraphResource
{
	std::unique_ptr<char[]> Data;
	size_t DataSize;
	std::filesystem::path MetaFile;
};