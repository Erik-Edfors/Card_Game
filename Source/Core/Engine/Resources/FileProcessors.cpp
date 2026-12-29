#include "Engine.pch.h"
#include "FileProcessors.h"

#include "Resources/TextResource.h"
#include "Resources/ScriptGraphResource.h"
#include <Core/GraphicsEngine/Assets/FontAsset.h>
#include <Core/GraphicsEngine/Assets/ShaderAsset.h>
#include <Core/GraphicsEngine/Assets/TextureAsset.h>
#include <Core/LuaInterface/Resources/Script.h>

#include "Engine.h"

#include <Core/GraphicsEngine/GraphicsEngine.h>
#include <Core/RenderHardwareInterface/Objects/Texture2D.h>
#include <Core/RenderHardwareInterface/Objects/ShaderResource.h>
#include <Core/RenderHardwareInterface/Objects/Shaders/Shader.h>
#include <Core/RenderHardwareInterface/Objects/Shaders/VertexShader.h>
#include <Core/RenderHardwareInterface/Objects/Shaders/HullShader.h>
#include <Core/RenderHardwareInterface/Objects/Shaders/DomainShader.h>
#include <Core/RenderHardwareInterface/Objects/Shaders/GeometryShader.h>
#include <Core/RenderHardwareInterface/Objects/Shaders/PixelShader.h>
#include <Core/RenderHardwareInterface/Objects/Shaders/ComputeShader.h>

#include <Core/RenderHardwareInterface/Device.h>
#include <Core/RenderHardwareInterface/DDSLoad.h>
#include <Core/RenderHardwareInterface/Shader/Compile.h>

#include <Core/Assets/FileFormats/Font.h>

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

void ProcessTextFile(const assets::FileProcessorData<Engine>& aData)
{
	if (not HasExtension(aData.Path, ".txt"))
	{
		return;
	}

	std::ifstream file(aData.Path);

	TextResource text = {
	};
	text.Contents.resize(std::filesystem::file_size(aData.Path));
	file.read(text.Contents.data(), text.Contents.size());

	assets::AssetManager::GetRegistry<TextResource>().Register(aData.ID, std::move(text));
}

void ProcessFontFile(const assets::FileProcessorData<Engine>& aData)
{
	assets::FontFile fontFile;
	if (not assets::Load(aData.Path, &fontFile))
	{
		return;
	}

	FontAsset font = {
		.AdvanceHeight = fontFile.AdvanceHeight,
		.UnderlineHeight = fontFile.UnderlineHeight,
		.UnderlineThickness = fontFile.UnderlineThickness,
		.MTSDFAtlas = {
			.Width = fontFile.MTSDFAtlas.Width,
			.SDLength = fontFile.MTSDFAtlas.SDLength,
			.EmSize = fontFile.MTSDFAtlas.EmSize,
			.Pixels = {}	// Assigned later
		},
		.Glyphs = {}		// Assigned later
	};

	font.MTSDFAtlas.Pixels.reserve(fontFile.MTSDFAtlas.Pixels.size());
	for (assets::FontFile::Atlas::Pixel pixel : fontFile.MTSDFAtlas.Pixels)
	{
		font.MTSDFAtlas.Pixels.push_back(
			FontAsset::Atlas::Pixel{
				.R = pixel.R,
				.G = pixel.G,
				.B = pixel.B,
				.A = pixel.A
			}
		);
	}

	for (auto& entry : fontFile.Glyphs)
	{
		const unsigned int code = entry.first;
		const assets::FontFile::Glyph& glyph = entry.second;

		font.Glyphs.emplace(
			code,
			FontAsset::Glyph{
				.AtlasRect = FontAsset::Glyph::Rect{
					.Left = glyph.AtlasRect.Left,
					.Right = glyph.AtlasRect.Right,
					.Top = glyph.AtlasRect.Top,
					.Bottom = glyph.AtlasRect.Bottom
				},
				.PlaneBounds = FontAsset::Glyph::Bounds{
					.Left = glyph.PlaneBounds.Left,
					.Right = glyph.PlaneBounds.Right,
					.Top = glyph.PlaneBounds.Top,
					.Bottom = glyph.PlaneBounds.Bottom
				},
				.Advance = glyph.Advance,
				.WhiteSpace = glyph.WhiteSpace
			}
		);
	}

	assets::AssetManager::GetRegistry<FontAsset>().Register(aData.ID, std::move(font));
}

