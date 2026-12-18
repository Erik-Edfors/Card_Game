#include "TurnBeginEventNode.h"

namespace nodes
{
	TurnBeginEventNode::TurnBeginEventNode() :
		myPlayerOut(nullptr)
	{
	}
	TurnBeginEventNode::~TurnBeginEventNode()
	{
	}

	void TurnBeginEventNode::OnInit()
	{
		EventNode::OnInit();

		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");
	}
	void TurnBeginEventNode::OnEvent(const cardgame::Game::EventTurnBegin& aData)
	{
		myPlayerOut->SetDefaultValue(aData.Player);
	}
}
