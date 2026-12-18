#pragma once
#include "EventNode.hpp"
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

//#include <Core/ScriptGraph/ScriptGraph.h>
//#include <Core/ScriptGraph/Node.h>
//#include <Core/ScriptGraph/Pins/FlowPin.hpp>
//#include <Core/ScriptGraph/Pins/ValuePin.hpp>
//
//#include <Implementations/CardGame/Game.h>

namespace nodes
{
	class TurnBeginEventNode : public EventNode<cardgame::Game::EVENT_TURN_BEGIN, cardgame::Game::EventTurnBegin>
	{
	public:
		TurnBeginEventNode();
		~TurnBeginEventNode();

	protected:
		void OnInit() override;
		void OnEvent(const cardgame::Game::EventTurnBegin& aData) override;

	private:
		scriptgraph::ValueOutputPin<cardgame::PlayerID>* myPlayerOut;
	};
}