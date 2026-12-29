#include "Lua.h"
#include "Game.h"
#include "GameObject.h"
#include "Commands.h"
#include "Task.h"

#include <Core/Logger/Logger.h>

#include <format>
#include <ranges>

extern "C" {
#include <Core/lua/lua.h>
#include <Core/lua/lualib.h>
#include <Core/lua/lauxlib.h>
}

#define FILE_CATEGORY "CardGame/Lua.cpp"

#define CARDGAMEAPI_REGISTRY "_CARDGAMEAPI"

namespace cardgame
{
	static CommonUtilities::EventListener locListener;

	class GameController : public GameObject
	{
	public:
		static bool PushTask(Game& aGame, Task* aTask) { return GameObject::PushTask(aGame, aTask); };
		static bool RetractTask(Game& aGame, Task* aTask) { return GameObject::RetractTask(aGame, aTask); };

		static bool Do(Game& aGame, RunScriptCommand aCommand, RunScriptCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };

		static bool Do(Game& aGame, PlayCommand aCommand, PlayCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, MoveCardCommand aCommand, MoveCardCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, CreateCardCommand aCommand, CreateCardCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, RemoveCardCommand aCommand, RemoveCardCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, CreateLocationCommand aCommand, CreateLocationCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, RemoveLocationCommand aCommand, RemoveLocationCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, CreatePlayerCommand aCommand, CreatePlayerCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, RemovePlayerCommand aCommand, RemovePlayerCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, StartCommand aCommand, StartCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, EndTurnCommand aCommand, EndTurnCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, HealPlayerCommand aCommand, HealPlayerCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, DamagePlayerCommand aCommand, DamagePlayerCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, AddPlayerResourcesCommand aCommand, AddPlayerResourcesCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, RemovePlayerResourcesCommand aCommand, RemovePlayerResourcesCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, SetPlayerNameCommand aCommand, SetPlayerNameCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };

		static bool Do(Game& aGame, SetSeedCommand aCommand, SetSeedCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
		static bool Do(Game& aGame, GenerateUniformRandomIntegerCommand aCommand, GenerateUniformRandomIntegerCommand::Result* outResult = nullptr) { return GameObject::Do(aGame, aCommand, outResult); };
	};

	template<class _CommandTy>
	static bool lua_do_command(Game& aGame, _CommandTy aCommand, typename _CommandTy::Result* outResult = nullptr)
	{
		return GameController::Do(aGame, aCommand, outResult);
	}

	static Game* getgame(lua_State* aState)
	{
		lua_getfield(aState, LUA_REGISTRYINDEX, CARDGAMEAPI_REGISTRY);
		lua_getfield(aState, -1, "game");

		if (not lua_islightuserdata(aState, -1))
		{
			lua_pop(aState, 2);
			lua_pushstring(aState, "Invalid state error, game was in an invalid state");
			lua_error(aState);
			return nullptr;
		}

		Game* game = reinterpret_cast<Game*>(lua_touserdata(aState, -1));
		lua_pop(aState, 2);

		return game;
	}

	static const Player* lua_checkplayer(lua_State* aState, Game* aGame, int numArg)
	{
		lua_Integer i = lua_tointeger(aState, numArg);
		if (i == 0 && !lua_isnumber(aState, numArg))
		{
			const char* type = lua_typename(aState, lua_type(aState, numArg));
			luaL_argerror(aState, numArg, std::format("expected PlayerID (number), got {}", type).c_str());
			return nullptr;
		}
		const PlayerID playerId = { .Handle = static_cast<unsigned int>(i) };

		const Player* player = aGame->GetPlayer(playerId);
		if (player == nullptr)
		{
			luaL_argerror(aState, numArg, "was not a valid player id");
			return nullptr;
		}

		return player;
	}

	static const Card* lua_checkcard(lua_State* aState, Game* aGame, int numArg)
	{
		lua_Integer i = lua_tointeger(aState, numArg);
		if (i == 0 && !lua_isnumber(aState, numArg))
		{
			const char* type = lua_typename(aState, lua_type(aState, numArg));
			luaL_argerror(aState, numArg, std::format("expected CardID (number), got {}", type).c_str());
			return nullptr;
		}
		const CardID cardId = { .Handle = static_cast<unsigned int>(i) };

		const Card* card = aGame->GetCard(cardId);
		if (card == nullptr)
		{
			luaL_argerror(aState, numArg, "was not a valid card id");
			return nullptr;
		}

		return card;
	}

