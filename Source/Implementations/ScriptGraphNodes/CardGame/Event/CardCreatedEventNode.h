#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class CardCreatedEventNode : public EventNode<cardgame::Game::EVENT_CARD_CREATED, cardgame::Game::EventCardCreated>
	{
	public:
		CardCreatedEventNode();
		~CardCreatedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventCardCreated& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::CardID>* myCardOut;
		scriptgraph::ValueOutputPin<cardgame::LocationID>* myLocationOut;
	};
}