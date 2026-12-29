#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayerDamagedEventNode : public EventNode<cardgame::Game::EVENT_PLAYER_DAMAGED, cardgame::Game::EventPlayerDamaged>
	{
	public:
		PlayerDamagedEventNode();
		~PlayerDamagedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventPlayerDamaged& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
		scriptgraph::ValueOutputPin<cardgame::CardID>* mySourceOut;
		scriptgraph::ValueOutputPin<int>* myAmountOut;
	};
}