	static const Location* lua_checklocation(lua_State* aState, Game* aGame, int numArg)
	{
		lua_Integer i = lua_tointeger(aState, numArg);
		if (i == 0 && !lua_isnumber(aState, numArg))
		{
			const char* type = lua_typename(aState, lua_type(aState, numArg));
			luaL_argerror(aState, numArg, std::format("expected LocationID (number), got {}", type).c_str());
			return nullptr;
		}
		const LocationID locationId = { .Handle = static_cast<unsigned int>(i) };

		const Location* location = aGame->GetLocation(locationId);
		if (location == nullptr)
		{
			luaL_argerror(aState, numArg, "was not a valid location id");
			return nullptr;
		}

		return location;
	}

	static int ourNextTaskIndex = 1;
	class TargetCardsTaskLuaWrapper : public TargetCardsTask
	{
	public:
		TargetCardsTaskLuaWrapper(lua_State* aState, int aNdx) noexcept :
			myState(aState),
			myTaskIndex(ourNextTaskIndex++)
		{
			lua_pushvalue(aState, aNdx);
			lua_getfield(aState, LUA_REGISTRYINDEX, "tasks");
			lua_pushvalue(aState, -2);
			lua_setfield(aState, -2, std::to_string(myTaskIndex).c_str());
			lua_pop(aState, 2);
		}

		~TargetCardsTaskLuaWrapper()
		{
			if (myState != nullptr)
			{
				lua_getfield(myState, LUA_REGISTRYINDEX, "tasks");
				lua_pushnil(myState);
				lua_setfield(myState, -2, std::to_string(myTaskIndex).c_str());
			}
		}

		TASK_TYPE GetType() const override
		{
			return TASK_TARGET_CARDS;
		}
		const char* GetDescriptor() const override
		{
			PushTask();
			lua_getfield(myState, -1, "get_prompt");
			if (lua_isfunction(myState, -1))
			{
				lua_pushvalue(myState, -2);
				lua_pcall(myState, 1, 1, 0);
				myPromptCache = luaL_checkstring(myState, -1);
				lua_pop(myState, 2);
				return myPromptCache.c_str();
			}
			return "ERROR";
		}
		bool IsFinished() const override
		{
			PushTask();
			lua_getfield(myState, -1, "get_finished");
			if (lua_isfunction(myState, -1))
			{
				lua_pushvalue(myState, -2);
				lua_pcall(myState, 1, 1, 0);
				bool result = lua_toboolean(myState, -1);
				lua_pop(myState, 2);
				return result;
			}
			return false;
		}
		PlayerID GetAuthority() const override
		{
			Game* game = getgame(myState);
			PushTask();
			lua_getfield(myState, -1, "get_authority");
			if (lua_isfunction(myState, -1))
			{
				lua_pushvalue(myState, -2);
				lua_pcall(myState, 1, 1, 0);
				const Player* result = lua_checkplayer(myState, game, -1);
				lua_pop(myState, 2);
				if (result != nullptr)
				{
					return result->GetID();
				}
			}
			return INVALID_PLAYER_ID;
		}

		unsigned int GetMinTargets() const override
		{
			PushTask();
			lua_getfield(myState, -1, "get_min");
			if (lua_isfunction(myState, -1))
			{
				lua_pushvalue(myState, -2);
				lua_pcall(myState, 1, 1, 0);
				unsigned int result = static_cast<unsigned int>(luaL_checkinteger(myState, -1));
				lua_pop(myState, 2);
				return result;
			}
			return 1;
		}
		unsigned int GetMaxTargets() const override
		{
			PushTask();
			lua_getfield(myState, -1, "get_max");
			if (lua_isfunction(myState, -1))
			{
				lua_pushvalue(myState, -2);
				lua_pcall(myState, 1, 1, 0);
				unsigned int result = static_cast<unsigned int>(luaL_checkinteger(myState, -1));
				lua_pop(myState, 2);
				return result;
			}
			return 1;
		}
		bool IsValidTarget(TargetID aID) const override
		{
			PushTask();
			lua_getfield(myState, -1, "is_valid_target");
			if (lua_isfunction(myState, -1))
			{
				lua_pushvalue(myState, -2);
				lua_pushinteger(myState, static_cast<lua_Integer>(aID.Handle));
				lua_pcall(myState, 2, 1, 0);
				bool result = lua_toboolean(myState, -1);
				lua_pop(myState, 2);
				return result;
			}
			return 1;
		}
		bool Submit(TargetID* aTargets, size_t aNumTargets) override
		{
			PushTask();
			lua_getfield(myState, -1, "is_valid_target");
			if (lua_isfunction(myState, -1))
			{
				lua_newtable(myState);
				for (size_t i = 0; i < aNumTargets; i++)
				{
					lua_pushinteger(myState, static_cast<lua_Integer>(i));
					lua_pushinteger(myState, static_cast<lua_Integer>(aTargets[i].Handle));
					lua_settable(myState, -3);
				}

				lua_pushvalue(myState, -2);
				lua_pushvalue(myState, -2);
				lua_pcall(myState, 2, 1, 0);
				bool result = lua_toboolean(myState, -1);
				lua_pop(myState, 2);
				return result;
			}
			return 1;
		}

