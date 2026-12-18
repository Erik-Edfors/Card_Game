#pragma once
#include <xhash>

namespace cardgame
{
	enum : unsigned char
	{
		TASK_TARGET_PLAYERS,
		TASK_TARGET_CARDS,
		TASK_TARGET_LOCATIONS,
		TASK_AMOUNT,
		TASK_OPTION,
	};
	using TASK_TYPE = unsigned char;

	using CardFactoryID = struct { unsigned int Handle; };
	using PlayerID = struct { unsigned int Handle; };
	using CardID = struct { unsigned int Handle; };
	using LocationID = struct { unsigned int Handle; };
	using TurnIndex = unsigned int;
	using ResourceCount = signed long;
	using Health = signed long;

	constexpr PlayerID INVALID_PLAYER_ID = { .Handle = 0 };
	constexpr CardID INVALID_CARD_ID = { .Handle = 0 };
	constexpr LocationID INVALID_LOCATION_ID = { .Handle = 0 };

	constexpr int MAX_SELECTED_PLAYERS = 16;
	constexpr int MAX_SELECTED_CARDS = 16;
	constexpr int MAX_SELECTED_LOCATIONS = 16;

	constexpr unsigned int MAX_PLAYER_NAME_SIZE = 16;
	constexpr unsigned int MAX_RESOURCE_NAME_SIZE = 64;

#define DEFINE_CARD_GAME_ID_OPERATORS(ID) \
inline bool operator==(ID aFirst, ID aSecond) noexcept { return aFirst.Handle == aSecond.Handle; }; \
inline bool operator!=(ID aFirst, ID aSecond) noexcept { return aFirst.Handle != aSecond.Handle; }; \
inline bool operator<(ID aFirst, ID aSecond) noexcept { return aFirst.Handle < aSecond.Handle; }; \
inline bool operator>(ID aFirst, ID aSecond) noexcept { return aFirst.Handle > aSecond.Handle; };


	DEFINE_CARD_GAME_ID_OPERATORS(cardgame::CardFactoryID);
	DEFINE_CARD_GAME_ID_OPERATORS(cardgame::PlayerID);
	DEFINE_CARD_GAME_ID_OPERATORS(cardgame::CardID);
	DEFINE_CARD_GAME_ID_OPERATORS(cardgame::LocationID);

#undef DEFINE_CARD_GAME_ID_OPERATORS
}

#define DEFINE_CARD_GAME_HASH(ID) \
template<> struct ::std::hash<ID> \
{ \
	constexpr hash() = default; \
	constexpr ~hash() = default; \
	constexpr std::size_t operator()(const ID& aId) const noexcept \
	{ \
		return static_cast<size_t>(aId.Handle); \
	} \
}

DEFINE_CARD_GAME_HASH(cardgame::CardFactoryID);
DEFINE_CARD_GAME_HASH(cardgame::PlayerID);
DEFINE_CARD_GAME_HASH(cardgame::CardID);
DEFINE_CARD_GAME_HASH(cardgame::LocationID);

#undef DEFINE_CARD_GAME_HASH