#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayerHealthChangedEventNode : public EventNode<cardgame::Game::EVENT_PLAYER_HEALTH_CHANGED, cardgame::Game::EventPlayerHealthChanged>
	{
	public:
		PlayerHealthChangedEventNode();
		~PlayerHealthChangedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventPlayerHealthChanged& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
		scriptgraph::ValueOutputPin<cardgame::CardID>* mySourceOut;
		scriptgraph::ValueOutputPin<int>* myAmountOut;
	};
}