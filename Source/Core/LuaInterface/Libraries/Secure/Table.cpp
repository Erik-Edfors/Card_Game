#include "Table.h"

extern "C" {
#include <Core/lua/ltablib.c>

#include <Core/lua/lua.h>
#include <Core/lua/lualib.h>
#include <Core/lua/lauxlib.h>
}

static const luaL_Reg isolated_tab_funcs[] = {
  {"concat", tconcat},
  {"foreach", foreach},
  {"foreachi", foreachi},
  {"getn", getn},
  {"maxn", maxn},
  {"insert", tinsert},
  {"remove", tremove},
  {"setn", setn},
  {"sort", sort},
  {NULL, NULL}
};


LUALIB_API int isolated_luaopen_table(lua_State* L)
{
	luaL_register(L, LUA_TABLIBNAME, isolated_tab_funcs);
	return 1;
}

