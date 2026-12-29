#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class CardRemovedEventNode : public EventNode<cardgame::Game::EVENT_CARD_REMOVED, cardgame::Game::EventCardRemoved>
	{
	public:
		CardRemovedEventNode();
		~CardRemovedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventCardRemoved& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::CardID>* myCardOut;
	};
}