void ProcessTextureFile(const assets::FileProcessorData<Engine>& aData)
{
	Engine& engine = *reinterpret_cast<Engine*>(aData.UserData);

	if (not HasExtension(aData.Path, ".dds"))
	{
		return;
	}

	graphics::Device* device = engine.GetGraphicsEngine().GetDevice();

	graphics::PImpl<graphics::Texture2D> gTexture;
	graphics::result::Code result = graphics::CreateTexture2DFromFile(
		device,
		std::format("Texture {}", aData.ID.GetString()).c_str(),
		aData.Path.c_str(),
		&gTexture,
		graphics::GRAPHICS_BIND_SHADER_RESOURCE,
		graphics::GRAPHICS_RESOURCE_NONE,
		graphics::GRAPHICS_USAGE_IMMUTABLE,
		graphics::GRAPHICS_CPU_ACCESS_NONE
	);
	if (GRAPHICS_FAILED(result))
	{
		//TODO: log.
		return;
	}

	TextureAsset texture = {};

	const graphics::ShaderResourceDesc desc = {
		.Name = std::format("Shader Resource {}", aData.ID.GetString()).c_str(),
		.Texture = gTexture.Get(),
		.Format = graphics::GRAPHICS_FORMAT_UNKNOWN,
		.ViewDimension = graphics::GRAPHICS_SHADER_RESOURCE_VIEW_DIMENSION_TEXTURE2D,
		.FirstSlice = 0,
		.NumSlices = 1,
		.MipLevels = -1,
		.MostDetailedMip = 0
	};

	result = device->CreateShaderResource(
		&texture.ShaderResource,
		&desc
	);
	if (GRAPHICS_FAILED(result))
	{
		//TODO: Log
		return;
	}

	assets::AssetManager::GetRegistry<TextureAsset>().Register(aData.ID, std::move(texture));
}

