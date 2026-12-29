#include "TurnEndEventNode.h"

namespace nodes
{
	TurnEndEventNode::TurnEndEventNode() :
		myPlayerOut(nullptr)
	{
	}
	TurnEndEventNode::~TurnEndEventNode()
	{
	}

	void TurnEndEventNode::OnInit()
	{
		EventNode::OnInit();

		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");
	}
	void TurnEndEventNode::OnEvent(const cardgame::Game::EventTurnEnd& aData)
	{
		myPlayerOut->SetDefaultValue(aData.Player);
	}
}
