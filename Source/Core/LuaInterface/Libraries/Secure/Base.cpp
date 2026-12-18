#include "Base.h"

extern "C" {
#include <Core/lua/lbaselib.c>

#include <Core/lua/lua.h>
#include <Core/lua/lualib.h>
#include <Core/lua/lauxlib.h>
}

static const luaL_Reg isolated_base_funcs[] = {
	{"assert", luaB_assert},
	{"collectgarbage", luaB_collectgarbage},
	//{"dofile", luaB_dofile},	//TODO replace with own
	{"error", luaB_error},
	{"gcinfo", luaB_gcinfo},
	{"getfenv", luaB_getfenv},
	{"getmetatable", luaB_getmetatable},
	//{"loadfile", luaB_loadfile},			//TODO Replace with own
	//{"load", luaB_load},					//TODO Replace with own that dissallows byte code
	//{"loadstring", luaB_loadstring},		//TODO Replace with own that dissallows byte code (might not already)
	{"next", luaB_next},
	{"pcall", luaB_pcall},
	//{"print", luaB_print},				//TODO Replace
	{"rawequal", luaB_rawequal},
	{"rawget", luaB_rawget},
	{"rawset", luaB_rawset},
	{"select", luaB_select},
	{"setfenv", luaB_setfenv},
	{"setmetatable", luaB_setmetatable},
	{"tonumber", luaB_tonumber},
	{"tostring", luaB_tostring},
	{"type", luaB_type},
	{"unpack", luaB_unpack},
	{"xpcall", luaB_xpcall},
	{NULL, NULL}
};

static const luaL_Reg isolated_co_funcs[] = {
	{"create", luaB_cocreate},
	{"resume", luaB_coresume},
	{"running", luaB_corunning},
	{"status", luaB_costatus},
	{"wrap", luaB_cowrap},
	{"yield", luaB_yield},
	{NULL, NULL}
};

static void isolated_base_open(lua_State* aState)
{
	/* set global _G */
	lua_pushvalue(aState, LUA_GLOBALSINDEX);
	lua_setglobal(aState, "_G");
	/* open lib into global table */
	luaL_register(aState, "_G", isolated_base_funcs);
	lua_pushliteral(aState, LUA_VERSION);
	lua_setglobal(aState, "_VERSION");  /* set global _VERSION */
	/* `ipairs' and `pairs' need auxliliary functions as upvalues */
	auxopen(aState, "ipairs", luaB_ipairs, ipairsaux);
	auxopen(aState, "pairs", luaB_pairs, luaB_next);
	/* `newproxy' needs a weaktable as upvalue */
	lua_createtable(aState, 0, 1);  /* new table `w' */
	lua_pushvalue(aState, -1);  /* `w' will be its own metatable */
	lua_setmetatable(aState, -2);
	lua_pushliteral(aState, "kv");
	lua_setfield(aState, -2, "__mode");  /* metatable(w).__mode = "kv" */
	lua_pushcclosure(aState, luaB_newproxy, 1);
	lua_setglobal(aState, "newproxy");  /* set global `newproxy' */
}

int isolated_luaopen_base(lua_State* L)
{
	isolated_base_open(L);
	luaL_register(L, LUA_COLIBNAME, isolated_co_funcs);
	return 2;
}