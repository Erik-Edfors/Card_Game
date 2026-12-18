#pragma once
#include <Core/Assets/ResourceID.h>
#include <Implementations/CardGame/Defines.h>
#include <string>

namespace shared
{
	struct CardResource
	{
		std::string Name;
		std::string Description;
		cardgame::ResourceCount Cost;
		assets::ResourceID ScriptGraph;
	};
}