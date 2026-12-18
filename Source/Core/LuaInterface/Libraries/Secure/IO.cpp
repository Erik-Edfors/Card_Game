#include "IO.h"

extern "C" {
#include <Core/lua/liolib.c>

#include <Core/lua/lua.h>
#include <Core/lua/lualib.h>
#include <Core/lua/lauxlib.h>
}

static const luaL_Reg isolated_iolib[] = {
  {"close", io_close},
  {"flush", io_flush},
  {"input", io_input},
  {"lines", io_lines},
  {"open", io_open},
  {"output", io_output},
  {"popen", io_popen},
  {"read", io_read},
  {"tmpfile", io_tmpfile},
  {"type", io_type},
  {"write", io_write},
  {NULL, NULL}
};


static const luaL_Reg isolated_flib[] = {
  {"close", io_close},
  {"flush", f_flush},
  {"lines", f_lines},
  {"read", f_read},
  {"seek", f_seek},
  {"setvbuf", f_setvbuf},
  {"write", f_write},
  {"__gc", io_gc},
  {"__tostring", io_tostring},
  {NULL, NULL}
};


static void isolated_createmeta(lua_State* L)
{
    luaL_newmetatable(L, LUA_FILEHANDLE);  /* create metatable for file handles */
    lua_pushvalue(L, -1);  /* push metatable */
    lua_setfield(L, -2, "__index");  /* metatable.__index = metatable */
    luaL_register(L, NULL, isolated_flib);  /* file methods */
}


static void isolated_createstdfile(lua_State* L, FILE* f, int k, const char* fname)
{
    *newfile(L) = f;
    if (k > 0)
    {
        lua_pushvalue(L, -1);
        lua_rawseti(L, LUA_ENVIRONINDEX, k);
    }
    lua_setfield(L, -2, fname);
}

//int isolated_luaopen_io(lua_State* L)
//{
//	isolated_createmeta(L);
//	/* create (private) environment (with fields IO_INPUT, IO_OUTPUT, __close) */
//	lua_createtable(L, 2, 1);
//	lua_replace(L, LUA_ENVIRONINDEX);
//	/* open library */
//	luaL_register(L, LUA_IOLIBNAME, isolated_iolib);
//	/* create (and set) default files */
//	isolated_createstdfile(L, stdin, IO_INPUT, "stdin");	//TODO Replace with console input stream?
//	isolated_createstdfile(L, stdout, IO_OUTPUT, "stdout");	//TODO Replace with debug out.
//	isolated_createstdfile(L, stderr, 0, "stderr");			//TODO Replace with error log.
//	/* create environment for 'popen' */
//	lua_getfield(L, -1, "popen");
//	lua_createtable(L, 0, 1);
//	lua_pushcfunction(L, io_pclose);
//	lua_setfield(L, -2, "__close");
//	lua_setfenv(L, -2);
//	lua_pop(L, 1);  /* pop 'popen' */
//	/* set default close function */
//	lua_pushcfunction(L, io_fclose);
//	lua_setfield(L, LUA_ENVIRONINDEX, "__close");
//	return 1;
//}

int isolated_luaopen_io(lua_State* L)	// Do not think I can make this secure.
{
	return 0;
}