#pragma once
#include <Core/Assets/ResourceID.h>
#include <Core/CommonUtilities/Math/Vector4.hpp>

struct NodeCategoryResource
{
	std::string Name;
	std::string Description;
	assets::ResourceID Parent;
	CommonUtilities::Vector4f Color;
};