	private:
		void PushTask() const
		{
			lua_getfield(myState, LUA_REGISTRYINDEX, "tasks");
			lua_getfield(myState, -1, std::to_string(myTaskIndex).c_str());
			lua_remove(myState, -2);
		}

		lua_State* myState;
		int myTaskIndex;
		mutable std::string myPromptCache;
	};



	static int add_event(lua_State* aState)
	{
		const char* event = luaL_checkstring(aState, 1);
		if (not lua_isfunction(aState, 2))
		{
			luaL_typerror(aState, 2, lua_typename(aState, LUA_TFUNCTION));
		}

		lua_getfield(aState, LUA_REGISTRYINDEX, CARDGAMEAPI_REGISTRY);
		lua_getfield(aState, -1, "events");
		lua_getfield(aState, -1, event);

		if (not lua_istable(aState, -1))
		{
			luaL_argerror(aState, 2, std::format("No event called '{}' found", event).c_str());
		}

		lua_pushvalue(aState, 2);
		lua_setfield(aState, -2, std::to_string(lua_objlen(aState, -2) + 1).c_str());

		lua_pop(aState, 3);

		return 0;
	}

	static int push_task(lua_State* aState)
	{
		Game* game = getgame(aState);

		luaL_checktype(aState, -1, LUA_TTABLE);

		lua_getfield(aState, -1, "get_type");
		if (lua_isfunction(aState, -1))
		{
			lua_pushvalue(aState, -2);
			if (lua_pcall(aState, 1, 1, 0) == 0)
			{
				lua_error(aState);
				return 0;
			}
			if (not lua_isstring(aState, -1))
			{
				lua_pop(aState, 1);
				lua_pushstring(aState, "Task does not implement function 'get_type'");
				lua_error(aState);
			}
			const char* rawType = lua_tostring(aState, -1);

			switch (CommonUtilities::StringHash(rawType))
			{
			case "TASK_TARGET_CARDS"_hash:
			{
				Task* task = new TargetCardsTaskLuaWrapper(aState, -1);

				// LUA_REGISTRYINDEX[pointer][taskTable] = pointer
				lua_getfield(aState, LUA_REGISTRYINDEX, "pointers");
				lua_pushvalue(aState, -3);	// Push task table
				lua_pushlightuserdata(aState, task);
				lua_settable(aState, -3);
				lua_pop(aState, 1);

				GameController::PushTask(*game, task);
				break;
			}
			default:
			{
				lua_pop(aState, 2);
				lua_pushstring(aState, "Task does not implement function 'get_type'");
				lua_error(aState);
				return 0;
			}
			}

			lua_pop(aState, 2);

			lua_pushboolean(aState, true);
			return 1;
		}
		else
		{
			lua_pop(aState, 1);
			lua_pushstring(aState, "Task does not implement function 'get_type'");
			lua_error(aState);
			return 0;
		}
	}
	static int retract_task(lua_State* aState)
	{
		Game* game = getgame(aState);

		luaL_checktype(aState, -1, LUA_TTABLE);

		// LUA_REGISTRYINDEX[pointer][taskTable] = pointer
		lua_getfield(aState, LUA_REGISTRYINDEX, "pointers");
		lua_pushvalue(aState, -2);
		lua_gettable(aState, -2);

		if (not lua_islightuserdata(aState, -1))
		{
			lua_pop(aState, 2);
			lua_pushstring(aState, "Task was not pushed");
			lua_error(aState);
			return 0;
		}

		Task* task = reinterpret_cast<Task*>(lua_touserdata(aState, -1));
		lua_pop(aState, 1);

		// Remove pointer
		lua_pushvalue(aState, -2);
		lua_pushnil(aState);
		lua_settable(aState, -2);

		lua_pop(aState, 1);

		GameController::RetractTask(*game, task);

		delete task;

		lua_pushboolean(aState, true);
		return 1;
	}

