#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

namespace nodes
{
	class PlayerNameChangedEventNode : public EventNode<cardgame::Game::EVENT_PLAYER_NAME_CHANGED, cardgame::Game::EventPlayerNameChanged>
	{
	public:
		PlayerNameChangedEventNode();
		~PlayerNameChangedEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventPlayerNameChanged& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
	};
}