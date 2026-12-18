#pragma once
#include <Core/RenderHardwareInterface/PImpl.hpp>
#include <Core/RenderHardwareInterface/Objects/ShaderResource.h>

struct TextureAsset
{
	graphics::PImpl<graphics::ShaderResource> ShaderResource;
};