	static int play_card(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);
		const Card* card = lua_checkcard(aState, game, 2);

		if (not lua_isboolean(aState, 3))
		{
			luaL_typerror(aState, 3, lua_typename(aState, LUA_TBOOLEAN));
		}
		bool ignoreCost = lua_toboolean(aState, 3);

		PlayCommand command = {
			.Player = player->GetID(),
			.Card = card->GetID(),
			.IgnoreCost = ignoreCost
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int move_card(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Card* card = lua_checkcard(aState, game, 1);
		const Location* location = lua_checklocation(aState, game, 2);

		MoveCardCommand command = {
			.Card = card->GetID(),
			.Location = location->GetID()
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int create_card(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);
		const Location* location = lua_checklocation(aState, game, 2);
		const char* stringId = luaL_checkstring(aState, 3);

		CardFactoryID id(CommonUtilities::StringHash(stringId).Hash);

		CreateCardCommand command = {
			.Owner = player->GetID(),
			.Location = location->GetID(),
			.FactoryID = id,
		};
		CreateCardCommand::Result result;

		if (not lua_do_command(*game, command, &result))
		{
			return 0;
		}

		lua_pushinteger(aState, result.Card.Handle);

		return 1;
	}
	static int remove_card(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Card* card = lua_checkcard(aState, game, 1);

		RemoveCardCommand command = {
			.Card = card->GetID()
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int create_location(lua_State* aState)
	{
		Game* game = getgame(aState);

		CreateLocationCommand command = {
		};
		CreateLocationCommand::Result result;

		if (not lua_do_command(*game, command, &result))
		{
			return 0;
		}

		lua_pushinteger(aState, result.Location.Handle);

		return 1;
	}
	static int remove_location(lua_State* aState)
	{
		Game* game = getgame(aState);

		RemoveLocationCommand command = {
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int create_player(lua_State* aState)
	{
		Game* game = getgame(aState);

		CreatePlayerCommand command = {
		};
		CreatePlayerCommand::Result result;

		if (not lua_do_command(*game, command, &result))
		{
			return 0;
		}

		lua_pushinteger(aState, result.Player.Handle);

		return 1;
	}
	static int remove_player(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);

		RemovePlayerCommand command = {
			.Player = player->GetID()
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int end_turn(lua_State* aState)
	{
		Game* game = getgame(aState);

		EndTurnCommand command = {
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int heal_player(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);
		const Card* card = lua_checkcard(aState, game, 2);
		int amount = static_cast<int>(luaL_checkinteger(aState, 3));

		HealPlayerCommand command = {
			.Source = card->GetID(),
			.Target = player->GetID(),
			.Amount = amount
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int damage_player(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);
		const Card* card = lua_checkcard(aState, game, 2);
		int amount = static_cast<int>(luaL_checkinteger(aState, 3));

		DamagePlayerCommand command = {
			.Source = card->GetID(),
			.Target = player->GetID(),
			.Amount = amount
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int add_resources(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);
		const Card* card = lua_checkcard(aState, game, 2);
		int amount = static_cast<int>(luaL_checkinteger(aState, 3));

		RemovePlayerResourcesCommand command = {
			.Source = card->GetID(),
			.Target = player->GetID(),
			.Amount = amount
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int remove_resources(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);
		const Card* card = lua_checkcard(aState, game, 2);
		int amount = static_cast<int>(luaL_checkinteger(aState, 3));

		RemovePlayerResourcesCommand command = {
			.Source = card->GetID(),
			.Target = player->GetID(),
			.Amount = amount
		};

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 1;
	}
	static int set_name(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);
		size_t nameLen;
		const char* name = luaL_checklstring(aState, 2, &nameLen);

		if (nameLen >= MAX_PLAYER_NAME_SIZE)
		{
			luaL_argerror(aState, 2, std::format("Name size must be less than {}", MAX_PLAYER_NAME_SIZE - 1).c_str());
			return 0;
		}

		SetPlayerNameCommand command = {
			.Player = player->GetID(),
			.Name = {}
		};
		std::copy(name, name + nameLen, command.Name);
		command.Name[nameLen] = '\0';	// nameLen is allways lower than MAX_PLAYER_NAME_SIZE

		if (not lua_do_command(*game, command))
		{
			return 0;
		}

		return 0;
	}
	static int get_random_int(lua_State* aState)
	{
		int min = static_cast<int>(luaL_checkinteger(aState, 1));
		int max = static_cast<int>(luaL_checkinteger(aState, 2));

		Game* game = getgame(aState);

		GenerateUniformRandomIntegerCommand command = {
			.Min = min,
			.Max = max
		};
		GenerateUniformRandomIntegerCommand::Result result;
		if (not lua_do_command(*game, command, &result))
		{
			return 0;
		}

		lua_pushinteger(aState, result.Number);

		return 1;
	}

	static int get_owner(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Card* card = lua_checkcard(aState, game, 1);

		lua_pushinteger(aState, static_cast<lua_Integer>(card->GetOwner().Handle));

		return 1;
	}

	static int get_deck(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);

		lua_pushinteger(aState, static_cast<lua_Integer>(player->GetDeckLocation().Handle));

		return 1;
	}

	static int get_hand(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);

		lua_pushinteger(aState, static_cast<lua_Integer>(player->GetHandLocation().Handle));

		return 1;
	}

	static int get_play(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);

		lua_pushinteger(aState, static_cast<lua_Integer>(player->GetPlayLocation().Handle));

		return 1;
	}

	static int get_discard(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Player* player = lua_checkplayer(aState, game, 1);

		lua_pushinteger(aState, static_cast<lua_Integer>(player->GetDiscardLocation().Handle));

		return 1;
	}

	static int get_card(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Location* location = lua_checklocation(aState, game, 1);
		unsigned int index = static_cast<unsigned int>(luaL_checkinteger(aState, 2));

		const size_t numCards = location->GetNumCards();
		if (index >= numCards)
		{
			luaL_argerror(aState, 2, std::format("Was outside range [0, {}]", numCards).c_str());
			return 0;
		}

		cardgame::CardID card;
		location->GetCards(&card, index, 1);

		lua_pushinteger(aState, static_cast<lua_Integer>(card.Handle));

		return 1;
	}

	static int get_num_cards(lua_State* aState)
	{
		Game* game = getgame(aState);

		const Location* location = lua_checklocation(aState, game, 1);

		lua_pushinteger(aState, static_cast<lua_Integer>(location->GetNumCards()));

		return 1;
	}

	static int is_card(lua_State* aState)
	{
		Game* game = getgame(aState);

		return lua_checkcard(aState, game, 1) != nullptr;
	}

	static int is_location(lua_State* aState)
	{
		Game* game = getgame(aState);

		return lua_checklocation(aState, game, 1) != nullptr;
	}

	static int is_player(lua_State* aState)
	{
		Game* game = getgame(aState);

		return lua_checkplayer(aState, game, 1) != nullptr;
	}


	static const luaL_Reg cardgame_funcs[] = {
		{ "add_event", add_event },
		{ "push_task", push_task },
		{ "retract_task", retract_task },
		{ "play_card", play_card },
		{ "move_card", move_card },
		{ "create_card", create_card },
		{ "remove_card", remove_card },
		{ "create_location", create_location },
		{ "remove_location", remove_location },
		{ "create_player", create_player },
		{ "remove_player", remove_player },
		{ "end_turn", end_turn },
		{ "heal_player", heal_player },
		{ "damage_player", damage_player },
		{ "add_resources", add_resources },
		{ "remove_resources", remove_resources },
		{ "set_name", set_name },
		{ "get_random_int", get_random_int },
		{ "get_owner", get_owner },		// TODO get owner of card.
		{ "get_deck", get_deck },
		{ "get_hand", get_hand },
		{ "get_play", get_play },
		{ "get_discard", get_discard },
		{ "get_card", get_card },		//TODO should get a card from a location at an index
		{ "get_num_cards", get_num_cards },
		{ "is_card", is_card },
		{ "is_location", is_location },
		{ "is_player", is_player },
		{ NULL, NULL }
	};

	static const std::unordered_map<CommonUtilities::StringHash, const char*> cardgame_event_map = {
		{ "EVENT_TASK_FINISHED", "EVENT_TASK_FINISHED" },
		{ "EVENT_CARD_ENTERED", "EVENT_CARD_ENTERED" },
		{ "EVENT_CARD_LEFT", "EVENT_CARD_LEFT" },
		{ "EVENT_CARD_MOVED", "EVENT_CARD_MOVED" },
		{ "EVENT_CARD_PLAYED", "EVENT_CARD_PLAYED" },
		{ "EVENT_CARD_CREATED", "EVENT_CARD_CREATED" },
		{ "EVENT_CARD_REMOVED", "EVENT_CARD_REMOVED" },
		{ "EVENT_TURN_BEGIN", "EVENT_TURN_BEGIN" },
		{ "EVENT_TURN_END", "EVENT_TURN_END" },
		{ "EVENT_LOCATION_CREATED", "EVENT_LOCATION_CREATED" },
		{ "EVENT_LOCATION_REMOVED", "EVENT_LOCATION_REMOVED" },
		{ "EVENT_PLAYER_CREATED", "EVENT_PLAYER_CREATED" },
		{ "EVENT_PLAYER_REMOVED", "EVENT_PLAYER_REMOVED" },
		{ "EVENT_PLAYER_HEALED", "EVENT_PLAYER_HEALED" },
		{ "EVENT_PLAYER_DAMAGED", "EVENT_PLAYER_DAMAGED" },
		{ "EVENT_PLAYER_HEALTH_CHANGED", "EVENT_PLAYER_HEALTH_CHANGED" },
		{ "EVENT_PLAYER_NAME_CHANGED", "EVENT_PLAYER_NAME_CHANGED" },
		{ "EVENT_PLAYER_GAINED_RESOURCES", "EVENT_PLAYER_GAINED_RESOURCES" },
		{ "EVENT_PLAYER_LOST_RESOURCES", "EVENT_PLAYER_LOST_RESOURCES" },
		{ "EVENT_PLAYER_RESOURCES_CHANGED", "EVENT_PLAYER_RESOURCES_CHANGED" }
	};

	static void initeventstable(lua_State* aState)
	{
		for (const char* event : std::views::values(cardgame_event_map))
		{
			lua_newtable(aState);
			lua_setfield(aState, -2, event);
		}
	}

	void lua_setgame(lua_State* aState, Game* aGame)
	{
		locListener.StopListen();
		locListener.ClearEvents();
		locListener.SetPusher(nullptr);

		if (aGame != nullptr)
		{
			locListener.SetPusher(&aGame->GetEventPusher());

			locListener.BeginListen(Game::EVENT_TASK_FINISHED);
			locListener.BeginListen(Game::EVENT_CARD_MOVED);
			locListener.BeginListen(Game::EVENT_CARD_PLAYED);
			locListener.BeginListen(Game::EVENT_CARD_CREATED);
			locListener.BeginListen(Game::EVENT_CARD_REMOVED);
			locListener.BeginListen(Game::EVENT_TURN_BEGIN);
			locListener.BeginListen(Game::EVENT_TURN_END);
			locListener.BeginListen(Game::EVENT_LOCATION_CREATED);
			locListener.BeginListen(Game::EVENT_LOCATION_REMOVED);
			locListener.BeginListen(Game::EVENT_PLAYER_CREATED);
			locListener.BeginListen(Game::EVENT_PLAYER_REMOVED);
			locListener.BeginListen(Game::EVENT_PLAYER_HEALED);
			locListener.BeginListen(Game::EVENT_PLAYER_DAMAGED);
			locListener.BeginListen(Game::EVENT_PLAYER_HEALTH_CHANGED);
			locListener.BeginListen(Game::EVENT_PLAYER_NAME_CHANGED);
			locListener.BeginListen(Game::EVENT_PLAYER_GAINED_RESOURCES);
			locListener.BeginListen(Game::EVENT_PLAYER_LOST_RESOURCES);
			locListener.BeginListen(Game::EVENT_PLAYER_RESOURCES_CHANGED);

			lua_getfield(aState, LUA_REGISTRYINDEX, CARDGAMEAPI_REGISTRY);
			lua_pushlightuserdata(aState, aGame);
			lua_setfield(aState, -2, "game");
			lua_pop(aState, 1);
		}
		else
		{
			lua_getfield(aState, LUA_REGISTRYINDEX, CARDGAMEAPI_REGISTRY);
			lua_pushnil(aState);
			lua_setfield(aState, -2, "game");
			lua_pop(aState, 1);
		}
	}

	static int lua_pusheventdata(lua_State* aState, CommonUtilities::StringHash aEvent, const CommonUtilities::Something& aData)
	{
		lua_newtable(aState);

		switch (aEvent)
		{
		case "EVENT_TASK_FINISHED"_hash:
		{
			const Game::EventTaskFinished& data = *aData.Get<Game::EventTaskFinished>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Type));
			lua_setfield(aState, -2, "type");
		}
		break;
		case "EVENT_CARD_ENTERED"_hash:
		{
			const Game::EventCardEntered& data = *aData.Get<Game::EventCardEntered>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Card.Handle));
			lua_setfield(aState, -2, "card");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Location.Handle));
			lua_setfield(aState, -2, "location");
		}
		break;
		case "EVENT_CARD_LEFT"_hash:
		{
			const Game::EventCardLeft& data = *aData.Get<Game::EventCardLeft>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Card.Handle));
			lua_setfield(aState, -2, "card");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Location.Handle));
			lua_setfield(aState, -2, "location");
		}
		break;
		case "EVENT_CARD_MOVED"_hash:
		{
			const Game::EventCardMoved& data = *aData.Get<Game::EventCardMoved>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Card.Handle));
			lua_setfield(aState, -2, "card");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.From.Handle));
			lua_setfield(aState, -2, "from");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.To.Handle));
			lua_setfield(aState, -2, "to");
		}
		break;
		case "EVENT_CARD_PLAYED"_hash:
		{
			const Game::EventCardPlayed& data = *aData.Get<Game::EventCardPlayed>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Card.Handle));
			lua_setfield(aState, -2, "card");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
			lua_pushboolean(aState, data.Payed);
			lua_setfield(aState, -2, "payed");
		}
		break;
		case "EVENT_CARD_CREATED"_hash:
		{
			const Game::EventCardCreated& data = *aData.Get<Game::EventCardCreated>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Card.Handle));
			lua_setfield(aState, -2, "card");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Location.Handle));
			lua_setfield(aState, -2, "location");
		}
		break;
		case "EVENT_CARD_REMOVED"_hash:
		{
			const Game::EventCardRemoved& data = *aData.Get<Game::EventCardRemoved>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Card.Handle));
			lua_setfield(aState, -2, "card");
		}
		break;
		case "EVENT_TURN_BEGIN"_hash:
		{
			const Game::EventTurnBegin& data = *aData.Get<Game::EventTurnBegin>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
		}
		break;
		case "EVENT_TURN_END"_hash:
		{
			const Game::EventTurnEnd& data = *aData.Get<Game::EventTurnEnd>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
		}
		break;
		case "EVENT_LOCATION_CREATED"_hash:
		{
			const Game::EventLocationCreated& data = *aData.Get<Game::EventLocationCreated>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Location.Handle));
			lua_setfield(aState, -2, "location");
		}
		break;
		case "EVENT_LOCATION_REMOVED"_hash:
		{
			const Game::EventLocationRemoved& data = *aData.Get<Game::EventLocationRemoved>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Location.Handle));
			lua_setfield(aState, -2, "location");
		}
		break;
		case "EVENT_PLAYER_CREATED"_hash:
		{
			const Game::EventPlayerCreated& data = *aData.Get<Game::EventPlayerCreated>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
		}
		break;
		case "EVENT_PLAYER_REMOVED"_hash:
		{
			const Game::EventPlayerRemoved& data = *aData.Get<Game::EventPlayerRemoved>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
		}
		break;
		case "EVENT_PLAYER_HEALED"_hash:
		{
			const Game::EventPlayerHealed& data = *aData.Get<Game::EventPlayerHealed>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Source.Handle));
			lua_setfield(aState, -2, "source");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Amount));
			lua_setfield(aState, -2, "amount");
		}
		break;
		case "EVENT_PLAYER_DAMAGED"_hash:
		{
			const Game::EventPlayerDamaged& data = *aData.Get<Game::EventPlayerDamaged>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Source.Handle));
			lua_setfield(aState, -2, "source");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Amount));
			lua_setfield(aState, -2, "amount");
		}
		break;
		case "EVENT_PLAYER_HEALTH_CHANGED"_hash:
		{
			const Game::EventPlayerHealthChanged& data = *aData.Get<Game::EventPlayerHealthChanged>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Source.Handle));
			lua_setfield(aState, -2, "source");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Amount));
			lua_setfield(aState, -2, "amount");
		}
		break;
		case "EVENT_PLAYER_NAME_CHANGED"_hash:
		{
			const Game::EventPlayerNameChanged& data = *aData.Get<Game::EventPlayerNameChanged>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
		}
		break;
		case "EVENT_PLAYER_GAINED_RESOURCES"_hash:
		{
			const Game::EventPlayerGainedResources& data = *aData.Get<Game::EventPlayerGainedResources>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Source.Handle));
			lua_setfield(aState, -2, "source");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Amount));
			lua_setfield(aState, -2, "amount");
		}
		break;
		case "EVENT_PLAYER_LOST_RESOURCES"_hash:
		{
			const Game::EventPlayerLostResources& data = *aData.Get<Game::EventPlayerLostResources>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Source.Handle));
			lua_setfield(aState, -2, "source");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Amount));
			lua_setfield(aState, -2, "amount");
		}
		break;
		case "EVENT_PLAYER_RESOURCES_CHANGED"_hash:
		{
			const Game::EventPlayerResourcesChanged& data = *aData.Get<Game::EventPlayerResourcesChanged>();
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Source.Handle));
			lua_setfield(aState, -2, "source");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Player.Handle));
			lua_setfield(aState, -2, "player");
			lua_pushinteger(aState, static_cast<lua_Integer>(data.Amount));
			lua_setfield(aState, -2, "amount");
		}
		break;
		}

		return 1;
	}

	static int event_error_handler(lua_State* aState)
	{
#define LOG_CATEGORY FILE_CATEGORY"->event_error_handler"
		if (!lua_isstring(aState, 1))  /* 'message' not a string? */
			return 1;  /* keep it intact */
		lua_getfield(aState, LUA_GLOBALSINDEX, "debug");
		if (!lua_istable(aState, -1))
		{
			lua_pop(aState, 1);
			return 1;
		}
		lua_getfield(aState, -1, "traceback");
		if (!lua_isfunction(aState, -1))
		{
			lua_pop(aState, 2);
			return 1;
		}
		lua_pushvalue(aState, 1);  /* pass error message */
		lua_pushinteger(aState, 2);  /* skip this function and traceback */
		lua_call(aState, 2, 1);  /* call debug.traceback */
		LOG_ERROR(LOG_CATEGORY, "%s", lua_tostring(aState, -1));
		return 1;
#undef LOG_CATEGORY
	}

	void lua_callgameevents(lua_State* aState)
	{
#define LOG_CATEGORY FILE_CATEGORY"->lua_callgameevents"

		lua_getfield(aState, LUA_REGISTRYINDEX, CARDGAMEAPI_REGISTRY);
		lua_getfield(aState, -1, "events");

		CommonUtilities::Event event;
		while (locListener.GetEvent(&event))
		{
			auto it = cardgame_event_map.find(event.ID);
			if (it == cardgame_event_map.end())
			{
				continue;
			}

			const char* eventName = it->second;

			lua_getfield(aState, -1, eventName);

			if (not lua_istable(aState, -1))
			{
				LOG_ERROR(LOG_CATEGORY, "Failed to find Lua table '%s.%s'.", CARDGAMEAPI_REGISTRY ".events", eventName);
			}

			lua_pushcfunction(aState, event_error_handler);

			lua_pushnil(aState);
			while (lua_next(aState, -3))
			{
				if (lua_isfunction(aState, -1))
				{
					lua_pusheventdata(aState, eventName, event.Data);
					lua_pcall(aState, 1, 0, -2);
				}
				//lua_pop(aState, 1);	// Pop function (already consumed by lua_pcall)
			}
			lua_pop(aState, 1);	// Pop error handler

			lua_pop(aState, 1); // Pop event table
		}
		lua_pop(aState, 2);

#undef LOG_CATEGORY
	}

	int luaopen_cardgame(lua_State* aState)
	{
		luaL_findtable(aState, LUA_REGISTRYINDEX, CARDGAMEAPI_REGISTRY, 2);

		lua_newtable(aState);
		initeventstable(aState);
		lua_setfield(aState, -2, "events");

		lua_newtable(aState);
		lua_newtable(aState);
		lua_setfield(aState, -2, "pointers");
		lua_setfield(aState, -2, "tasks");

		/* Structure...
		*
		* events = {
		*   tasks = {
		*       pointers = {
		*     }
		*   }
		* }
		*/

		lua_pushnil(aState);
		lua_setfield(aState, -2, "game");

		luaL_register(aState, "cardgame", cardgame_funcs);
		return 1;
	}
}

#undef FILE_CATEGORY