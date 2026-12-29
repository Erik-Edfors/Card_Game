#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayerHealedEventNode : public EventNode<cardgame::Game::EVENT_PLAYER_HEALED, cardgame::Game::EventPlayerHealed>
	{
	public:
		PlayerHealedEventNode();
		~PlayerHealedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventPlayerHealed& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
		scriptgraph::ValueOutputPin<cardgame::CardID>* mySourceOut;
		scriptgraph::ValueOutputPin<int>* myAmountOut;
	};
}