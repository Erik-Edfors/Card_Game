#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayerRemovedEventNode : public EventNode<cardgame::Game::EVENT_PLAYER_REMOVED, cardgame::Game::EventPlayerRemoved>
	{
	public:
		PlayerRemovedEventNode();
		~PlayerRemovedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventPlayerRemoved& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
	};
}