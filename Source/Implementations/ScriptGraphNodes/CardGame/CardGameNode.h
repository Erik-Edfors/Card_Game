#pragma once
#include <Core/ScriptGraph/Node.h>

namespace cardgame
{
	class Game;
	class Card;
}

namespace nodes
{
	class CardGameNode : public virtual scriptgraph::Node
	{
	public:
		cardgame::Game* GetGame();
		const cardgame::Card* GetCard();
	};
}