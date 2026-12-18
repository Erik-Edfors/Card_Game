#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class CardEnteredEventNode : public EventNode<cardgame::Game::EVENT_CARD_ENTERED, cardgame::Game::EventCardEntered>
	{
	public:
		CardEnteredEventNode();
		~CardEnteredEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventCardEntered& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::CardID>* myCardOut;
		scriptgraph::ValueOutputPin<cardgame::LocationID>* myLocationOut;
	};
}