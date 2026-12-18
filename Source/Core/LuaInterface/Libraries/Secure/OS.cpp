#include "OS.h"

extern "C" {
#include <Core/lua/loslib.c>

#include <Core/lua/lua.h>
#include <Core/lua/lualib.h>
#include <Core/lua/lauxlib.h>
}

static const luaL_Reg isolated_syslib[] = {
	{"clock",     os_clock},
	{"date",      os_date},
	{"difftime",  os_difftime},
	//{"execute",   os_execute},	// JUST NO
	//{"exit",      os_exit},		// NO
	{"getenv",    os_getenv},
	//{"remove",    os_remove},		// HELL NO
	//{"rename",    os_rename},		// NO WAY
	{"setlocale", os_setlocale},
	{"time",      os_time},
	//{"tmpname",   os_tmpname},	// creates a file on POSIX systems.
	{NULL, NULL}
};

int isolated_luaopen_os(lua_State* L)
{
	luaL_register(L, LUA_OSLIBNAME, isolated_syslib);
	return 1;
}