#include "CardGameNode.h"
#include <Core/ScriptGraph/ScriptGraph.h>
#include <Implementations/CardGame/Game.h>
#include <Implementations/CardGame/Card.h>

namespace nodes
{
	cardgame::Game* CardGameNode::GetGame()
	{
		cardgame::Game** gamePtr = GetScriptGraph()->GetBlackboard().Get<cardgame::Game*>("CARD_GAME_PTR");
		if (gamePtr != nullptr)
		{
			return *gamePtr;
		}
		return nullptr;
	}
	const cardgame::Card* CardGameNode::GetCard()
	{
		cardgame::Game* game = GetGame();
		if (game == nullptr)
		{
			return nullptr;
		}

		const cardgame::CardID* cardIdPtr = GetScriptGraph()->GetBlackboard().Get<cardgame::CardID>("CARD_ID");
		if (cardIdPtr == nullptr)
		{
			return nullptr;
		}

		const cardgame::CardID id = *cardIdPtr;
		return game->GetCard(id);
	}
}
