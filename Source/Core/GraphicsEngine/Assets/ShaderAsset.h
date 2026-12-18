#pragma once
#include <Core/RenderHardwareInterface/PImpl.hpp>
#include <Core/RenderHardwareInterface/Objects/Shaders/Shader.h>

#include <memory>

struct ShaderAsset
{
	graphics::PImpl<graphics::Shader> Shader;

	std::unique_ptr<char[]> ByteCode;
	size_t ByteCodeSize;
};