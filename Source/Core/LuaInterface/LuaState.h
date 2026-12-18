#pragma once
#include "Defines.h"
#include <filesystem>

extern "C" struct lua_State;

namespace LuaInterface
{
	class LuaState
	{
	public:
		~LuaState();

		static LuaState Create(STATE_TYPE aType);

		bool DoFile(const std::filesystem::path& aFile);

	private:
		LuaState(lua_State* aState);

		lua_State* myState;
	};
}