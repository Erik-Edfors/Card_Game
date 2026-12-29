#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayerLostResourcesEventNode : public EventNode<cardgame::Game::EVENT_PLAYER_LOST_RESOURCES, cardgame::Game::EventPlayerLostResources>
	{
	public:
		PlayerLostResourcesEventNode();
		~PlayerLostResourcesEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventPlayerLostResources& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
		scriptgraph::ValueOutputPin<cardgame::CardID>* mySourceOut;
		scriptgraph::ValueOutputPin<int>* myAmountOut;
	};
}