#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayerCreatedEventNode : public EventNode<cardgame::Game::EVENT_PLAYER_CREATED, cardgame::Game::EventPlayerCreated>
	{
	public:
		PlayerCreatedEventNode();
		~PlayerCreatedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventPlayerCreated& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
	};
}