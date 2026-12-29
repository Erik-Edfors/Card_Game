#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayerResourcesChangedEventNode : public EventNode<cardgame::Game::EVENT_PLAYER_RESOURCES_CHANGED, cardgame::Game::EventPlayerResourcesChanged>
	{
	public:
		PlayerResourcesChangedEventNode();
		~PlayerResourcesChangedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventPlayerResourcesChanged& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
		scriptgraph::ValueOutputPin<cardgame::CardID>* mySourceOut;
		scriptgraph::ValueOutputPin<int>* myAmountOut;
	};
}