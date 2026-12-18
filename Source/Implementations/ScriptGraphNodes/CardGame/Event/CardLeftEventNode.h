#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class CardLeftEventNode : public EventNode<cardgame::Game::EVENT_CARD_LEFT, cardgame::Game::EventCardLeft>
	{
	public:
		CardLeftEventNode();
		~CardLeftEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventCardLeft& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::CardID>* myCardOut;
		scriptgraph::ValueOutputPin<cardgame::LocationID>* myLocationOut;
	};
}