#include "LuaState.h"
#include "Libraries/Secure/Base.h"
#include "Libraries/Secure/Debug.h"
#include "Libraries/Secure/IO.h"
#include "Libraries/Secure/OS.h"
#include "Libraries/Secure/String.h"
#include "Libraries/Secure/Table.h"
#include "Libraries/Secure/Math.h"
#include "Libraries/Resources.h"

extern "C" {
#include <Core/lua/lua.h>
#include <Core/lua/lualib.h>
#include <Core/lua/lauxlib.h>
}

namespace LuaInterface
{
	LuaState::LuaState(lua_State* aState) :
		myState(aState)
	{

	}
	LuaState::~LuaState()
	{
		if (myState != nullptr)
		{
			lua_close(myState);
			myState = nullptr;
		}
	}

	LuaState LuaState::Create(STATE_TYPE aType)
	{
		lua_State* state = nullptr;
		switch (aType)
		{
		case STATE_TYPE_DEFAULT:
			state = luaL_newstate();

			luaopen_base(state);
			luaopen_debug(state);
			luaopen_os(state);
			luaopen_io(state);
			luaopen_string(state);
			luaopen_table(state);
			luaopen_package(state);
			luaopen_math(state);

			break;
		case STATE_TYPE_ISOLATED:
			state = luaL_newstate();

			isolated_luaopen_base(state);
			isolated_luaopen_debug(state);
			isolated_luaopen_os(state);
			isolated_luaopen_io(state);
			isolated_luaopen_string(state);
			isolated_luaopen_table(state);
			isolated_luaopen_math(state);

			break;
		default:
			//TODO: Log.
			break;
		}

		luaopen_resources(state);

		return LuaState(state);
	}
}