#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class TurnEndEventNode : public EventNode<cardgame::Game::EVENT_TURN_END, cardgame::Game::EventTurnEnd>
	{
	public:
		TurnEndEventNode();
		~TurnEndEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventTurnEnd& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
	};
}