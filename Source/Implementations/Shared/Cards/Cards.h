#pragma once

namespace cardgame
{
	class CardFactory;
}

class Engine;

namespace shared
{
	void RegisterCards(Engine& aEngine, cardgame::CardFactory& aCardFactory);
}