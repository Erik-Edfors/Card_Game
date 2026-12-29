#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayerGainedResourcesEventNode : public EventNode<cardgame::Game::EVENT_PLAYER_GAINED_RESOURCES, cardgame::Game::EventPlayerGainedResources>
	{
	public:
		PlayerGainedResourcesEventNode();
		~PlayerGainedResourcesEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventPlayerGainedResources& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
		scriptgraph::ValueOutputPin<cardgame::CardID>* mySourceOut;
		scriptgraph::ValueOutputPin<int>* myAmountOut;
	};
}