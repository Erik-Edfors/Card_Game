#include "String.h"

extern "C" {
#include <Core/lua/lstrlib.c>

#include <Core/lua/lua.h>
#include <Core/lua/lualib.h>
#include <Core/lua/lauxlib.h>
}

static const luaL_Reg isolated_strlib[] = {
		{"byte", str_byte},
		{"char", str_char},
		{"dump", str_dump},
		{"find", str_find},
		{"format", str_format},
		{"gfind", gfind_nodef},
		{"gmatch", gmatch},
		{"gsub", str_gsub},
		{"len", str_len},
		{"lower", str_lower},
		{"match", str_match},
		{"rep", str_rep},
		{"reverse", str_reverse},
		{"sub", str_sub},
		{"upper", str_upper},
		{NULL, NULL}
};

static void isolated_createmetatable(lua_State* L)
{
	lua_createtable(L, 0, 1);  /* create metatable for strings */
	lua_pushliteral(L, "");  /* dummy string */
	lua_pushvalue(L, -2);
	lua_setmetatable(L, -2);  /* set string metatable */
	lua_pop(L, 1);  /* pop dummy string */
	lua_pushvalue(L, -2);  /* string library... */
	lua_setfield(L, -2, "__index");  /* ...is the __index metamethod */
	lua_pop(L, 1);  /* pop metatable */
}

/*
** Open string library
*/
int isolated_luaopen_string(lua_State* L)
{
	luaL_register(L, LUA_STRLIBNAME, isolated_strlib);
#if defined(LUA_COMPAT_GFIND)
	lua_getfield(L, -1, "gmatch");
	lua_setfield(L, -2, "gfind");
#endif
	isolated_createmetatable(L);
	return 1;
}