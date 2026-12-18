#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class CardMovedEventNode : public EventNode<cardgame::Game::EVENT_CARD_MOVED, cardgame::Game::EventCardMoved>
	{
	public:
		CardMovedEventNode();
		~CardMovedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventCardMoved& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::CardID>* myCardOut;
		scriptgraph::ValueOutputPin<cardgame::LocationID>* myFromOut;
		scriptgraph::ValueOutputPin<cardgame::LocationID>* myToOut;
	};
}