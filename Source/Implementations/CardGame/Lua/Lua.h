#pragma once

struct lua_State;

namespace cardgame
{
	class Game;

	void lua_setgame(lua_State* aState, Game* aGame);

	void lua_callgameevents(lua_State* aState);

	int luaopen_cardgame(lua_State* aState);
}