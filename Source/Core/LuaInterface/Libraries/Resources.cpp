#include "Resources.h"
#include "Resources/Script.h"

#include <Core/Assets/AssetManager.h>

#include <Core/Engine/Resources/TextResource.h>

extern "C" {
#include <Core/lua/lua.h>
#include <Core/lua/lualib.h>
#include <Core/lua/lauxlib.h>
}

static int formatid(lua_State* aState)
{
	luaL_checkstring(aState, 1);
	luaL_checkstring(aState, 2);

	const char* namespace_ = lua_tostring(aState, 1);
	const char* location = lua_tostring(aState, 2);

	std::string string = assets::AssetManager::FormatID(namespace_, location).GetString();
	lua_pushstring(aState, string.c_str());
	return 1;
}

static int gettext(lua_State* aState)
{
	luaL_checkstring(aState, 1);
	const char* rawId = lua_tostring(aState, 1);

	assets::ResourceID id = assets::ResourceID(rawId);

	const TextResource* resource = assets::AssetManager::GetRegistry<TextResource>().Get(id);
	lua_pushinteger(aState, reinterpret_cast<lua_Integer>(resource));
	return 0;
}

static int gettexture(lua_State* aState)
{
	return 0;
}

static int getfont(lua_State* aState)
{
	return 0;
}

static int getshader(lua_State* aState)
{
	return 0;
}

static int getscript(lua_State* aState)
{
	return 0;
}


static const int sentinel_ = 0;
#define sentinel	((void *)&sentinel_)

static int include(lua_State* aState)
{
	const char* id = luaL_checkstring(aState, 1);
	int i;
	lua_settop(aState, 1);  /* _INCLUDED table will be at index 2 */
	lua_getfield(aState, LUA_REGISTRYINDEX, "_INCLUDED");
	lua_getfield(aState, 2, id);
	if (lua_toboolean(aState, - 1))
	{  /* is it there? */
		if (lua_touserdata(aState, - 1) == sentinel)  /* check loops */
			luaL_error(aState, "loop or previous error loading module " LUA_QS, id);
		return 1;  /* package is already loaded */
	}
	
	const ScriptResource* resource = assets::AssetManager::GetRegistry<ScriptResource>().Get(id);
	if (resource == nullptr)
	{
		luaL_argerror(aState, 1, std::format("No script with id '{}' exists", id).c_str());
		return 0;
	}

	if (luaL_loadstring(aState, resource->String.c_str()) != 0)
	{
		luaL_error(aState, "error loading module from script %s", id);
	}

	lua_pushlightuserdata(aState, sentinel);
	lua_setfield(aState, 2, id);  /* _INCLUDED[name] = sentinel */
	lua_pushstring(aState, id);  /* pass name as argument to module */
	lua_call(aState, 1, 1);  /* run loaded module */
	if (!lua_isnil(aState, - 1))  /* non-nil return? */
		lua_setfield(aState, 2, id);  /* _INCLUDED[name] = returned value */
	lua_getfield(aState, 2, id);
	if (lua_touserdata(aState, - 1) == sentinel)
	{   /* module did not set a value? */
		lua_pushboolean(aState, 1);  /* use true as result */
		lua_pushvalue(aState, - 1);  /* extra copy to be returned */
		lua_setfield(aState, 2, id);  /* _INCLUDED[name] = true */
	}

	return 1;
}

static const luaL_Reg resources_funcs[] = {
	{ "formatid", formatid },
	{ NULL, NULL }
};

int luaopen_resources(lua_State* aState)
{
	luaL_findtable(aState, LUA_REGISTRYINDEX, "_INCLUDED", 2);
	lua_setfield(aState, -1, "included");

	luaL_register(aState, "resources", resources_funcs);
	lua_register(aState, "include", include);
	return 1;
}