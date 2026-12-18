#include "Debug.h"

extern "C" {
#include <Core/lua/ldblib.c>

#include <Core/lua/lua.h>
#include <Core/lua/lualib.h>
#include <Core/lua/lauxlib.h>
}

static const luaL_Reg isolated_dblib[] = {
	//{"debug", db_debug},	//TODO: Replace
	{"getfenv", db_getfenv},
	{"gethook", db_gethook},
	{"getinfo", db_getinfo},
	{"getlocal", db_getlocal},
	{"getregistry", db_getregistry},
	{"getmetatable", db_getmetatable},
	{"getupvalue", db_getupvalue},
	{"setfenv", db_setfenv},
	{"sethook", db_sethook},
	{"setlocal", db_setlocal},
	{"setmetatable", db_setmetatable},
	{"setupvalue", db_setupvalue},
	{"traceback", db_errorfb},
	{NULL, NULL}
};

int isolated_luaopen_debug(lua_State* L)
{
	luaL_register(L, LUA_DBLIBNAME, isolated_dblib);
	return 1;
}