void ProcessShaderFile(const assets::FileProcessorData<Engine>& aData)
{
#define LOG_CATEGORY FILE_CATEGORY"->ProcessShaderFile"
#define MAKE_ERROR_MSG(details) "Failed to load shader '%s'! " details

	Engine& engine = *aData.UserData;

	if (not HasExtension(aData.Path, ".hlsl"))
	{
		return;
	}

	graphics::Device& device = *engine.GetGraphicsEngine().GetDevice();

	ShaderAsset shader;

	std::string fileName = aData.Path.filename().replace_extension().string();

	if (fileName.size() < 3)
	{
		LOG_ERROR(LOG_CATEGORY, MAKE_ERROR_MSG("Filename too short to contain shader type postfix."), aData.Path.string());
		return;
	}

	std::string shaderVersion;
	switch (CommonUtilities::StringHash(fileName.substr(fileName.size() - 3)))
	{
	case "_VS"_hash: shaderVersion = "vs_5_0"; break;
	case "_HS"_hash: shaderVersion = "hs_5_0"; break;
	case "_DS"_hash: shaderVersion = "ds_5_0"; break;
	case "_GS"_hash: shaderVersion = "gs_5_0"; break;
	case "_PS"_hash: shaderVersion = "ps_5_0"; break;
	case "_CS"_hash: shaderVersion = "cs_5_0"; break;
	default:
		LOG_ERROR(LOG_CATEGORY, MAKE_ERROR_MSG("Filename did not contain a shader type postfix."), aData.Path.string());
		return;
	}

	void* shaderCode = nullptr;
	size_t shaderCodeSize = 0;

	if (not graphics::CompileShader(shaderVersion.c_str(), aData.Path, "main", &shaderCode, &shaderCodeSize))
	{
		//TODO: log.
		return;
	}

	shader.ByteCodeSize = shaderCodeSize;
	shader.ByteCode = std::make_unique<char[]>(shader.ByteCodeSize);
	memcpy(shader.ByteCode.get(), shaderCode, shader.ByteCodeSize);

	graphics::result::Code result = graphics::result::INVALID_ARGUMENT;

	switch (CommonUtilities::StringHash(shaderVersion.substr(0, 2)))
	{
	case "vs"_hash:
	{
		graphics::PImpl<graphics::VertexShader> vsShader;
		result = device.CreateShader(&vsShader, fileName.c_str(), shaderCode, shaderCodeSize);
		vsShader.As(&shader.Shader);
	}
	break;
	case "hs"_hash:
	{
		graphics::PImpl<graphics::HullShader> hsShader;
		result = device.CreateShader(&hsShader, fileName.c_str(), shaderCode, shaderCodeSize);
		hsShader.As(&shader.Shader);
	}
	break;
	case "ds"_hash:
	{
		graphics::PImpl<graphics::DomainShader> dsShader;
		result = device.CreateShader(&dsShader, fileName.c_str(), shaderCode, shaderCodeSize);
		dsShader.As(&shader.Shader);
	}
	break;
	case "gs"_hash:
	{
		graphics::PImpl<graphics::GeometryShader> gsShader;
		result = device.CreateShader(&gsShader, fileName.c_str(), shaderCode, shaderCodeSize);
		gsShader.As(&shader.Shader);
	}
	break;
	case "ps"_hash:
	{
		graphics::PImpl<graphics::PixelShader> psShader;
		result = device.CreateShader(&psShader, fileName.c_str(), shaderCode, shaderCodeSize);
		psShader.As(&shader.Shader);
	}
	break;
	case "cs"_hash:
	{
		graphics::PImpl<graphics::ComputeShader> csShader;
		result = device.CreateShader(&csShader, fileName.c_str(), shaderCode, shaderCodeSize);
		csShader.As(&shader.Shader);
	}
	break;
	}

	graphics::ReleaseShaderCode(shaderCode);

	if (GRAPHICS_FAILED(result))
	{
		graphics::result::Message msg = graphics::result::GetErrorMessage(result);
		LOG_ERROR(LOG_CATEGORY, MAKE_ERROR_MSG("%s: %s"), aData.Path.string(), msg.Type, msg.Desc);
		msg;
		return;
	}

	assets::AssetManager::GetRegistry<ShaderAsset>().Register(aData.ID, std::move(shader));

#undef MAKE_ERROR_MSG
#undef LOG_CATEGORY
}

void ProcessScriptFile(const assets::FileProcessorData<Engine>& aData)
{
#define LOG_CATEGORY FILE_CATEGORY"->ProcessScriptFile"

	if (not HasExtension(aData.Path, ".lua"))
	{
		return;
	}

	std::ifstream file(aData.Path);

	ScriptResource resource = {
	};

	size_t fileSize = std::filesystem::file_size(aData.Path);
	resource.String.resize(fileSize);

	file.read(resource.String.data(), resource.String.size());

	assets::AssetManager::GetRegistry<ScriptResource>().Register(aData.ID, std::move(resource));

#undef LOG_CATEGORY
}

void ProcessScriptGraphFile(const assets::FileProcessorData<Engine>& aData)
{
#define LOG_CATEGORY FILE_CATEGORY"->ProcessScriptGraphFile"

	if (not HasExtension(aData.Path, ".sgf"))
	{
		return;
	}

	std::ifstream fileStream(aData.Path, std::ifstream::binary);
	if (not fileStream.is_open())
	{
		LOG_ERROR(LOG_CATEGORY, "Failed to load ScriptGraph resource! Failed to open file '%s'.", aData.Path.string());
		return;
	}

	//TODO: Load scriptgraph into memory.
	ScriptGraphResource resource = {
	};


	const size_t size = std::filesystem::file_size(aData.Path);

	resource.Data = std::make_unique<char[]>(size);
	resource.DataSize = size;

	std::filesystem::path metaPath = aData.Path;
	metaPath.replace_extension(".meta");
	if (std::filesystem::exists(metaPath))
	{
		resource.MetaFile = metaPath;
	}

	size_t cursor = 0;
	while (cursor < size && fileStream.read(resource.Data.get() + cursor, size - cursor))
	{
		cursor += fileStream.gcount();
	}

	assets::AssetManager::GetRegistry<ScriptGraphResource>().Register(aData.ID, std::move(resource));

#undef LOG_CATEGORY
}

#undef FILE_CATEGORY